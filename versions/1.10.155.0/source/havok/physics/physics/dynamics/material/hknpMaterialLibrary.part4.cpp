#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1414b1440
// hknpMaterialLibrary::addEntry   hknpmateriallibrary.cpp:64
namespace f4m_1414b1450 {
// src: PC_PDB_2019 0x1414b1450

extern "C" int hkString_memCmp(const void* a, const void* b, int n);

struct hknpMaterialIdBaseDiscriminant {};

typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

struct hknpMaterialId : public hknpMaterialIdBase
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
    hknpMaterialId(const hknpMaterialIdBase& o) : hknpMaterialIdBase(o.m_value) {}
};

class hknpMaterial
{
public:
    struct FreeListArrayOperations {};

    hkStringPtr m_name;
    unsigned int m_isExclusive;
    unsigned int m_flags;
    unsigned char m_triggerType;
    unsigned char m_triggerManifoldTolerance;
    unsigned short m_dynamicFriction;
    unsigned short m_staticFriction;
    unsigned short m_restitution;
    unsigned char m_frictionCombinePolicy;
    unsigned char m_restitutionCombinePolicy;
    unsigned short m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    unsigned char m_massChangerCategory;
    unsigned char m_pad37;
    unsigned short m_massChangerHeavyObjectFactor;
    unsigned short m_softContactForceFactor;
    unsigned short m_softContactDampFactor;
    unsigned char m_softContactSeperationVelocity;
    unsigned char m_pad45[3];
    void* m_surfaceVelocity;
    unsigned short m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    unsigned char m_pad58[6];
    unsigned __int64 m_userData;
    unsigned char m_isShared;
    unsigned char m_pad73[7];

    hknpMaterial(hknpMaterial const& other);
    void synchronizeFlags();
};

template <typename T, typename ID, unsigned int N, typename OPS>
class hkFreeListArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_firstFree;

    void grow(int numEntries);
};

template <typename T>
class hkSignal1
{
public:
    void* m_impl;

    void fire(T id);
};

class hknpMaterialLibrary : public hkReferencedObject
{
public:
    hkSignal1<hknpMaterialId> m_materialAddedSignal;
    hkSignal1<hknpMaterialId> m_materialModifiedSignal;
    hkSignal1<hknpMaterialId> m_materialRemovedSignal;
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> m_entries;

    hknpMaterialId addEntry(hknpMaterial const& inMaterial) throw();
    hknpMaterialId findEntryByName(char const* name) const;
};

// src: PC_PDB_2019 0x1414b1450
hknpMaterialId hknpMaterialLibrary::addEntry(hknpMaterial const& inMaterial) throw()
{
    hknpMaterial material(inMaterial);
    material.synchronizeFlags();

    if (material.m_isExclusive == 0)
    {
        int numEntries = m_entries.m_size;
        for (int i = 0; i < numEntries; ++i)
        {
            hknpMaterial& entry = m_entries.m_data[i];
            if (entry.m_name.compareTo(material.m_name.cString()) == 0)
            {
                if (hkString_memCmp(&entry.m_isExclusive, &material.m_isExclusive, 64) == 0)
                {
                    if (i == -1)
                        break;
                    m_entries.m_data[(unsigned short)i].m_isShared = 1;
                    return hknpMaterialId(i);
                }
            }
        }
    }

    if (inMaterial.m_name.getLength() > 0)
    {
        if (findEntryByName(inMaterial.m_name.cString()).m_value != 0xffff)
            return hknpMaterialId::invalid();
    }

    if (m_entries.m_firstFree < 0)
        m_entries.grow(8);

    int index = m_entries.m_firstFree;
    hknpMaterial* slot = &m_entries.m_data[(unsigned short)index];
    m_entries.m_firstFree = (int)slot->m_isExclusive;
    new (slot) hknpMaterial(material);
    m_materialAddedSignal.fire(hknpMaterialId(index));
    return hknpMaterialId(index);
}
}   // namespace f4m_1414b1450

// @f4 0x1414b15b0
// hknpMaterialLibrary::addEntry   hknpmateriallibrary.cpp:98
namespace f4m_1414b15c0 {
struct hknpMaterialId { unsigned short m_value; enum { INVALID = 0xffff }; };

struct hkStringPtr {
    int getLength() const;
    operator const char*() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~1ull); }
    const char* m_stringAndFlag;
};

