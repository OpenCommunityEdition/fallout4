#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <windows.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x141db49d0
// hknpUniqueBodyIdHitCollector::addHit   hknpuniquebodyidhitcollector.cpp:21
namespace f4m_141db49e0 {
struct Object_141db49e0
{
    uint8_t unk00[0x40];   
    int32_t key;           
    uint8_t unk44[0x1c];   
};

struct Container_141db49e0
{
    uint8_t unk00[0x20];   
    Object_141db49e0* entries;  
    int32_t count;         
};

struct Query_141db49e0
{
    uint8_t unk00[0x40];   
    int32_t key;           
};

void hknpAllHitsCollector_addHit(Container_141db49e0* container);

void hknpUniqueBodyIdHitCollector_addHit(Container_141db49e0* container, Query_141db49e0* query)
{
    int64_t count = container->count;
    bool found = false;
    int64_t i = 0;
    if (count > 0)
    {
        do
        {
            if (found)
                return;
            found = container->entries[i].key == query->key;
            ++i;
        } while (i < count);
    }
    if (!found)
        hknpAllHitsCollector_addHit(container);
}
}   // namespace f4m_141db49e0

// @f4 0x141db4a20
// hknpUniqueBodyIdHitCollector::registerAsLatentCollector   hknpuniquebodyidhitcollector.cpp:32
namespace f4m_141db4a30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x3f0];
    Object2* m3f0; // +0x3f0
};

struct Object2
{
    uint8_t pad0[0x4e8];
    unsigned char m4e8; // +0x4e8
};

struct Object3
{
    uint8_t pad0[0x4e8];
    unsigned char m4e8; // +0x4e8
};


void hkSignal_unsubscribeAll(void*, void*);
void hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal();
void hkSignal2_subscribe(void*, void*, void (*)(), int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hknpUniqueBodyIdHitCollector_registerAsLatentCollector(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m3f0 != 0)
    {
        hkSignal_unsubscribeAll(&apArg1->m3f0->m4e8, apArg1);
    }
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m3f0 != 0)
    {
        HkRemoveReference(apArg1->m3f0);
    }
    apArg1->m3f0 = (Object2*)apArg2;
    hkSignal2_subscribe(&apArg2->m4e8, apArg1, hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal, 0);
}
}   // namespace f4m_141db4a30

// @f4 0x141db4af0
// hknpUniqueBodyIdHitCollector::onBodyDestroyedSignal   hknpuniquebodyidhitcollector.cpp:43
namespace f4m_141db4b00 {
class hknpWorld;
struct hknpBodyId
{
    unsigned int m_value;
};
struct HitRecord
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned int m_bodyId;      // 0x40
    uint32_t unk44;
    uint64_t unk48, unk50, unk58;
};
class hknpUniqueBodyIdHitCollector
{
public:
    void hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal(hknpWorld* world, hknpBodyId removedId);

    uint64_t unk00, unk08, unk10, unk18;
    hkArray<HitRecord> m_hits;          // 0x20
};

// Subscribed to the signal that a body is destroyed: removes the hit of that body from the collected hits.
void hknpUniqueBodyIdHitCollector::hknpUniqueBodyIdHitCollector_onBodyDestroyedSignal(hknpWorld*, hknpBodyId removedId)
{
    const int notFound = 0x7fffffff;
    int found = notFound;
    for (int i = 0; i < m_hits.getSize() && found == notFound; ++i)
    {
        if (m_hits[i].m_bodyId == removedId.m_value)
            found = i;
    }
    if (found != notFound)
        m_hits.removeAt(found);
}
}   // namespace f4m_141db4b00

// @f4 0x141db4b80
// hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector   hknpuniquebodyidhitcollector.cpp:60
namespace f4m_141db4b90 {
// src: PC_PDB_2019 0x141db4b90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142e43358[];

extern __m128 DAT_143828470;
void* hknpUniqueBodyIdHitCollector_ctor(void* self);

class hknpClosestUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector();

    uint8_t base00[0x400];   // hknpUniqueBodyIdHitCollector (constructor 0x140237b50)
    struct { __m128 unk00; } Center;   // 400 hkVector4f
};

hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector()
{
    hknpUniqueBodyIdHitCollector_ctor(this);
    ((void**)this)[0] = (void*)DAT_142e43358;
    Center.unk00 = DAT_143828470;
}
}   // namespace f4m_141db4b90

// @f4 0x141db4bc0
// hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector   hknpuniquebodyidhitcollector.cpp:66
namespace f4m_141db4bd0 {
// src: PC_PDB_2019 0x141db4bd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpUniqueBodyIdHitCollector
{
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    uint8_t pad08[0x3f8];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector(hkVector4f const&);

    hkVector4f Center;   // 400 hkVector4f
};

hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector(hkVector4f const& arCenter)
    : hknpUniqueBodyIdHitCollector(), Center(*(const __m128*)((const uint8_t*)&arCenter + 0x0))
{
}
}   // namespace f4m_141db4bd0

