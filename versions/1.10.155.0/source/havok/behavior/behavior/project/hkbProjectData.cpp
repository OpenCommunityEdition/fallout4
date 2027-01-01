#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1418e2750
// hkbProjectData::setStringData   hkbprojectdata.cpp:22
namespace f4m_1418e2760 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbProjectStringData : public hkReferencedObject
{
};

class hkbProjectData : public hkReferencedObject
{
public:
    void setStringData(hkbProjectStringData* stringData);

    uint64_t unk010;
    uint64_t unk018;
    hkRefPtr<hkbProjectStringData> m_stringData;
};

// src: PC_PDB_2019 0x1418e2760
void hkbProjectData::setStringData(hkbProjectStringData* stringData)
{
    m_stringData = stringData;
}
}   // namespace f4m_1418e2760

// @f4 0x1418e27e0
// hkbProjectData::hkbProjectData   hkbprojectdata.cpp:29
namespace f4m_1418e27f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd3200[];

Object* hkbProjectData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd3200;
    return apArg1;
}
}   // namespace f4m_1418e27f0

// @f4 0x1418e27f0
// hkEnum<enum hkbTransitionEffect::EventMode,signed char>::hkEnum<enum hkbTransitionEffect::EventMode,signed char>   hkbasetypes.h:753
namespace f4m_1418e2800 {
struct Obj_1418e2800 { unsigned char f; Obj_1418e2800(int e); };
Obj_1418e2800::Obj_1418e2800(int e) { f = (unsigned char)e; }
}   // namespace f4m_1418e2800

// @f4 0x1418e2800
// hkRefPtr<hkbProjectStringData>::hkRefPtr<hkbProjectStringData>   hkrefptr.inl:15
namespace f4m_1418e2810 {
// src: PC_PDB_2019 0x1418e2810  hkRefPtr<hkbProjectStringData>::hkRefPtr<hkbProjectStringData>(hkFinishLoadedObjectFlag)
struct hkRefPtr_ctor
{
    hkRefPtr_ctor();
};

hkRefPtr_ctor::hkRefPtr_ctor()
{
}
}   // namespace f4m_1418e2810

// @f4 0x1418e2810
// hkRefPtr<hkbProjectStringData>::hkRefPtr<hkbProjectStringData>   hkrefptr.inl:11
namespace f4m_1418e2820 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_ctor_2(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1418e2820

// @f4 0x1418e2820
// hkRefPtr<hkbProjectStringData>::~hkRefPtr<hkbProjectStringData>   hkrefptr.inl:61
namespace f4m_1418e2830 {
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

struct hkRefPtr_1418e2830 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418e2830();
};

hkRefPtr_1418e2830::~hkRefPtr_1418e2830() {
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
}   // namespace f4m_1418e2830

// @f4 0x1418e2880
// hkbProjectData::~hkbProjectData
namespace f4m_1418e2890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};


extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbProjectData_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418e2890

// @f4 0x1418e28e0
// hkbProjectData::operator delete   hkbprojectdata.h:24
namespace f4m_1418e28f0 {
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

void hkbProjectData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e28f0

// @f4 0x1418e2930
// hkRefPtr<hkbProjectStringData>::operator=   hkrefptr.inl:109
namespace f4m_1418e2940 {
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

class Obj_1418e2940 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e2940
template <>
void hkRefPtr<Obj_1418e2940>::operator=(Obj_1418e2940* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418e2940

// @f4 0x1418e29c0
// hkbProjectData::`scalar deleting destructor'
namespace f4m_1418e29d0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1418e29d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Heap_1418e29d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_1418e29d0 {
    uint64_t f0[11];
    Heap_1418e29d0* m_heap;
};

struct hkRefObj_1418e29d0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418e29d0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_1418e29d0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    uint64_t f_pre0;
    uint64_t f_pre1;
    const hkRefObj_1418e29d0* m_nameReg;

    void* hkbProjectData_scalar_deleting_destructor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 48 : m_memSizeAndFlags;
            Router_1418e29d0* r = reinterpret_cast<Router_1418e29d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_1418e29d0(Wrapper_1418e29d0* w, uint32_t flags) {
    return w->hkbProjectData_scalar_deleting_destructor(flags);
}
}   // namespace f4m_1418e29d0