class hknpMaterial { public:
    char pad0[0x1c];
    float m_flag;
    char pad1[80 - 0x20];
};

struct hknpRefMaterial {
    void* vtbl; unsigned int refs; unsigned int pad;
    hknpMaterial m_material;
};

struct hknpMaterialDescriptor {
    hkStringPtr m_name;
    hknpRefMaterial* m_material;
    hknpMaterialId m_materialId;
};

class hknpMaterialLibrary {
public:
    hknpMaterialId addEntry(const hknpMaterialDescriptor& descriptor);
    hknpMaterialId addEntry(const hknpMaterial& material);
    hknpMaterialId findEntryByName(const char* name) const;

    char pad[0x28];
    hknpMaterial* m_entries;
};

// src: PC_PDB_2019 0x1414b15c0
hknpMaterialId hknpMaterialLibrary::addEntry(const hknpMaterialDescriptor& descriptor)
{
    hknpMaterialId id = descriptor.m_materialId;
    if (id.m_value == hknpMaterialId::INVALID || m_entries[id.m_value].m_flag < 0.0f)
    {
        id.m_value = hknpMaterialId::INVALID;
        if (descriptor.m_name.getLength() > 0)
            id = findEntryByName(descriptor.m_name);
        if (id.m_value == hknpMaterialId::INVALID && descriptor.m_material)
            id = addEntry(descriptor.m_material->m_material);
    }
    return id;
}
}   // namespace f4m_1414b15c0

// @f4 0x1414b1740
// hknpMaterialLibrary::removeEntry   hknpmateriallibrary.cpp:141
namespace f4m_1414b1750 {
// Minimal stand-ins for the Havok types this function touches.
struct hknpMaterialId
{
    unsigned short m_value;
};

struct hkStringPtr
{
    char* m_chars;
    ~hkStringPtr();
};

struct hknpMaterial
{
    hkStringPtr m_name;       // +0x00
    int         m_nextFree;   // +0x08
    char        m_pad[0x10];  // +0x0c
    float       m_density;    // +0x1c
    char        m_pad2[0x30]; // +0x20 .. 0x4f

    hknpMaterial();
};

template <typename T>
struct hkSignal1
{
    void* m_listener;
    void fire(T value);
};

struct hkFreeListArray_hknpMaterial
{
    hknpMaterial* m_storage;    // +0x00
    int           m_size;       // +0x08
    int           m_capacity;   // +0x0c
    int           m_freeHead;   // +0x10
    int           m_reserved;   // +0x14
};

struct hkReferencedObject
{
    void* m_vtable;
    int   m_refCount;
    int   m_pad;
};

struct hknpMaterialLibrary : hkReferencedObject
{
    hkSignal1<hknpMaterialId>    m_materialAddedSignal;    // +0x10
    hkSignal1<hknpMaterialId>    m_materialModifiedSignal; // +0x18
    hkSignal1<hknpMaterialId>    m_materialRemovedSignal;  // +0x20
    hkFreeListArray_hknpMaterial m_entries;                // +0x28

    void removeEntry(hknpMaterialId id);
};

// src: PC_PDB_2019 0x1414b1750
void hknpMaterialLibrary::removeEntry(hknpMaterialId id)
{
    hknpMaterialLibrary* const self = this;
    self->m_materialRemovedSignal.fire(id);

    hknpMaterialId const savedId = id;
    hknpMaterial* const entry = self->m_entries.m_storage + savedId.m_value;
    entry->m_name.~hkStringPtr();

    int const previousFree = self->m_entries.m_freeHead;

    if (entry)
    {
        entry->hknpMaterial::hknpMaterial();
    }

    entry->m_nextFree = previousFree;
    entry->m_density = -1.0f;
    self->m_entries.m_freeHead = savedId.m_value;
}
}   // namespace f4m_1414b1750

// @f4 0x1414b1c20
// hknpMaterialLibrary::`scalar deleting destructor'
namespace f4m_1414b1c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMaterialLibrary_dtor(void* self);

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

