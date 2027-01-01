#include "f4_common.h"
#include <new>

// @f4 0x1426da9f0
// ?clear@PooledBuffer@_impl@bnet@@AEAAXXZ
namespace f4m_1426daa00 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426daa00_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void impl_PooledBuffer_clear(FUN_1426daa00_Struct* self)
{
    if (self->unk20 != 0) {
        void* obj = self->unk00;
        void* arg = self->unk08;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(obj, arg);
        self->unk20 = 0;
        return;
    }
    void* p = self->unk08;
    if (p != nullptr) {
        typedef void (*FreeFn)(void*);
        FreeFn fn = reinterpret_cast<FreeFn>(DAT_1465a34c0);
        fn(p);
    }
}
}   // namespace f4m_1426daa00

// @f4 0x1426daa40
// ?resize@PooledBuffer@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426daa50 {
extern void* (*impl_Memory_s_allocator)(size_t size);
extern void (*DAT_1465a34c0)(void* p);

void* memcpy_f(void* dst, const void* src, size_t n);

class IBufferAllocator_1426daa50
{
public:
    virtual void* GetBuffer();                  // 0x00
    virtual void ReleaseBuffer(void* buffer);   // 0x08
    virtual size_t GetCapacity();               // 0x10
};

class Buffer_1426daa50
{
public:
    void impl_PooledBuffer_resize(size_t newSize);

    IBufferAllocator_1426daa50* pAllocator;     // 0x00
    char* pData;                                // 0x08
    size_t size;                                // 0x10
    size_t capacity;                            // 0x18
    bool bUsingAllocator;                       // 0x20
};

void Buffer_1426daa50::impl_PooledBuffer_resize(size_t newSize)
{
    if (newSize > capacity)
    {
        if (size == 0 && newSize <= pAllocator->GetCapacity())
        {
            pData = (char*)pAllocator->GetBuffer();
            size_t bufferCapacity = pAllocator->GetCapacity();
            bUsingAllocator = true;
            size = newSize;
            capacity = bufferCapacity;
            return;
        }
        char* newData = (char*)impl_Memory_s_allocator(newSize);
        memcpy_f(newData, pData, size);
        if (bUsingAllocator)
        {
            pAllocator->ReleaseBuffer(pData);
            bUsingAllocator = false;
        }
        else if (pData)
        {
            DAT_1465a34c0(pData);
        }
        pData = newData;
        capacity = newSize;
        size = newSize;
        return;
    }
    size = newSize;
}
}   // namespace f4m_1426daa50
