#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c4a210
// BSTreadTransfInterpolator::~BSTreadTransfInterpolator   bstreadtransfinterpolator.cpp:43
namespace f4m_141c4a220 {
extern char DAT_1438cc980;      // the memory manager
extern unsigned int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(char* manager, unsigned int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* pData;
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;         // 0x08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

class NiFloatData : public NiRefObject {};

class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;                  // 0x10
};

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    virtual ~NiKeyBasedInterpolator();
};

// src: RTTI
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator
{
public:
    struct LinkInfo
    {
        char pad[0x40];
        BSFixedString name;             // 0x40
    };

    virtual ~BSTreadTransfInterpolator();

    LinkInfo* Links;                    // 0x18
    unsigned int uiNumLinks;            // 0x20
    float fCurrLerp;                    // 0x24
    float fDiffLerp;                    // 0x28
    unsigned int uiLastLerpIdx;         // 0x2c
    NiPointer<NiFloatData> spLerpData;  // 0x30
};

// src: PC_PDB_2019 0x141c4a220
BSTreadTransfInterpolator::~BSTreadTransfInterpolator()
{
    if (Links)
    {
        void* block = (char*)Links - 8;
        int count = *(int*)block;
        LinkInfo* link = Links + count;
        while (--count >= 0)
        {
            --link;
            link->name.~BSFixedString();
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(block, false);
    }
}
}   // namespace f4m_141c4a220

// @f4 0x141c4a300
// BSTreadTransfInterpolator::GetKeyType   bstreadtransfinterpolator.cpp:245
namespace f4m_141c4a310 {
// The key type of a channel: the data's for channel 0, the only one; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint32_t BSTreadTransfInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

uint32_t BSTreadTransfInterpolator::BSTreadTransfInterpolator_GetKeyType(uint16_t channel) const
{
    if (channel == 0 && data)
        return data->data.interpolation;
    return 0;
}
}   // namespace f4m_141c4a310

// @f4 0x141c4a330
// BSTreadTransfInterpolator::GetKeyArray   bstreadtransfinterpolator.cpp:283
namespace f4m_141c4a340 {
// The key array of a channel: the data's for channel 0, the only one; null otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    void* BSTreadTransfInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

void* BSTreadTransfInterpolator::BSTreadTransfInterpolator_GetKeyArray(uint16_t channel) const
{
    if (channel == 0 && data)
        return data->data.keys;
    return NULL;
}
}   // namespace f4m_141c4a340

// @f4 0x141c4a350
// BSTreadTransfInterpolator::GetKeyStride   bstreadtransfinterpolator.cpp:308
namespace f4m_141c4a360 {
// The size of one key of a channel: the data's for channel 0, the only one; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint8_t BSTreadTransfInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

uint8_t BSTreadTransfInterpolator::BSTreadTransfInterpolator_GetKeyStride(uint16_t channel) const
{
    if (channel == 0 && data)
        return data->data.keySize;
    return 0;
}
}   // namespace f4m_141c4a360

// @f4 0x141c4a480
// BSTreadTransfInterpolator::LinkInfo::LinkInfo
namespace f4m_141c4a490 {
// src: PC_PDB_2019 0x141c4a490 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern float NiQuatTransform_INVALID_SCALE;
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern uint32_t NiQuatTransform_INVALID_ROTATE;
extern uint32_t DAT_145c0a84c;
extern uint32_t DAT_145c0a850;
extern uint32_t DAT_145c0a854;

void* BSFixedString_ctor(void* self);

namespace BSTreadTransfInterpolator {
class LinkInfo
{
public:
    LinkInfo();

    struct { float unk00; float unk04; float unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; float unk1C; } Start;   // 00 NiQuatTransform
    struct { float unk00; float unk04; float unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; float unk1C; } End;   // 20 NiQuatTransform
    uint8_t Name[0x8];   // 40 BSFixedString
};
}


BSTreadTransfInterpolator::LinkInfo::LinkInfo()
{
    Start.unk00 = NiQuatTransform_INVALID_TRANSLATE;
    Start.unk04 = DAT_14384a53c;
    Start.unk08 = DAT_14384a540;
    Start.unk0C = NiQuatTransform_INVALID_ROTATE;
    Start.unk10 = DAT_145c0a84c;
    Start.unk14 = DAT_145c0a850;
    Start.unk18 = DAT_145c0a854;
    Start.unk1C = NiQuatTransform_INVALID_SCALE;
    End.unk00 = NiQuatTransform_INVALID_TRANSLATE;
    End.unk04 = DAT_14384a53c;
    End.unk08 = DAT_14384a540;
    End.unk0C = NiQuatTransform_INVALID_ROTATE;
    End.unk10 = DAT_145c0a84c;
    End.unk14 = DAT_145c0a850;
    End.unk18 = DAT_145c0a854;
    End.unk1C = NiQuatTransform_INVALID_SCALE;
    BSFixedString_ctor(&Name);
}
}   // namespace f4m_141c4a490

// @f4 0x142af1e30
// `dynamic initializer for 'BSTreadTransfInterpolator::ms_RTTI''   bstreadtransfinterpolator.cpp:24
namespace f4m_142af1e40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTreadTransfInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTreadTransfInterpolator type by name.  src: STRING "BSTreadTransfInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSTreadTransfInterpolator_ms_RTTI, "BSTreadTransfInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1e40