hkObj* target_1414b1c30(hkObj* self, uint32_t flags) {
    hknpMaterialLibrary_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414b1c30

// @f4 0x1414b1d40
// hkSignal1<hknpMaterialId>::_fire   hksignalslots.hxx:124
namespace f4m_1414b1d50 {
struct Arg_1414b1d50 { uint16_t v; };

struct SignalSlot_1414b1d50 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b1d50() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_1414b1d50 arg) = 0;
};

struct Signal_1414b1d50 {
    uintptr_t slots;

    void Fire(Arg_1414b1d50 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b1d50
void Signal_1414b1d50::Fire(Arg_1414b1d50 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b1d50* cur = reinterpret_cast<SignalSlot_1414b1d50*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b1d50* next = reinterpret_cast<SignalSlot_1414b1d50*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b1d50

// @f4 0x1414b2010
// hkSignal1<hknpMaterialId>::fire   hksignalslots.hxx:120
namespace f4m_1414b2020 {
struct Arg_1414b2020 { uint16_t v; };

struct SignalSlot_1414b2020 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b2020() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_1414b2020 arg) = 0;
};

struct Signal_1414b2020 {
    uintptr_t slots;

    void Fire(Arg_1414b2020 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b2020
void Signal_1414b2020::Fire(Arg_1414b2020 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b2020* cur = reinterpret_cast<SignalSlot_1414b2020*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b2020* next = reinterpret_cast<SignalSlot_1414b2020*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b2020

// @f4 0x1414b2240
// hkArrayBase<hknpMaterial>::indexOf   hkarray.inl:236
namespace f4m_1414b2250 {
// Havok/Physics/Physics/Dynamics/Material/hknpMaterialLibrary.cpp

class hknpSurfaceVelocity;

int hkString_memCmp(const void* buf1, const void* buf2, int n); // hkString::memCmp

class hknpMaterial
{
public:
	hkStringPtr m_name;                                                     // 0x00
	unsigned int m_isExclusive;                                             // 0x08
	unsigned int m_flags;                                                   // 0x0c
	unsigned char m_triggerType;                                            // 0x10
	unsigned char m_triggerManifoldTolerance;                                // 0x11
	unsigned short m_dynamicFriction;                                        // 0x12
	unsigned short m_staticFriction;                                         // 0x14
	unsigned short m_restitution;                                            // 0x16
	unsigned char m_frictionCombinePolicy;                                   // 0x18
	unsigned char m_restitutionCombinePolicy;                                // 0x19
	unsigned short m_weldingTolerance;                                       // 0x1a
	float m_maxContactImpulse;                                               // 0x1c
	float m_fractionOfClippedImpulseToApply;                                 // 0x20
	unsigned char m_massChangerCategory;                                     // 0x24
	unsigned short m_massChangerHeavyObjectFactor;                           // 0x26
	unsigned short m_softContactForceFactor;                                 // 0x28
	unsigned short m_softContactDampFactor;                                  // 0x2a
	unsigned char m_softContactSeperationVelocity;                           // 0x2c
	hknpSurfaceVelocity* m_surfaceVelocity;                                  // 0x30
	unsigned short m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance; // 0x38
	unsigned __int64 m_userData;                                             // 0x40
	bool m_isShared;                                                        // 0x48

	hkBool operator==(const hknpMaterial& other) const
	{
		return m_name == other.m_name
			&& hkString_memCmp(&m_isExclusive, &other.m_isExclusive, sizeof(hknpMaterial) - 16) == 0;
	}
};

// hkArrayBase<hknpMaterial>::indexOf  // src: PC_PDB_2019 0x1414b2250
// The counter is reached through a reference, so the loop is not rebuilt
// around a strength-reduced element pointer.
int hkArrayBase_indexOf(const hkArrayBase<hknpMaterial>& arr, const hknpMaterial& t, int startIdx, int endIdx)
{
	if (endIdx < 0)
	{
		endIdx = arr.getSize();
	}
	int& i = startIdx;
	for (; i < endIdx; ++i)
	{
		if (arr[i] == t)
		{
			return i;
		}
	}
	return -1;
}
}   // namespace f4m_1414b2250
