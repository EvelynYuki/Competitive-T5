
#include <utils/hash.hpp>
#include <vector>
#ifdef DEBUG
#include <iostream>
#endif // DEBUG


#define end_function volatile uint64_t a = 0xAABBEECC;
namespace utils::Integrity
{
#pragma optimize("", off)
    bool isReturn(unsigned int* byte)
    {
        return *byte == 0xAABBEECC;
    }
#pragma optimize("", on)
	    template <typename T>
        inline uint32_t get_size_t(T* func_)
        {
            uint32_t size_ = 0;
            unsigned char* current = reinterpret_cast<unsigned char*>(func_);
            std::vector<unsigned char> sig_;
            while (!isReturn((unsigned int*)current))
            {
#ifdef DEBUG
                std::cout << "Byte: " << std::hex << static_cast<int>(*current);
#endif // DEBUG
                sig_.push_back(*current);
                size_++;
                current++;
            }
#ifdef DEBUG
            std::cout << std::endl;
            std::cout << "Size:" << size_ << std::endl;
#endif // DEBUG
            return size_;
        }

		template <typename T>
        inline std::string perform(T* func_)
        {

            uint32_t size = get_size_t(func_);

            return utils::hash::hash_buffer(func_, size);
        }
}