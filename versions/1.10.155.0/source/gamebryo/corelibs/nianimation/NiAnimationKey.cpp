#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c2bf70
// NiAnimationKey::CreateFromStream   nianimationkey.cpp:65
namespace f4m_141c2bf80 {
int NiAnimationKey_CreateFromStream()
{
    return 0;
}
}   // namespace f4m_141c2bf80

// @f4 0x141c2bf80
// NiAnimationKey::LoadBinary   nianimationkey.cpp:72
namespace f4m_141c2bf90 {
// The object reached through the owner has a vtable; its sixth virtual method
// accumulates a value derived from the two arguments and returns the delta.
struct AccumTarget {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual uint64_t accum(uint64_t value, uint32_t kind) = 0;

    uint64_t total;
};

void NiAnimationKey_LoadBinary(uint64_t value, void* owner)
{
    AccumTarget* target = *(AccumTarget**)((char*)owner + 0x398);
    uint64_t delta = target->accum(value, 4);
    target->total += delta;
}
}   // namespace f4m_141c2bf90

// @f4 0x141c2bfc0
// NiAnimationKey::SaveBinary   nianimationkey.cpp:84
namespace f4m_141c2bfd0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiAnimationKey_SaveBinary(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c2bfd0

// @f4 0x141c2c050
// NiAnimationKey::FillDerivedVals   nianimationkey.cpp:122
namespace f4m_141c2c060 {
// Does nothing (an empty override or callback).
void NiAnimationKey_FillDerivedVals()
{
}
}   // namespace f4m_141c2c060

// @f4 0x141c2c600
// NiAnimationKey::OkayToInsert   nianimationkey.cpp:129
namespace f4m_141c2c610 {
// Base of every animation keyframe: keys of one type are stored back to back,
// each ucSize bytes long, starting with the key time.
class NiAnimationKey
{
public:
    float GetTime() const { return m_fTime; }

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    static bool OkayToInsert(float fTime, NiAnimationKey const* pkKeys,
        unsigned int uiNumKeys, unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// Finds where a key at fTime would go in the sorted key array; refuses a
// time that is already present.
// src: PC_PDB_2019 0x141c2c610
bool NiAnimationKey::OkayToInsert(float fTime, NiAnimationKey const* pkKeys,
    unsigned int uiNumKeys, unsigned int& uiInsertAt, unsigned char ucSize)
{
    bool bOkay = true;
    for (uiInsertAt = 0; uiInsertAt < uiNumKeys; uiInsertAt++)
    {
        NiAnimationKey* pkKey = pkKeys->GetKeyAt(uiInsertAt, ucSize);
        if (fTime > pkKey->GetTime())
            continue;
        if (fTime >= pkKey->GetTime())
            bOkay = false;
        break;
    }
    return bOkay;
}
}   // namespace f4m_141c2c610

// @f4 0x141c2c660
// NiEulerRotKey::NiEulerRotKey   nieulerrotkey.inl:17
namespace f4m_141c2c670 {
struct NiFloatKey;
struct NiQuaternion
{
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion(float fW, float fX, float fY, float fZ);
};

class NiEulerRotKey
{
    float m_fPad;
    NiQuaternion m_kRot;
    unsigned int m_uiNumKeys[3];
    unsigned int m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
public:
    NiEulerRotKey();
};

// src: PC_PDB_2019 0x141c2c670
NiEulerRotKey::NiEulerRotKey() : m_fPad(-1.0f), m_kRot(0.0f, 0.0f, 0.0f, 0.0f)
{
    m_uiNumKeys[0] = 0;
    m_uiNumKeys[1] = 0;
    m_uiNumKeys[2] = 0;
    m_eType[0] = 0;
    m_apkKeys[0] = 0;
    m_apkKeys[1] = 0;
    m_apkKeys[2] = 0;
    m_eType[1] = 0;
    m_eType[2] = 0;
    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;
    m_ucSizes[0] = 0;
    m_ucSizes[1] = 0;
    m_ucSizes[2] = 0;
}
}   // namespace f4m_141c2c670

// @f4 0x141c2c6c0
// NiRotKey::NiRotKey   nirotkey.inl:21
namespace f4m_141c2c6d0 {
void NiQuaternion_ctor(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* NiRotKey_ctor(Object* object)
{
    object->unknown000 = -1.0f;
    NiQuaternion_ctor(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c2c6d0

// @f4 0x141c2c710
// NiEulerRotKey::`vector deleting destructor'
namespace f4m_141c2c720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiEulerRotKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)apArg1 - 8, 0);
        }
        return (uint8_t*)apArg1 - 8;
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c2c720

// @f4 0x141c2c830
// NiEulerRotKey::Initialize   nieulerrotkey.inl:74
namespace f4m_141c2c840 {
extern "C" unsigned char NiAnimationKey_ms_keysizes[];

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
    static unsigned char GetKeySize(KeyType eType) { return NiAnimationKey_ms_keysizes[eType]; }
    float m_fValue;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey {
public:
    void Initialize(NiFloatKey* pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX,
        NiFloatKey* pkY, unsigned int uiNumY, NiAnimationKey::KeyType eTypeY,
        NiFloatKey* pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ);
    void CleanUp();

    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c2c840
void NiEulerRotKey::Initialize(NiFloatKey* pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX,
    NiFloatKey* pkY, unsigned int uiNumY, NiAnimationKey::KeyType eTypeY,
    NiFloatKey* pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ)
{
    CleanUp();

    m_uiNumKeys[0] = uiNumX;
    m_apkKeys[0] = pkX;
    m_eType[0] = eTypeX;
    m_uiNumKeys[1] = uiNumY;
    m_apkKeys[1] = pkY;
    m_eType[1] = eTypeY;
    m_uiNumKeys[2] = uiNumZ;
    m_apkKeys[2] = pkZ;
    m_eType[2] = eTypeZ;

    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;

    for (unsigned char uc = 0; uc < 3; uc++) {
        if (m_uiNumKeys[uc])
            m_ucSizes[uc] = NiFloatKey::GetKeySize(m_eType[uc]);
        else
            m_ucSizes[uc] = 0;
    }
}
}   // namespace f4m_141c2c840
