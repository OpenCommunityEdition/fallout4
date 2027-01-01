#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x14198d7e0
// hkbCharacterData::setStringData   hkbcharacterdata.cpp:34
namespace f4m_14198d7f0 {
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

class hkbCharacterStringData : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setStringData(hkbCharacterStringData* stringData);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

// src: PC_PDB_2019 0x14198d7f0
void hkbCharacterData::setStringData(hkbCharacterStringData* stringData)
{
    m_stringData = stringData;
}
}   // namespace f4m_14198d7f0

// @f4 0x14198d870
// hkbCharacterData::setMirroredSkeletonInfo   hkbcharacterdata.cpp:39
namespace f4m_14198d880 {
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

class hkbMirroredSkeletonInfo : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
};

// src: PC_PDB_2019 0x14198d880
void hkbCharacterData::setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo)
{
    m_mirroredSkeletonInfo = mirroredSkeletonInfo;
}
}   // namespace f4m_14198d880

// @f4 0x14198db80
// hkbCharacterData::getNumBoneAttachments   hkbcharacterdata.cpp:44
namespace f4m_14198db90 {
struct Inner_14198db90
{
    uint8_t unk00[0x28];
    int value;                       
};

struct Outer_14198db90
{
    uint8_t unk00[0xb0];
    Inner_14198db90* inner;          
    uint8_t unk_b8[0x10];
    int limit;                       
};

int hkbCharacterData_getNumBoneAttachments(Outer_14198db90* outer)
{
    Inner_14198db90* inner = outer->inner;
    if (inner != 0)
    {
        int result = outer->limit;
        if (inner->value < result)
            result = inner->value;
        return result;
    }
    return 0;
}
}   // namespace f4m_14198db90

// @f4 0x14198dbb0
// hkbCharacterData::hkbCharacterData   hkbcharacterdata.cpp:68
namespace f4m_14198dbc0 {
struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkStringPtr { const char* m_stringAndFlag; };
void hkStringPtr_ctor(hkStringPtr* self, hkFinishLoadedObjectFlag flag);

// src: PC_PDB_2019 0x14198dbc0 hkbCharacterData::hkbCharacterData
class hkbCharacterData {
public:
  virtual ~hkbCharacterData();
  char pad0[0x18];
  hkStringPtr m_name;               // 0x20
  char pad1[0xe4 - 0x28];
  uint16_t m_memSizeAndFlags;       // 0xe4
  hkbCharacterData(hkFinishLoadedObjectFlag flag);
};
hkbCharacterData::hkbCharacterData(hkFinishLoadedObjectFlag flag)
{
  hkStringPtr_ctor(&m_name, flag);
  if (flag.m_finishing) m_memSizeAndFlags = 2;
}
}   // namespace f4m_14198dbc0

// @f4 0x14198de00
// hkbCharacterControllerSetup::hkbCharacterControllerSetup   hkbphysicsbasetypes.h:248
namespace f4m_14198de10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor(void*);

void* hkbCharacterControllerSetup_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_14198de10

// @f4 0x14198de20
// hkbCharacterControllerSetup::hkbCharacterControllerSetup   hkbphysicsbasetypes.h:247
namespace f4m_14198de30 {
extern void hkStringPtr_ctor_2(uint64_t);

uint32_t * hkbCharacterControllerSetup_ctor_2(uint32_t *argument1)
{
  *argument1 = 1;
  *(uint8_t *)(argument1 + 1) = 0xff;
  argument1[2] = 0x3fd9999a;
  argument1[3] = 0x3ecccccd;
  hkStringPtr_ctor_2((uint64_t)(argument1 + 4));
  *(uint8_t *)(argument1 + 6) = 0;
  *(uint64_t *)(argument1 + 8) = 0;
  return argument1;
}
}   // namespace f4m_14198de30

// @f4 0x14198de60
// hkbRigidBodySetup::hkbRigidBodySetup   hkbphysicsbasetypes.h:230
namespace f4m_14198de70 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor(void*);

void* hkbRigidBodySetup_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_14198de70

// @f4 0x14198de80
// hkbRigidBodySetup::hkbRigidBodySetup   hkbphysicsbasetypes.h:229
namespace f4m_14198de90 {
extern void hkStringPtr_ctor_2(uint64_t);

uint32_t * hkbRigidBodySetup_ctor_2(uint32_t *argument1)
{
  *argument1 = 1;
  *(uint8_t *)(argument1 + 1) = 0xff;
  argument1[2] = 0x3fd9999a;
  argument1[3] = 0x3ecccccd;
  hkStringPtr_ctor_2((uint64_t)(argument1 + 4));
  *(uint8_t *)(argument1 + 6) = 0;
  return argument1;
}
}   // namespace f4m_14198de90

// @f4 0x14198ded0
// hkbShapeSetup::hkbShapeSetup   hkbphysicsbasetypes.h:195
namespace f4m_14198dee0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkbShapeSetup_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_14198dee0

// @f4 0x14198def0
// hkbShapeSetup::hkbShapeSetup   hkbphysicsbasetypes.h:194
namespace f4m_14198df00 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_2(void*);

void* hkbShapeSetup_ctor_2(Object* apArg1)
{
    apArg1->m0 = 0x3fd9999a;
    apArg1->m4 = 0x3ecccccd;
    hkStringPtr_ctor_2(&apArg1->m8);
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_14198df00

// @f4 0x14198e3e0
// hkbCharacterData::`scalar deleting destructor'
namespace f4m_14198e3f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterData_dtor(void* self);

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

hkObj* target_14198e3f0(hkObj* self, uint32_t flags) {
    hkbCharacterData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14198e3f0
