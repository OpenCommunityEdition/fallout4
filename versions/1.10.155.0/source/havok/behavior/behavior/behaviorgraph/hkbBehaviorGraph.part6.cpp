#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141744330
// hkLocalArray<hkbStateListener *>::hkLocalArray<hkbStateListener *>   hklocalarray.h:35
namespace f4m_141744340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks come off the top of the current slab.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
            m_cur = nextPtr;
        else
            ret = allocateFromNewSlab(numBytes);
        return ret;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}

class hkbStateListener;

template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = (int)0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray() {}
};

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141744340
template <typename T>
hkLocalArray<T>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
    this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
}

template hkLocalArray<hkbStateListener*>::hkLocalArray(int capacity);
}   // namespace f4m_141744340

// @f4 0x1417448f0
// hkDisableError::hkDisableError   hkerror.h:81
namespace f4m_141744900 {
struct Manager_141744900 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(unsigned int id, int flag);
    virtual uint8_t* unk30(unsigned int* out, unsigned int id);
};

extern Manager_141744900* hkSingleton_s_instance;

struct Result_141744900 {
    unsigned int id;      
    uint8_t flag;         
};

Result_141744900* hkDisableError_ctor(Result_141744900* result, unsigned int id)
{
    Manager_141744900* manager = hkSingleton_s_instance;
    result->id = id;

    unsigned int out;
    uint8_t* value = manager->unk30(&out, id);
    result->flag = *value;

    manager->unk28(id, 0);
    return result;
}
}   // namespace f4m_141744900

// @f4 0x1417449b0
// hkbNodeInternalStateInfo::hkbNodeInternalStateInfo   hkbbehaviorgraphinternalstate.h:27
namespace f4m_1417449c0 {
extern uint8_t DAT_142dc3030[];
extern void hkStringPtr_ctor(uint64_t);

uint64_t * hkbNodeInternalStateInfo_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc3030);
  argument1[2] = 0;
  hkStringPtr_ctor((uint64_t)(argument1 + 3));
  argument1[4] = 0;
  return argument1;
}
}   // namespace f4m_1417449c0
