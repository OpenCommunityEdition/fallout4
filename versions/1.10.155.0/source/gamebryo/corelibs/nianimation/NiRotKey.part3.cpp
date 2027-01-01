#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2dd20
// NiRotKey::LoadBinary   nirotkey.cpp:203
namespace f4m_141c2dd30 {
// The two halves of the object updated here.  src: reasoned name
struct UpdateState {
    uint32_t m_uiField0;        // 0x00
    uint32_t m_uiField4;        // 0x04
};

extern "C" void NiAnimationKey_LoadBinary(UpdateState* state, void* argument);
extern "C" void NiQuaternion_LoadBinary(void* part, void* argument);

// Updates both halves of the state from the same argument.  src: reasoned name
void NiRotKey_LoadBinary(UpdateState* state, void* argument)
{
    NiAnimationKey_LoadBinary(state, argument);
    NiQuaternion_LoadBinary((char*)state + 4, argument);
}
}   // namespace f4m_141c2dd30

// @f4 0x141c2ddb0
// NiRotKey::Interpolate   nirotkey.cpp:146
namespace f4m_141c2ddc0 {
// src: PC_PDB_2019 0x141c2ddc0

extern float DAT_142c48d60;

class NiQuaternion
{
public:
    float m_fw;
    float m_fx;
    float m_fy;
    float m_fz;

    NiQuaternion(float fw, float fx, float fy, float fz);
};

class NiAnimationKey
{
public:
    float m_fTime;
};

class NiRotKey
{
protected:
    // src: PC_PDB_2019 0x141c2ddc0
    static void Interpolate(float fTime, const NiAnimationKey* pKey0,
                            const NiAnimationKey* pKey1, void* pResult);
};

void NiRotKey::Interpolate(float fTime, const NiAnimationKey* pKey0,
                           const NiAnimationKey* pKey1, void* pResult)
{
    *static_cast<NiQuaternion*>(pResult) = NiQuaternion(DAT_142c48d60, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141c2ddc0

// @f4 0x141c2e330
// NiRotKey::GenInterpDefault   nirotkey.cpp:118
namespace f4m_141c2e340 {
// src: PC_PDB_2019 0x141c2e340
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiQuaternion::IDENTITY
extern const NiQuaternion NiRotKey_ms_kDefault;

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    float GetTime() const { return m_fTime; }

    float m_fTime;
};

class NiRotKey : public NiAnimationKey
{
public:
    const NiQuaternion& GetQuaternion() const { return m_quat; }
    NiRotKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiRotKey*)((char*)this + uiIndex * ucKeySize);
    }

    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
    static NiQuaternion GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);

    NiQuaternion m_quat;
};

NiQuaternion NiRotKey::GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
    unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (!(fTime >= pkKeys->GetTime()))
            return pkKeys->GetQuaternion();

        if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetQuaternion();

        unsigned int uiLastIdx = 0;
        return GenInterp(fTime, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
    }

    return NiRotKey_ms_kDefault;
}
}   // namespace f4m_141c2e340

// @f4 0x142af1280
// `dynamic initializer for 'NiRotKey::ms_kDefault''   nirotkey.cpp:22
namespace f4m_142af1290 {
extern int NiQuaternion_IDENTITY;
extern int DAT_143848c04;
extern int DAT_143848c08;
extern int DAT_143848c0c;
extern int NiRotKey_ms_kDefault;
extern int DAT_145c0b86c;
extern int DAT_145c0b870;
extern int DAT_145c0b874;

int init_ms_kDefault()
{
    NiRotKey_ms_kDefault = NiQuaternion_IDENTITY;
    DAT_145c0b86c = DAT_143848c04;
    DAT_145c0b870 = DAT_143848c08;
    DAT_145c0b874 = DAT_143848c0c;
    return DAT_143848c0c;
}
}   // namespace f4m_142af1290

// @f4 0x142af1310
// `dynamic initializer for 'theNiRotKeyautoloader''   nirotkey.cpp:21
namespace f4m_142af1320 {
extern uint32_t NiRotKeyautoloaderresult;

uint32_t NiRotKey_RegisterLoader();

// Startup initializer: caches the value computed once at load.
void init_theNiRotKeyautoloader()
{
    NiRotKeyautoloaderresult = NiRotKey_RegisterLoader();
}
}   // namespace f4m_142af1320
