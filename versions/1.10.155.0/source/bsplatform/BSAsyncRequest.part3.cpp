#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6240
// BSPlatform::BSDownloadRequest::BSDownloadRequest   bsasyncrequest.cpp:150
namespace f4m_1425e6250 {
uint64_t BSPlatform_BSAsyncRequest_ctor();

extern unsigned char DAT_14304af48[];

uint64_t BSPlatform_BSDownloadRequest_ctor(uint64_t arg1, uint64_t arg2)
{
    BSPlatform_BSAsyncRequest_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14304af48);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x60);
    *reinterpret_cast<uint64_t*>(arg2 + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x70) = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x78);
    *reinterpret_cast<uint64_t*>(arg2 + 0x78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = value10;
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    const uint16_t value14 = *reinterpret_cast<const uint16_t*>(arg2 + 0x88);
    *reinterpret_cast<uint16_t*>(arg1 + 0x88) = static_cast<uint16_t>(static_cast<uint32_t>(value14));
    const uint16_t value16 = *reinterpret_cast<const uint16_t*>(arg2 + 0x8a);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8a) = static_cast<uint16_t>(static_cast<uint32_t>(value16));
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x80);
    *reinterpret_cast<uint64_t*>(arg2 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value18;
    *reinterpret_cast<uint32_t*>(arg2 + 0x88) = 0;
    *reinterpret_cast<uint64_t*>(arg2 + 0x68) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg2 + 0x70) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_1425e6250

// @f4 0x1425e62f0
// BSPlatform::BSDownloadRequest::operator=   bsasyncrequest.cpp:161
namespace f4m_1425e6300 {
// A reference-counted object whose first virtual method drops one reference.
struct Counted {
    virtual void Release(uint32_t count) = 0;
};

// A slot holding a counted pointer that can take the reference from another slot.
struct CountedSlot {
    Counted* ptr;

    void takeFrom(CountedSlot& src) {
        if (this == &src)
            return;
        Counted* incoming = src.ptr;
        src.ptr = nullptr;
        Counted* held = ptr;
        if (incoming != held) {
            if (held)
                held->Release(1);
            ptr = incoming;
        }
    }
};

inline void exchangeFlags(uint16_t& a, uint16_t& b) {
    uint16_t held = b;
    b = a;
    a = held;
}

// Storage ahead of the managed fields.
struct Header {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
};

class SwapTarget;

void BSPlatform_BSAsyncRequest_op_assign(SwapTarget* a, SwapTarget* b);
void std_unique_ptr_op_assign(BSSpinLock* a, BSSpinLock* b);

// The managed object: a lock plus a handful of pointer and flag fields.
class SwapTarget {
public:
    // src: reasoned name - transfers one object's managed state into another.
    SwapTarget* relocate(SwapTarget* other);

    Header header;
    BSSpinLock lock;
    void* first;
    void* second;
    CountedSlot counted;
    void* link;
    uint16_t flags;
    uint16_t flags2;
};

SwapTarget* SwapTarget::relocate(SwapTarget* other) {
    if (this != other) {
        BSPlatform_BSAsyncRequest_op_assign(this, other);
        std_unique_ptr_op_assign(&this->lock, &other->lock);

        this->first = other->first;
        other->first = nullptr;
        this->second = other->second;
        other->second = nullptr;

        this->counted.takeFrom(other->counted);

        void* savedLink = other->link;
        other->link = this->link;
        this->link = savedLink;

        exchangeFlags(this->flags, other->flags);
        exchangeFlags(this->flags2, other->flags2);
    }
    return this;
}
}   // namespace f4m_1425e6300
