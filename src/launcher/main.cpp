#include <std_include.hpp>

#include "splash.hpp"

bool inject_dll(DWORD process_id, const char* dll_path)
{
    // Step 1: Open the target process
    HANDLE process_handle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, process_id);
    if (!process_handle)
    {
        std::cerr << "failed to open process.\n";
        return false;
    }

    // Step 2: Allocate memory in the target process for the DLL path
    void* remote_memory = VirtualAllocEx(process_handle, nullptr, strlen(dll_path) + 1,
                                         MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote_memory)
    {
        std::cerr << "failed to allocate memory in target process.\n";
        CloseHandle(process_handle);
        return false;
    }

    // Step 3: Write the DLL path into the allocated memory
    if (!WriteProcessMemory(process_handle, remote_memory, dll_path, strlen(dll_path) + 1, nullptr))
    {
        std::cerr << "failed to write dll path to target process.\n";
        VirtualFreeEx(process_handle, remote_memory, 0, MEM_RELEASE);
        CloseHandle(process_handle);
        return false;
    }

    // Step 4: Get address of LoadLibraryA from kernel32.dll
    HMODULE kernel32_module = GetModuleHandleA("kernel32.dll");
    void* load_library_addr = GetProcAddress(kernel32_module, "LoadLibraryA");

    // Step 5: Create a remote thread to load the DLL
    HANDLE remote_thread = CreateRemoteThread(process_handle, nullptr, 0,
                                              (LPTHREAD_START_ROUTINE)load_library_addr,
                                              remote_memory, 0, nullptr);
    if (!remote_thread)
    {
        std::cerr << "failed to create remote thread.\n";
        VirtualFreeEx(process_handle, remote_memory, 0, MEM_RELEASE);
        CloseHandle(process_handle);
        return false;
    }

    // Wait for the thread to complete, then clean up
    WaitForSingleObject(remote_thread, INFINITE);
    CloseHandle(remote_thread);
    VirtualFreeEx(process_handle, remote_memory, 0, MEM_RELEASE);
    CloseHandle(process_handle);

    return true;
}

DWORD find_process_id(const char* exe_name)
{
    PROCESSENTRY32 process_entry{};
    process_entry.dwSize = sizeof(PROCESSENTRY32);

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
    {
        std::cerr << "failed to create process snapshot.\n";
        return 0;
    }

    if (Process32First(snapshot, &process_entry))
    {
        do
        {
            if (_stricmp(process_entry.szExeFile, exe_name) == 0)
            {
                CloseHandle(snapshot);
                return process_entry.th32ProcessID;
            }
        } while (Process32Next(snapshot, &process_entry));
    }

    CloseHandle(snapshot);
    std::cerr << "process not found: " << exe_name << "\n";
    return 0;
}

int main()
{
    const char* target_exe = "BlackOps.exe";
    const char* dll_path = "t5-mod.dll";

    splash::init();
    splash::show();

    Sleep(5000);

    DWORD target_pid = find_process_id(target_exe);
    if (!target_pid)
    {
        std::cerr << "could not find process.\n";
        return 1;
    }

    if (inject_dll(target_pid, dll_path))
    {
        splash::hide();
        std::cout << "injection successful.\n";
    }
    else
    {
        std::cerr << "injection failed.\n";
    }

    return 0;
}

int __stdcall WinMain(HINSTANCE, HINSTANCE, PSTR, int)
{
	return main();
}