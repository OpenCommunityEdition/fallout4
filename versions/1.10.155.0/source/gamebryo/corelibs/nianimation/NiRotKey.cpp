#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2dbe0
// NiRotKey::RegisterLoader   nirotkey.cpp:21
namespace f4m_141c2dbf0 {
extern void (*DAT_145c0aac0)();
extern void* DAT_145c0abe0;
extern void (*DAT_145c0ad00)();
extern void* DAT_145c0ae20;
extern void* DAT_145c0af40;
extern void (*DAT_145c0b060)();
extern void (*DAT_145c0b180)();
extern void (*DAT_145c0b2a0)();
extern void (*DAT_145c0b3c0)();
extern void* DAT_145c0b4e0;
extern void (*DAT_145c0b600)();
extern void (*DAT_145c0b720)();
extern uint8_t DAT_145c0b7ec;
extern bool bRegistered;

void NiRotKey_CreateFromStream();
void NiRotKey_SaveToStream();
void NiRotKey_Interpolate();
void NiRotKey_Equal();
void NiRotKey_FillDerivedVals();
void NiRotKey_Copy();
void NiRotKey_CreateArray();
void NiRotKey_DeleteArray();

int NiRotKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = true;
    DAT_145c0aac0 = NiRotKey_CreateFromStream;
    DAT_145c0b7ec = 20;
    DAT_145c0b600 = NiRotKey_SaveToStream;
    DAT_145c0abe0 = 0;
    DAT_145c0b180 = NiRotKey_Copy;
    DAT_145c0ae20 = 0;
    DAT_145c0b2a0 = NiRotKey_CreateArray;
    DAT_145c0af40 = 0;
    DAT_145c0b3c0 = NiRotKey_DeleteArray;
    DAT_145c0b4e0 = 0;
    DAT_145c0ad00 = NiRotKey_Interpolate;
    DAT_145c0b060 = NiRotKey_Equal;
    DAT_145c0b720 = NiRotKey_FillDerivedVals;
    return 1;
}
}   // namespace f4m_141c2dbf0

// @f4 0x141c2dca0
// NiRotKey::RegisterSupportedFunctions   nirotkey.cpp:27
namespace f4m_141c2dcb0 {
extern void* NiAnimationKey_ms_interps[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_inserts[];
extern void* NiAnimationKey_ms_fillderived[];
void NiRotKey_Interpolate();
void NiRotKey_Equal();
void NiRotKey_FillDerivedVals();

void NiRotKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiRotKey_Interpolate;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiRotKey_Equal;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiRotKey_FillDerivedVals;
}
}   // namespace f4m_141c2dcb0

// @f4 0x141c2dd10
// NiRotKey::CreateFromStream   nirotkey.cpp:196
namespace f4m_141c2dd20 {
// Reports that no special handling is requested.
int NiRotKey_CreateFromStream()
{
    return 0;
}
}   // namespace f4m_141c2dd20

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

// @f4 0x141c2dd60
// NiRotKey::SaveToStream   nirotkey.cpp:211
namespace f4m_141c2dd70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiRotKey_SaveToStream()
{
}
}   // namespace f4m_141c2dd70

// @f4 0x141c2dd70
// NiRotKey::SaveBinary   nirotkey.cpp:219
namespace f4m_141c2dd80 {
struct Arg1;

struct Member4_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
};

void NiAnimationKey_SaveBinary();
void NiQuaternion_SaveBinary(void*, unsigned __int64);

void NiRotKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiAnimationKey_SaveBinary();
	NiQuaternion_SaveBinary(&apArg1->k4, auiArg0);
}
}   // namespace f4m_141c2dd80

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

// @f4 0x141c2e410
// NiRotKeyautoloader::NiRotKeyautoloader   nirotkey.cpp:21
namespace f4m_141c2e420 {
extern int NiRotKeyautoloaderresult;
int NiRotKey_RegisterLoader(void*);

void* NiRotKeyautoloader_ctor(void* apArg1)
{
    NiRotKeyautoloaderresult = NiRotKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c2e420

// @f4 0x141c2e430
// NiRotKey::Copy   nirotkey.inl:49
namespace f4m_141c2e440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiRotKey_Copy()
{
}
}   // namespace f4m_141c2e440

// @f4 0x141c2e440
// NiRotKey::CreateArray   nirotkey.inl:55
namespace f4m_141c2e450 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiRotKey_CreateArray()
{
    return 0;
}
}   // namespace f4m_141c2e450

// @f4 0x141c2e450
// NiRotKey::DeleteArray   nirotkey.inl:62
namespace f4m_141c2e460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiRotKey_DeleteArray()
{
}
}   // namespace f4m_141c2e460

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
