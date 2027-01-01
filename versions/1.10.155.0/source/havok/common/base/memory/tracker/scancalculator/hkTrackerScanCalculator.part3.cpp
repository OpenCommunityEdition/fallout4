#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <windows.h>

// @f4 0x141ac0e70
// hkTrackerScanCalculator::createSnapshot   hktrackerscancalculator.cpp:16
namespace f4m_141ac0e80 {
struct Manager_141ac0e80
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
};

extern void* hkMemoryTracker_s_singleton;

void hkTrackerTypeInit_registerTypes(Manager_141ac0e80* manager);
uint64_t hkTrackerScanCalculator_createSnapshot(uint64_t arg1, uint64_t arg2, uint64_t arg3);

uint64_t hkTrackerScanCalculator_createSnapshot_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    hkTrackerTypeInit_registerTypes((*reinterpret_cast<Manager_141ac0e80**>(&hkMemoryTracker_s_singleton)));
    uint64_t result = hkTrackerScanCalculator_createSnapshot(arg1, arg2, arg3);
    if ((*reinterpret_cast<Manager_141ac0e80**>(&hkMemoryTracker_s_singleton)) != 0)
        (*reinterpret_cast<Manager_141ac0e80**>(&hkMemoryTracker_s_singleton))->unk38();
    return result;
}
}   // namespace f4m_141ac0e80

// @f4 0x141ac14f0
// hkTrackerLayoutBlock::~hkTrackerLayoutBlock
namespace f4m_141ac1500 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkTrackerLayoutBlock
{
public:
	~hkTrackerLayoutBlock();

	uint8_t unk00[0x20];
	hkArray<const void*> m_children;  // 20
};

// src: PC_PDB_2019 0x141ac1500
hkTrackerLayoutBlock::~hkTrackerLayoutBlock()
{
}
}   // namespace f4m_141ac1500

// @f4 0x141ac1560
// hkTrackerLayoutBlock::operator new   hktrackerlayoutcalculator.h:66
namespace f4m_141ac1570 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTrackerLayoutBlock_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141ac1570

// @f4 0x141ac1590
// hkTrackerScanSnapshot::operator new   hktrackerscansnapshot.h:66
namespace f4m_141ac15a0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerScanSnapshot_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ac15a0

// @f4 0x141ac15c0
// hkTrackerLayoutBlock::operator delete   hktrackerlayoutcalculator.h:66
namespace f4m_141ac15d0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkTrackerLayoutBlock_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141ac15d0

// @f4 0x141ac1620
// hkTrackerLayoutBlock::`scalar deleting destructor'
namespace f4m_141ac1630 {
class Allocator_141ac1630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

class Destructor_141ac1630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

struct ThreadState_141ac1630 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Destructor_141ac1630* destructor;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ValueBuffer_141ac1630 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

ValueBuffer_141ac1630* hkTrackerLayoutBlock_scalar_deleting_destructor(ValueBuffer_141ac1630* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_141ac1630* allocator = reinterpret_cast<Allocator_141ac1630*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadState_141ac1630* state = static_cast<ThreadState_141ac1630*>(tls);
        Destructor_141ac1630* destructor = state->destructor;
        destructor->unk10(buffer, 0x30);
    }
    return buffer;
}
}   // namespace f4m_141ac1630
