#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141f63930
// hkRefPtr<hkSkinnedMeshShape>::hkRefPtr<hkSkinnedMeshShape>   hkrefptr.inl:49
namespace f4m_141f63940 {
struct Target
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

struct RefPtr
{
    Target* m_ptr;
};

// src: PC_PDB_2019 0x141f63940
RefPtr* hkRefPtr_ctor(RefPtr* self, Target* value)
{
    RefPtr* result = self;
    if (value && value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
        result->m_ptr = value;
        return result;
    }
    self->m_ptr = value;
    return result;
}
}   // namespace f4m_141f63940

// @f4 0x141f63980
// hkRefPtr<hkSkinnedMeshShape>::hkRefPtr<hkSkinnedMeshShape>   hkrefptr.inl:15
namespace f4m_141f63990 {
struct Obj_141f63990
{
    void* hkRefPtr_ctor_2();
};

void* Obj_141f63990::hkRefPtr_ctor_2()
{
    return this;
}
}   // namespace f4m_141f63990

// @f4 0x141f63990
// hkRefPtr<hkSkinnedMeshShape>::~hkRefPtr<hkSkinnedMeshShape>   hkrefptr.inl:61
namespace f4m_141f639a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141f639a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f639a0();
};

hkRefPtr_141f639a0::~hkRefPtr_141f639a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141f639a0

// @f4 0x141f639f0
// hkSkinnedRefMeshShape::operator new   hkskinnedrefmeshshape.h:24
namespace f4m_141f63a00 {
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

void hkSkinnedRefMeshShape_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f63a00

// @f4 0x141f63a20
// hkSkinnedRefMeshShape::operator delete   hkskinnedrefmeshshape.h:24
namespace f4m_141f63a30 {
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

void hkSkinnedRefMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f63a30

// @f4 0x141f63a70
// hkRefPtr<hkSkinnedMeshShape>::operator=   hkrefptr.inl:109
namespace f4m_141f63a80 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f63a80 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f63a80
template <>
void hkRefPtr<Obj_141f63a80>::operator=(Obj_141f63a80* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f63a80
