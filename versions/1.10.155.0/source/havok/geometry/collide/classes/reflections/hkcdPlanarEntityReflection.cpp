#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9420
// finishLoadedObjecthkcdPlanarEntity   hkcdplanarentityreflection.cpp:70
namespace f4m_141de9430 {
class hkcdPlanarGeometryDebugger;
struct DebuggerPtr
{
    explicit DebuggerPtr(hkcdPlanarGeometryDebugger* debugger) : m_debugger(debugger) {}

    hkcdPlanarGeometryDebugger* m_debugger;
};
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    explicit hkcdPlanarEntity(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_debugger(0) {}
    virtual ~hkcdPlanarEntity();

    DebuggerPtr m_debugger;     // 0x10
};

// src: STRING "!hkcdPlanarEntity" (type registry entry: runs the constructor for an object that was loaded from a file)
void finishLoadedObjecthkcdPlanarEntity(void* object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkcdPlanarEntity(flag);
}
}   // namespace f4m_141de9430

// @f4 0x141de9440
// cleanupLoadedObjecthkcdPlanarEntity   hkcdplanarentityreflection.cpp:76
namespace f4m_141de9450 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarEntity_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9450

// @f4 0x141de9450
// getVtablehkcdPlanarEntity   hkcdplanarentityreflection.cpp:80
namespace f4m_141de9460 {
extern unsigned char DAT_142e62670[];

void* getVtablehkcdPlanarEntity_f()
{
    return DAT_142e62670;
}
}   // namespace f4m_141de9460

// @f4 0x141de9460
// hkRefPtr<hkcdPlanarEntityDebugger>::hkRefPtr<hkcdPlanarEntityDebugger>   hkrefptr.inl:11
namespace f4m_141de9470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_141de9470

// @f4 0x141de9470
// hkcdPlanarEntity::hkcdPlanarEntity   hkcdplanarentity.h:80
namespace f4m_141de9480 {
// src: PC_PDB_2019 0x141de9480 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkRefPtr_hkcdPlanarEntityDebugger
{
    hkRefPtr_hkcdPlanarEntityDebugger() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkFinishLoadedObjectFlag);

    hkRefPtr_hkcdPlanarEntityDebugger m_debugger;   // 10 hkRefPtr<hkcdPlanarEntityDebugger>
};

hkcdPlanarEntity::hkcdPlanarEntity(hkFinishLoadedObjectFlag flag)
    : m_debugger()
{
}
}   // namespace f4m_141de9480

// @f4 0x141de9490
// hkRefPtr<hkcdPlanarEntityDebugger>::~hkRefPtr<hkcdPlanarEntityDebugger>   hkrefptr.inl:61
namespace f4m_141de94a0 {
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

struct hkRefPtr_141de94a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141de94a0();
};

hkRefPtr_141de94a0::~hkRefPtr_141de94a0() {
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
}   // namespace f4m_141de94a0

// @f4 0x141de94f0
// hkcdPlanarEntity::~hkcdPlanarEntity
namespace f4m_141de9500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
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

void* hkcdPlanarEntity_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de9500

// @f4 0x141de9560
// hkcdPlanarEntity::operator delete   hkcdplanarentity.h:49
namespace f4m_141de9570 {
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

void hkcdPlanarEntity_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de9570

// @f4 0x141de95b0
// hkcdPlanarEntity::`scalar deleting destructor'
namespace f4m_141de95c0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x141de95c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Heap_141de95c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_141de95c0 {
    uint64_t f0[11];
    Heap_141de95c0* m_heap;
};

struct hkRefObj_141de95c0 {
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
                typedef void (*DtorFn)(const hkRefObj_141de95c0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_141de95c0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj_141de95c0* m_nameReg;

    void* hkcdPlanarEntity_scalar_deleting_destructor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 24 : m_memSizeAndFlags;
            Router_141de95c0* r = reinterpret_cast<Router_141de95c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_141de95c0(Wrapper_141de95c0* w, uint32_t flags) {
    return w->hkcdPlanarEntity_scalar_deleting_destructor(flags);
}
}   // namespace f4m_141de95c0

// @f4 0x141de9660
// hkcdPlanarEntity::extractGeometry   hkcdplanarentity.h:83
namespace f4m_141de9670 {
// Empty stub: returns immediately without touching any state.
void hkcdPlanarEntity_extractGeometry() {
}
}   // namespace f4m_141de9670

// @f4 0x142b014d0
// `dynamic initializer for 'hkcdPlanarEntityClass''   hkcdplanarentityreflection.cpp:60
namespace f4m_142b014e0 {
extern unsigned char hkcdPlanarEntity_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkcdPlanarEntityClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarEntityClass()
{
    hkClass_ctor(hkcdPlanarEntityClass_f, "hkcdPlanarEntity", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkcdPlanarEntity_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b014e0

// @f4 0x142b01540
// `dynamic initializer for 'hkcdPlanarEntityTypeInfo''   hkcdplanarentityreflection.cpp:102
namespace f4m_142b01550 {
extern const char* hkcdPlanarEntityTypeInfo_f;
extern const char* DAT_14656a928;
extern void* DAT_14656a930;
extern void* DAT_14656a938;
extern void* DAT_14656a940;
extern unsigned __int64 DAT_14656a948;
void* getVtablehkcdPlanarEntity_f();
void finishLoadedObjecthkcdPlanarEntity_f(void* apObject);
void cleanupLoadedObjecthkcdPlanarEntity_f(void* apObject);

void init_hkcdPlanarEntityTypeInfo()
{
	void* pType = getVtablehkcdPlanarEntity_f();
	hkcdPlanarEntityTypeInfo_f = "hkcdPlanarEntity";
	DAT_14656a928 = "!hkcdPlanarEntity";
	DAT_14656a930 = finishLoadedObjecthkcdPlanarEntity_f;
	DAT_14656a938 = cleanupLoadedObjecthkcdPlanarEntity_f;
	DAT_14656a940 = pType;
	DAT_14656a948 = 0x18;
}
}   // namespace f4m_142b01550
