#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <type_traits>

// @f4 0x141f66490
// BSDistTriggerModifier::BSDistTriggerModifier   bsdisttriggermodifier.cpp:28
namespace f4m_141f664a0 {
// src: RTTI (BSDistTriggerModifier : hkbModifier : hkbNode) and Havok's class shape. Constructor: the node part for
// node type 0x6b, modifier enabled, zero target position and distances, an empty event (id -1), and bit 0 of the
// node flags at +0x30 set.

class hkbNode;
void hkbNode_ctor(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkVector4)
struct hkVector4141f664a0
{
    hkVector4141f664a0() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// src: Havok (hkbEventProperty)
struct hkbEventProperty141f664a0
{
    hkbEventProperty141f664a0() : m_id(-1), m_payload(0) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSDistTriggerModifier)
class BSDistTriggerModifier : public hkbModifier
{
public:
    BSDistTriggerModifier();
    virtual ~BSDistTriggerModifier();

    hkVector4141f664a0 targetPosition;            // 60
    uint64_t distances;                           // 70
    hkbEventProperty141f664a0 triggerEvent;       // 78
};

BSDistTriggerModifier::BSDistTriggerModifier() : hkbModifier(0x6b), distances(0)
{
    flags |= 1;
}
}   // namespace f4m_141f664a0

// @f4 0x141f664e0
// BSDistTriggerModifier::BSDistTriggerModifier   bsdisttriggermodifier.cpp:37
namespace f4m_141f664f0 {
// src: RTTI (??_7BSDistTriggerModifier@@6B@ at DAT_142ea48b8, the vtable installed here).
extern const void* const DAT_142ea48b8;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_2(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSDistTriggerModifier: the modifier with nothing of its own touched here.
struct DistTriggerModifier_141f664f0 : HavokModifierBase
{
	DistTriggerModifier_141f664f0* BSDistTriggerModifier_ctor(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
DistTriggerModifier_141f664f0* DistTriggerModifier_141f664f0::BSDistTriggerModifier_ctor(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_2(this, a_flag);
	m_flags |= 1;
	m_vtable = &DAT_142ea48b8;
	if (a_flag.m_finishing)
		m_type = 0x6b;
	return this;
}
}   // namespace f4m_141f664f0

// @f4 0x141f66520
// BSDistTriggerModifier::isValid   bsdisttriggermodifier.cpp:95
namespace f4m_141f66530 {
class BSDistTriggerModifier;

bool BSDistTriggerModifier_isValid(const BSDistTriggerModifier*)
{
    return true;
}
}   // namespace f4m_141f66530

// @f4 0x141f66530
// BSDistTriggerModifier::cloneNode   bsdisttriggermodifier.cpp:62
namespace f4m_141f66540 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDistTriggerModifier_ctor_2(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f66540(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? BSDistTriggerModifier_ctor_2(mem, arg) : 0;
}
}   // namespace f4m_141f66540

// @f4 0x141f667d0
// BSDistTriggerModifier::~BSDistTriggerModifier
namespace f4m_141f667e0 {
class Shared_141f667e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct Object_141f667e0
{
    char pad00[0x80];
    Shared_141f667e0* shared;       // 0x80
};

void hkbNode_dtor(Object_141f667e0* self);

void BSDistTriggerModifier_dtor(Object_141f667e0* self)
{
    Shared_141f667e0* p = self->shared;
    if (p)
        p->Release();
    self->shared = 0;
    hkbNode_dtor(self);
}
}   // namespace f4m_141f667e0

// @f4 0x141f66830
// BSDistTriggerModifier::operator new   bsdisttriggermodifier.h:25
namespace f4m_141f66840 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSDistTriggerModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f66840

// @f4 0x141f66860
// BSDistTriggerModifier::operator delete   bsdisttriggermodifier.h:25
namespace f4m_141f66870 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSDistTriggerModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f66870

// @f4 0x141f668b0
// BSDistTriggerModifier::`scalar deleting destructor'
namespace f4m_141f668c0 {
struct Object_141f668c0 : public hkReferencedObject
{
    uint8_t pad00[0x70];
    hkReferencedObject* refObject;
};

extern "C" void hkbNode_dtor(Object_141f668c0* object);

Object_141f668c0* BSDistTriggerModifier_scalar_deleting_destructor(Object_141f668c0* object, uint32_t flags)
{
    hkReferencedObject* ref = object->refObject;

    if (ref != 0) {
        ref->removeReference();
    }

    object->refObject = 0;
    hkbNode_dtor(object);

    if (flags & 1) {
        int size = (object->getMemorySizeAndFlags() == 0xffff) ? 0x90 : object->getMemorySizeAndFlags();
        hkMemoryRouter::getInstance().heap().blockFree(object, size);
    }

    return object;
}
}   // namespace f4m_141f668c0
