#pragma once

namespace bnet { class Allocator; }

namespace bnet {

namespace _impl {

class Memory {
public:
    enum ErrorCode {
        Success,
        ErrorAlreadyInitialized,
    };
    static bnet::_impl::Memory::ErrorCode Initialize(const bnet::Allocator &);
    static void Terminate();
    static bool IsInitialized();
    static void * Allocate(unsigned __int64 size);
    static void Deallocate(void * ptr);
private:
    Memory();
    static const int ARRAY_INFO_SIZE;
    static bool s_initialized;
    static bnet::Allocator s_allocator;
};

}  // namespace _impl

}  // namespace bnet
