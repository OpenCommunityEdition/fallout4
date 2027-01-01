#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x142643660
// ??0AcquirableFreeLessHeap@bnet@@QEAA@_K@Z
namespace f4m_142643670 {
// src: RTTI
// bnet::AcquirableFreeLessHeap::AcquirableFreeLessHeap

extern "C" void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {
    class IHeap {
    public:
        virtual void* allocate(size_t size) = 0;
        virtual void deallocate(void* ptr) = 0;
        virtual ~IHeap() {}
    };

    class FreeLessHeap : public IHeap {
    public:
        FreeLessHeap(size_t capacity)
            : m_buffer(impl_Memory_s_allocator(capacity))
            , m_capacity(capacity)
            , m_current(m_buffer)
        {
        }
        virtual ~FreeLessHeap();
        virtual void* allocate(size_t size);
        virtual void deallocate(void* ptr);

        void* m_buffer;
        size_t m_capacity;
        void* m_current;
    };

    class AcquirableFreeLessHeap : public IHeap {
    public:
        AcquirableFreeLessHeap(size_t capacity);
        virtual ~AcquirableFreeLessHeap();
        virtual void* allocate(size_t size);
        virtual void deallocate(void* ptr);

        FreeLessHeap m_heap;
        long m_lock;
    };

    AcquirableFreeLessHeap::AcquirableFreeLessHeap(size_t capacity)
        : m_heap(capacity)
    {
        _InterlockedExchange(&m_lock, 0);
    }
}
}   // namespace f4m_142643670

// @f4 0x1426436d0
// ??0FreeLessHeap@bnet@@QEAA@_K@Z
namespace f4m_1426436e0 {
extern "C" void* (*impl_Memory_s_allocator)(void*);

struct HeapBase {
    HeapBase() {}
    virtual ~HeapBase();
};

struct FreeLessHeap : HeapBase {
    virtual ~FreeLessHeap();
    void* heap;
    void* source;
    void* current;

    // src: PC_PDB_2019 0x1426436e0
    FreeLessHeap(void* allocator);
};

FreeLessHeap::FreeLessHeap(void* allocator)
{
    void* result = impl_Memory_s_allocator(allocator);
    heap = result;
    source = allocator;
    current = result;
}
}   // namespace f4m_1426436e0

// @f4 0x142643730
// ??1FreeLessHeap@bnet@@UEAA@XZ
namespace f4m_142643740 {
// Memory free callback used by the Bethesda.net heap objects.
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

// src: PDB 1.10.155
class IHeap {
public:
    virtual ~IHeap() {}
};

// src: PDB 1.10.155
class FreeLessHeap : public IHeap {
public:
    virtual ~FreeLessHeap();

private:
    void* m_memory;
};

// src: PDB 1.10.155  ??1FreeLessHeap@bnet@@UEAA@XZ
FreeLessHeap::~FreeLessHeap()
{
    f4m_142643740::DAT_1465a34c0(m_memory);
}

} // namespace bnet
}   // namespace f4m_142643740

// @f4 0x142643770
// ??_GAcquirableFreeLessHeap@bnet@@UEAAPEAXI@Z
namespace f4m_142643780 {
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { DAT_1465a34c0(backing); }
};

// src: RTTI
struct __declspec(novtable) AcquirableFreeLessHeap : IHeap {
    FreeLessHeap heap;
    virtual ~AcquirableFreeLessHeap() {}
    AcquirableFreeLessHeap* FUN_142643770(uint32_t flags);
};
}

bnet::AcquirableFreeLessHeap* bnet::AcquirableFreeLessHeap::FUN_142643770(uint32_t flags)
{
    this->AcquirableFreeLessHeap::~AcquirableFreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142643780

// @f4 0x1426437e0
// ??_GFreeLessHeap@bnet@@UEAAPEAXI@Z
namespace f4m_1426437f0 {
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { DAT_1465a34c0(backing); }
    FreeLessHeap* FUN_1426437e0(uint32_t flags);
};
}

bnet::FreeLessHeap* bnet::FreeLessHeap::FUN_1426437e0(uint32_t flags)
{
    this->FreeLessHeap::~FreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1426437f0

// @f4 0x142643840
// ?Allocate@AcquirableFreeLessHeap@bnet@@UEAAPEAX_K@Z
namespace f4m_142643850 {
struct HandlerSlot_142643850 {
    void* vtable;   
};

struct DispatchState_142643850 {
    void* unk00;    
    HandlerSlot_142643850* handlerSlot; 
};

void bnet_AcquirableFreeLessHeap_Allocate(DispatchState_142643850* state)
{
    typedef void (*Handler)(HandlerSlot_142643850*);
    Handler handler = static_cast<Handler>(state->handlerSlot->vtable);
    handler(reinterpret_cast<HandlerSlot_142643850*>(reinterpret_cast<char*>(state) + 8));
}
}   // namespace f4m_142643850

// @f4 0x142643850
// ?Allocate@FreeLessHeap@bnet@@UEAAPEAX_K@Z
namespace f4m_142643860 {
extern uint64_t (*impl_Memory_s_allocator)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t bnet_FreeLessHeap_Allocate(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 + arg2 <= (value2 + value3))) {
        return impl_Memory_s_allocator(arg2, arg2, value1 + arg2, value1);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value1 + arg2;
    return value1;
}
}   // namespace f4m_142643860

// @f4 0x142643880
// ?Deallocate@AcquirableFreeLessHeap@bnet@@UEAAXPEAX@Z
namespace f4m_142643890 {
class FUN_142643890_Interface
{
public:
    virtual void Unk00();
    virtual void Run(); // 0x08
};

// Reasoned: forwards to the interface member at 0x8.
struct FUN_142643890_Owner
{
    void bnet_AcquirableFreeLessHeap_Deallocate();

    uint8_t           unk00[0x8];
    FUN_142643890_Interface part; // 0x8
};

void FUN_142643890_Owner::bnet_AcquirableFreeLessHeap_Deallocate()
{
    part.Run();
}
}   // namespace f4m_142643890

// @f4 0x142643890
// ?Deallocate@FreeLessHeap@bnet@@UEAAXPEAX@Z
namespace f4m_1426438a0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t, uint64_t, uint64_t);

void bnet_FreeLessHeap_Deallocate(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (arg2 < value1) {
        DAT_1465a34c0(arg2, arg2, value1);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (arg2 < (value2 + value1)) {
        return;
    }
    DAT_1465a34c0(arg2, arg2, value1);
    return;
}
}   // namespace f4m_1426438a0