// @f4 0x141db4d30
// hknpClosestUniqueBodyIdHitCollector::SetCenter   hknpuniquebodyidhitcollector.cpp:73
namespace f4m_141db4d40 {
// Stores a 16-byte vector into the object's member at offset 0x400.
void hknpClosestUniqueBodyIdHitCollector_SetCenter(char* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(object + 0x400) = *value;
}
}   // namespace f4m_141db4d40

// @f4 0x141db4d40
// hkSignal2<hknpWorld *,hknpBodyId>::Slot::Slot<hknpUniqueBodyIdHitCollector>   hksignalslots.hxx:23
namespace f4m_141db4d50 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142cbe5e8[];

Object* hkSignal2_Slot_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142cbe5e8;
    return apArg1;
}
}   // namespace f4m_141db4d50

// @f4 0x141db4d80
// hkSignal2<hknpWorld *,hknpBodyId>::subscribe<hknpUniqueBodyIdHitCollector,void (__cdecl hknpUniqueBodyIdHitCollector::*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:97
namespace f4m_141db4d90 {
// hkSignal2_subscribe: subscribes a member function of a hknpUniqueBodyIdHitCollector to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance hknpUniqueBodyIdHitCollector;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (hknpUniqueBodyIdHitCollector::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::hkSignal2_subscribe<hknpUniqueBodyIdHitCollector, SlotMethod>(hknpUniqueBodyIdHitCollector* object, SlotMethod method, const char* name);
}   // namespace f4m_141db4d90

// @f4 0x141db4e60
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector,void (__cdecl hknpUniqueBodyIdHitCollector::*)(hknpWorld *,hknpBodyId)>::operator new   hksignalslots.hxx:51
namespace f4m_141db4e70 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141db4e70

// @f4 0x141db4e90
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector,void (__cdecl hknpUniqueBodyIdHitCollector::*)(hknpWorld *,hknpBodyId)>::operator delete   hksignalslots.hxx:51
namespace f4m_141db4ea0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141db4ea0

// @f4 0x141db4ed0
// hknpClosestUniqueBodyIdHitCollector::operator delete   hknpuniquebodyidhitcollector.h:51
namespace f4m_141db4ee0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpClosestUniqueBodyIdHitCollector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x410);
    }
}
}   // namespace f4m_141db4ee0

// @f4 0x141db4f20
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector,void (__cdecl hknpUniqueBodyIdHitCollector::*)(hknpWorld *,hknpBodyId)>::`scalar deleting destructor'
namespace f4m_141db4f30 {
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

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141db4f30

// @f4 0x141db4f60
// hknpClosestUniqueBodyIdHitCollector::`scalar deleting destructor'
namespace f4m_141db4f70 {
struct Object_141db4f70;
struct Object2_141db4f70;

struct Object_141db4f70
{
    uint8_t pad0[0x58];
    Object2_141db4f70* m58; // +0x58
};

struct Object2_141db4f70
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void* hknpUniqueBodyIdHitCollector_dtor(void*, int);

void* hknpClosestUniqueBodyIdHitCollector_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    hknpUniqueBodyIdHitCollector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        Object_141db4f70* result2 = (Object_141db4f70*)((Object_141db4f70*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, 0x410);
    }
    return apArg1;
}
}   // namespace f4m_141db4f70

// @f4 0x141db4fb0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector,void (__cdecl hknpUniqueBodyIdHitCollector::*)(hknpWorld *,hknpBodyId)>::call   hksignalslots.hxx:58
namespace f4m_141db4fc0 {
// hkSignal2_MemberSlot_call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void hkSignal2_MemberSlot_call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

class __single_inheritance hknpUniqueBodyIdHitCollector;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld*, hknpBodyId)>::hkSignal2_MemberSlot_call(hknpWorld* p0, hknpBodyId p1);
}   // namespace f4m_141db4fc0

// @f4 0x141db4fd0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector,void (__cdecl hknpUniqueBodyIdHitCollector::*)(hknpWorld *,hknpBodyId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141db4fe0 {
int hkSignal2_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141db4fe0

// @f4 0x141db4ff0
// hkArrayBase<hknpCollisionResult>::removeAt   hkarray.inl:202
namespace f4m_141db5000 {
// hkArrayBase_removeAt: removes entry a_index (96-byte entries) by moving the last entry into its
// place.

struct Entry96
{
    unsigned long long data[12];
};

struct Entry96List
{
    void hkArrayBase_removeAt(int a_index);

    Entry96* entries;
    int count;
};

void Entry96List::hkArrayBase_removeAt(int a_index)
{
    --count;
    int last = count;
    if (last != a_index) {
        Entry96* list = entries;
        const unsigned long long* source = list[last].data;
        unsigned long long* destination = list[a_index].data;
        for (unsigned long long i = 0; i < 12; ++i) {
            destination[i] = source[i];
        }
    }
}
}   // namespace f4m_141db5000

// @f4 0x142af8370
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af8380 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af8380

// @f4 0x142af8390
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af83a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146544264;
extern float DAT_146544268;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146544264 = fBS2HkScaleSC_f;
	DAT_146544268 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af83a0
