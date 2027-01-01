#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141879240
// hkbCharacterSetup::setData   hkbcharactersetup.cpp:27
namespace f4m_141879250 {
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

class hkbCharacterData : public hkReferencedObject
{
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    void setData(hkbCharacterData* data);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    hkRefPtr<hkbCharacterData> m_data;
};

// src: PC_PDB_2019 0x141879250
void hkbCharacterSetup::setData(hkbCharacterData* data)
{
    m_data = data;
}
}   // namespace f4m_141879250

// @f4 0x1418792f0
// hkbCharacterSetup::setUnscaledSkeleton   hkbcharactersetup.cpp:32
namespace f4m_141879300 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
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
            newVal = ((oldVal - 1) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCharacterSetup_setUnscaledSkeleton(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m48 != 0)
    {
        auto t1 = apArg1->m48;
        HkRemoveReference(t1);
    }
    apArg1->m48 = apArg2;
}
}   // namespace f4m_141879300

// @f4 0x1418794a0
// hkbCharacterSetup::setMirroredSkeleton   hkbcharactersetup.cpp:78
namespace f4m_1418794b0 {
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

class hkaMirroredSkeleton : public hkReferencedObject
{
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    void setMirroredSkeleton(hkaMirroredSkeleton* mirroredSkeleton);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
};

// src: PC_PDB_2019 0x1418794b0
void hkbCharacterSetup::setMirroredSkeleton(hkaMirroredSkeleton* mirroredSkeleton)
{
    m_mirroredSkeleton = mirroredSkeleton;
}
}   // namespace f4m_1418794b0

// @f4 0x141879530
// hkbCharacterSetup::getRetargetingSkeletonMapper   hkbcharactersetup.cpp:83
namespace f4m_141879540 {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int64_t hkbCharacterSetup_getRetargetingSkeletonMapper(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  int value2;
  int value3;
  int64_t value4;

  value3 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value4 = 0;
    do {
      value1 = *(int64_t *)(value4 + *(int64_t *)(argument1 + 0x10));
      value2 = (int)hkString_strCmp((uint64_t)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10) & 0xfffffffffffffffe), (uint64_t)(argument2));
      if (value2 == 0) {
        return value1;
      }
      value3 = value3 + 1;
      value4 = value4 + 8;
    } while (value3 < *(int *)(argument1 + 0x18));
  }
  return 0;
}
}   // namespace f4m_141879540

// @f4 0x1418795c0
// hkbCharacterSetup::getCharacterPropertyIdMap   hkbcharactersetup.cpp:97
namespace f4m_1418795d0 {
struct Obj_1418795d0
{
    char pad[88];
    void* f;
    void* hkbCharacterSetup_getCharacterPropertyIdMap();
};

void* Obj_1418795d0::hkbCharacterSetup_getCharacterPropertyIdMap()
{
    return f;
}
}   // namespace f4m_1418795d0

// @f4 0x1418795d0
// hkbCharacterSetup::setCharacterPropertyIdMap   hkbcharactersetup.cpp:102
namespace f4m_1418795e0 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};
class hkbSymbolIdMap : public hkReferencedObject {};
class hkbCharacterSetup {
public:
    void setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 58
};

// src: PC_PDB_2019 0x1418795e0
void hkbCharacterSetup::setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap) {
    m_characterPropertyIdMap = characterPropertyIdMap;
}
}   // namespace f4m_1418795e0

// @f4 0x141879660
// hkbCharacterSetup::hkbCharacterSetup   hkbcharactersetup.cpp:116
namespace f4m_141879670 {
// src: PC_PDB_2019 0x141879670 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkCriticalSection;
class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkRefPtr_hkaSkeleton_const
{
    hkRefPtr_hkaSkeleton_const() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkbCharacterSetup(hkFinishLoadedObjectFlag);

    uint8_t m_retargetingSkeletonMappers[0x10];   // 10 hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator>
    uint8_t m_animationSkeleton[0x8];   // 20 hkRefPtr<hkaSkeleton const >
    uint8_t m_ragdollToAnimationSkeletonMapper[0x8];   // 28 hkRefPtr<hkaSkeletonMapper const >
    uint8_t m_animationToRagdollSkeletonMapper[0x8];   // 30 hkRefPtr<hkaSkeletonMapper const >
    uint8_t m_animationBindingSet[0x8];   // 38 hkRefPtr<hkbAnimationBindingSet>
    uint8_t m_data[0x8];   // 40 hkRefPtr<hkbCharacterData>
    hkRefPtr_hkaSkeleton_const m_unscaledAnimationSkeleton;   // 48 hkRefPtr<hkaSkeleton const >
    uint8_t m_mirroredSkeleton[0x8];   // 50 hkRefPtr<hkaMirroredSkeleton>
    uint8_t m_characterPropertyIdMap[0x8];   // 58 hkRefPtr<hkbSymbolIdMap>
    hkCriticalSection* m_criticalSection;   // 60
};

hkbCharacterSetup::hkbCharacterSetup(hkFinishLoadedObjectFlag flag)
    : m_unscaledAnimationSkeleton()
{
}
}   // namespace f4m_141879670

// @f4 0x1418799f0
// hkaMirroredSkeleton::operator new   hkamirroredskeleton.h:25
namespace f4m_141879a00 {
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

void hkaMirroredSkeleton_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141879a00

// @f4 0x141879a30
// hkbCharacterSetup::operator delete   hkbcharactersetup.h:33
namespace f4m_141879a40 {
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

void hkbCharacterSetup_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141879a40

// @f4 0x141879c60
// hkbCharacterSetup::`scalar deleting destructor'
namespace f4m_141879c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterSetup_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141879c70(hkObj* self, uint32_t flags) {
    hkbCharacterSetup_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141879c70
