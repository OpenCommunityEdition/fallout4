#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/pool.h"

namespace bnet {

namespace _impl {

// Count buffers of ElementSize bytes. When all of them are taken the next ones come from the allocator.
template <int ElementSize, int Count>
class FixedPool : public IPool {
public:
    FixedPool(const Allocator &fallbackAllocator)
        : m_fallbackAllocator(fallbackAllocator), m_firstAvailable(0), m_firstUnavailable(0) {
        for (int i = 0; i < Count; ++i)
            m_availability[i] = m_pool[i];
    }

    virtual unsigned char *Allocate() {
        unsigned char *ptr = m_availability[m_firstAvailable];
        if (!ptr)
            return static_cast<unsigned char *>(m_fallbackAllocator.Allocate(ElementSize));
        m_availability[m_firstAvailable] = nullptr;
        Increment(m_firstAvailable);
        return ptr;
    }

    virtual void Deallocate(void *ptr) {
        if (ptr >= m_pool[0] && ptr < m_pool[Count]) {
            m_availability[m_firstUnavailable] = static_cast<unsigned char *>(ptr);
            Increment(m_firstUnavailable);
        } else {
            m_fallbackAllocator.Deallocate(ptr);
        }
    }

    virtual unsigned __int64 GetElementSize() const { return ElementSize; }

private:
    static void Increment(int &index) {
        ++index;
        if (index >= Count)
            index = 0;
    }

    Allocator m_fallbackAllocator;
    unsigned char m_pool[Count][ElementSize];
    unsigned char *m_availability[Count];
    int m_firstAvailable;
    int m_firstUnavailable;
};

}  // namespace _impl

}  // namespace bnet
