#include "memory.hpp"
#include "nt.hpp"

#include <windows.h>
#include <cstdint>
#include <cstring>

namespace utils
{
	memory::allocator memory::mem_allocator_;

	memory::allocator::~allocator()
	{
		this->clear();
	}

	void memory::allocator::clear()
	{
		std::lock_guard _(this->mutex_);

		for (const auto& data : this->pool_)
		{
			memory::free(data);
		}

		this->pool_.clear();
	}

	void memory::allocator::free(void* data)
	{
		std::lock_guard _(this->mutex_);

		const auto j = std::find(this->pool_.begin(), this->pool_.end(), data);
		if (j != this->pool_.end())
		{
			memory::free(data);
			this->pool_.erase(j);
		}
	}

	void memory::allocator::free(const void* data)
	{
		this->free(const_cast<void*>(data));
	}

	void* memory::allocator::allocate(const size_t length)
	{
		std::lock_guard _(this->mutex_);

		const auto data = memory::allocate(length);
		this->pool_.push_back(data);
		return data;
	}

	bool memory::allocator::empty() const
	{
		return this->pool_.empty();
	}

	char* memory::allocator::duplicate_string(const std::string& string)
	{
		std::lock_guard _(this->mutex_);

		const auto data = memory::duplicate_string(string);
		this->pool_.push_back(data);
		return data;
	}

	bool memory::allocator::find(const void* data)
	{
		std::lock_guard _(this->mutex_);

		const auto j = std::find(this->pool_.begin(), this->pool_.end(), data);
		return j != this->pool_.end();
	}

	void* memory::allocate(const size_t length)
	{
		return std::calloc(length, 1);
	}

	char* memory::duplicate_string(const std::string& string)
	{
		const auto new_string = allocate_array<char>(string.size() + 1);
		std::memcpy(new_string, string.data(), string.size());
		return new_string;
	}

	void memory::free(void* data)
	{
		std::free(data);
	}

	void memory::free(const void* data)
	{
		free(const_cast<void*>(data));
	}

	bool memory::is_set(const void* mem, const char chr, const size_t length)
	{
		const auto mem_arr = static_cast<const char*>(mem);

		for (size_t i = 0; i < length; ++i)
		{
			if (mem_arr[i] != chr)
			{
				return false;
			}
		}

		return true;
	}

	bool memory::is_bad_read_ptr(const void* ptr)
	{
		MEMORY_BASIC_INFORMATION mbi = {};
		if (VirtualQuery(ptr, &mbi, sizeof(mbi)))
		{
			const DWORD mask = (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
				PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY);
			auto b = !(mbi.Protect & mask);
			// check the page is not a guard page
			if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) b = true;

			return b;
		}
		return true;
	}

	bool memory::is_bad_code_ptr(const void* ptr)
	{
		MEMORY_BASIC_INFORMATION mbi = {};
		if (VirtualQuery(ptr, &mbi, sizeof(mbi)))
		{
			const DWORD mask = (PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY);
			auto b = !(mbi.Protect & mask);
			// check the page is not a guard page
			if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) b = true;

			return b;
		}
		return true;
	}

	bool memory::is_rdata_ptr(void* pointer)
	{
		const std::string rdata = ".rdata";
		const auto pointer_lib = utils::nt::library::get_by_address(pointer);

		for (const auto& section : pointer_lib.get_section_headers())
		{
			const auto size = sizeof(section->Name);
			char name[size + 1];
			name[size] = 0;
			std::memcpy(name, section->Name, size);

			if (name == rdata)
			{
				const auto target = size_t(pointer);
				const size_t source_start = size_t(pointer_lib.get_ptr()) + section->PointerToRawData;
				const size_t source_end = source_start + section->SizeOfRawData;

				return target >= source_start && target <= source_end;
			}
		}

		return false;
	}

	memory::allocator* memory::get_allocator()
	{
		return &memory::mem_allocator_;
	}

	bool memory::patch_nop(DWORD address, size_t num_bytes)
	{
		DWORD old_protect = 0;

		if (VirtualProtect(reinterpret_cast<void*>(address), num_bytes, PAGE_EXECUTE_READWRITE, &old_protect) == FALSE)
		{
			return false;
		}

		for (size_t i = 0; i < num_bytes; i++)
		{
			*reinterpret_cast<BYTE*>(address + i) = '\x90';
		}

		return VirtualProtect(reinterpret_cast<void*>(address), num_bytes, old_protect, nullptr);
	}

	bool memory::patch_call(DWORD address, DWORD fn_to_call)
	{
		DWORD old_protect = 0;
		DWORD data = fn_to_call - address - 5;

		if (VirtualProtect(reinterpret_cast<void*>(address), 5, PAGE_EXECUTE_READWRITE, &old_protect) == FALSE)
		{
			return false;
		}

		*reinterpret_cast<BYTE*>(address) = '\xe8';

		*reinterpret_cast<DWORD*>(address + 1) = data;

		return VirtualProtect(reinterpret_cast<void*>(address), 5, old_protect, nullptr);
	}

	bool memory::patch_jump(DWORD address, DWORD destination)
	{
		DWORD old_protect = 0;
		DWORD jump = destination - address - 5;

		if (VirtualProtect(reinterpret_cast<void*>(address), 5, PAGE_EXECUTE_READWRITE, &old_protect) == FALSE)
		{
			return false;
		}

		*reinterpret_cast<BYTE*>(address) = '\xe9';

		*reinterpret_cast<DWORD*>(address + 1) = jump;

		return VirtualProtect(reinterpret_cast<void*>(address), 5, old_protect, nullptr);
	}

	bool memory::patch_bytes(DWORD address, const char* const bytes, size_t bytes_len)
	{
		DWORD old_protect = 0;

		if (VirtualProtect(reinterpret_cast<void*>(address), bytes_len, PAGE_EXECUTE_READWRITE, &old_protect) == FALSE)
		{
			return false;
		}

		for (size_t i = 0; i < bytes_len; i++)
		{
			*reinterpret_cast<BYTE*>(address + i) = *(bytes + i);
		}

		return VirtualProtect(reinterpret_cast<void*>(address), bytes_len, old_protect, nullptr);
	}

	bool memory::patch_string(DWORD address, const char* str)
	{
		DWORD old_protect;
		size_t len = strlen(str) + 1; // Include null terminator

		if (!VirtualProtect((LPVOID)address, len, PAGE_EXECUTE_READWRITE, &old_protect))
		{
			return false;
		}

		// copy the string to the address
		strcpy((char*)address, str);

		VirtualProtect((LPVOID)address, len, old_protect, &old_protect);
		return true;
	}

	bool memory::patch_push(ULONG_PTR instr, PBYTE dest)
	{
		return patch_bytes(instr + 1, reinterpret_cast<const char*>(dest), sizeof(dest));
	}
}