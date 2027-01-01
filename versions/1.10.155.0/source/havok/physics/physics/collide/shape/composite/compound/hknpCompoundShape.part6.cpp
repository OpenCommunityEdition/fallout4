#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <new>
#include <string.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x14165b2a0
// hkAllocateStack<hkMassElement>   hkmemoryrouter.h:372
namespace f4m_14165b2b0 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    void* allocateStack(int numBytes)
    {
        int bytes = (numBytes + 127) & ~127;
        char* p = cur;
        char* next = p + bytes;
        if (bytes > slabSize || next > end)
            return allocateFromNewSlab(bytes);
        cur = next;
        return p;
    }

protected:
    void* allocateFromNewSlab(int size);

    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

struct hkMassElement
{
    char data[144];
};

template <typename T>
T* hkAllocateStack(int n, const char* what);

// src: PC_PDB_2019 0x14165b2b0
template <>
hkMassElement* hkAllocateStack<hkMassElement>(int n, const char* what)
{
    hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (hkMassElement*)a->allocateStack(n * (int)sizeof(hkMassElement));
}
}   // namespace f4m_14165b2b0

// @f4 0x14165b2f0
// hkDeallocateStack<hkMassElement>   hkmemoryrouter.h:385
namespace f4m_14165b300 {
struct hkLifoAllocator_14165b300;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14165b300* self, void* p, int numBytes);

struct hkLifoAllocator_14165b300 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator_14165b300;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14165b300* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput_14165b300 { char d[144]; };

// src: PC_PDB_2019 0x14165b300
void hkDeallocateStack_f(hkbGeneratorOutput_14165b300* ptr, int n) {
    int bytes = (n * 144 + 127) & ~127;
    hkLifoAllocator_14165b300* stack = (hkLifoAllocator_14165b300*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_14165b300

// @f4 0x14165b5e0
// hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>::~hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14165b5f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14165b5f0)

struct hkMemoryAllocator_14165b5f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14165b5f0 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_14165b5f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14165b5f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14165b5f0<Elem_14165b5f0>;
}   // namespace f4m_14165b5f0

// @f4 0x14165b860
// hknpCompoundShape::operator delete   hknpcompoundshape.h:75
namespace f4m_14165b870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpCompoundShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14165b870

// @f4 0x14165b9f0
// hkArrayBase<hkFreeListArrayElement<hknpShapeInstance> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14165ba00 {
// src: PC_PDB_2019 0x0x14165ba00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14165ba00
{
	char m_pad[128];
};

template <typename T>
class hkArrayBase_14165ba00
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14165ba00<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14165ba00<Elem_14165ba00>;
}   // namespace f4m_14165ba00

// @f4 0x14165bbf0
// hkArrayBase<hkFreeListArrayElement<hknpShapeInstance> >::_reserveExactly   hkarray.inl:65
namespace f4m_14165bc00 {
struct HashSlot_14165bc00
{
    uint32_t value;
};

struct HashTable_14165bc00
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14165bc00* slot, void* key, HashTable_14165bc00* table, int capacity, int mode);

HashSlot_14165bc00* hkArrayBase_reserveExactly(HashTable_14165bc00* table, HashSlot_14165bc00* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14165bc00

// @f4 0x14165be20
// hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14165be30 {
// src: PC_PDB_2019 0x140060630 (twin 0x14165be30)

struct hkMemoryAllocator_14165be30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14165be30 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_14165be30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14165be30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14165be30<Elem_14165be30>;
}   // namespace f4m_14165be30

// @f4 0x14165c230
// hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_14165c240 {
struct HashSlot_14165bc00;
struct HashTable_14165bc00;

struct SourceStruct_14165c240
{
    uint64_t unk00;      
    uint32_t unk08;      
    int field;           
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_14165bc00*,void*,HashTable_14165bc00*,int,int);

uint32_t* hkArray_reserveExactly(SourceStruct_14165c240* src, uint32_t* out, int value)
{
    if ((src->field & 0x3fffffff) < value)
        hkArrayUtil_reserve((HashSlot_14165bc00*)out, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_14165bc00*)src, value, 0x80);
    else
        *out = 0;
    return out;
}
}   // namespace f4m_14165c240
