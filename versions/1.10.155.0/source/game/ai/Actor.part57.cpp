#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x140da4870
// Actor::IsRagdollAtRest   actor.cpp:35302
namespace f4m_140da4880 {
class NiAVObject;
class TESRace;
class bhkNPCollisionObject;
class BGSBodyPart;
class BGSBodyPartData;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = 0,
        LIMB_HEAD = 1
    };
}

class BGSBodyPart
{
public:
    BSFixedString NodeName;   // 0x0
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apNode, const BSFixedString& arName, bool abCaseSensitive, bool abLookInChildren);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    bool GetLinearVelocity(hkVector4f& arVelocity) const;
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

namespace
{
    float GetVelocitySqr(bhkNPCollisionObject* apCollisionObject);
}

extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;

class TESObjectREFR
{
public:
    virtual void vfunc_000(); virtual void vfunc_008(); virtual void vfunc_010(); virtual void vfunc_018();
    virtual void vfunc_020(); virtual void vfunc_028(); virtual void vfunc_030(); virtual void vfunc_038();
    virtual void vfunc_040(); virtual void vfunc_048(); virtual void vfunc_050(); virtual void vfunc_058();
    virtual void vfunc_060(); virtual void vfunc_068(); virtual void vfunc_070(); virtual void vfunc_078();
    virtual void vfunc_080(); virtual void vfunc_088(); virtual void vfunc_090(); virtual void vfunc_098();
    virtual void vfunc_0a0(); virtual void vfunc_0a8(); virtual void vfunc_0b0(); virtual void vfunc_0b8();
    virtual void vfunc_0c0(); virtual void vfunc_0c8(); virtual void vfunc_0d0(); virtual void vfunc_0d8();
    virtual void vfunc_0e0(); virtual void vfunc_0e8(); virtual void vfunc_0f0(); virtual void vfunc_0f8();
    virtual void vfunc_100(); virtual void vfunc_108(); virtual void vfunc_110(); virtual void vfunc_118();
    virtual void vfunc_120(); virtual void vfunc_128(); virtual void vfunc_130(); virtual void vfunc_138();
    virtual void vfunc_140(); virtual void vfunc_148(); virtual void vfunc_150(); virtual void vfunc_158();
    virtual void vfunc_160(); virtual void vfunc_168(); virtual void vfunc_170(); virtual void vfunc_178();
    virtual void vfunc_180(); virtual void vfunc_188(); virtual void vfunc_190(); virtual void vfunc_198();
    virtual void vfunc_1a0(); virtual void vfunc_1a8(); virtual void vfunc_1b0(); virtual void vfunc_1b8();
    virtual void vfunc_1c0(); virtual void vfunc_1c8(); virtual void vfunc_1d0(); virtual void vfunc_1d8();
    virtual void vfunc_1e0(); virtual void vfunc_1e8(); virtual void vfunc_1f0(); virtual void vfunc_1f8();
    virtual void vfunc_200(); virtual void vfunc_208(); virtual void vfunc_210(); virtual void vfunc_218();
    virtual void vfunc_220(); virtual void vfunc_228(); virtual void vfunc_230(); virtual void vfunc_238();
    virtual void vfunc_240(); virtual void vfunc_248(); virtual void vfunc_250(); virtual void vfunc_258();
    virtual void vfunc_260(); virtual void vfunc_268(); virtual void vfunc_270(); virtual void vfunc_278();
    virtual void vfunc_280(); virtual void vfunc_288(); virtual void vfunc_290(); virtual void vfunc_298();
    virtual void vfunc_2a0(); virtual void vfunc_2a8(); virtual void vfunc_2b0(); virtual void vfunc_2b8();
    virtual void vfunc_2c0(); virtual void vfunc_2c8(); virtual void vfunc_2d0(); virtual void vfunc_2d8();
    virtual void vfunc_2e0(); virtual void vfunc_2e8(); virtual void vfunc_2f0(); virtual void vfunc_2f8();
    virtual void vfunc_300(); virtual void vfunc_308(); virtual void vfunc_310(); virtual void vfunc_318();
    virtual void vfunc_320(); virtual void vfunc_328(); virtual void vfunc_330(); virtual void vfunc_338();
    virtual void vfunc_340(); virtual void vfunc_348(); virtual void vfunc_350(); virtual void vfunc_358();
    virtual void vfunc_360(); virtual void vfunc_368(); virtual void vfunc_370(); virtual void vfunc_378();
    virtual void vfunc_380(); virtual void vfunc_388(); virtual void vfunc_390(); virtual void vfunc_398();
    virtual void vfunc_3a0(); virtual void vfunc_3a8(); virtual void vfunc_3b0(); virtual void vfunc_3b8();
    virtual void vfunc_3c0(); virtual void vfunc_3c8(); virtual void vfunc_3d0(); virtual void vfunc_3d8();
    virtual void vfunc_3e0(); virtual void vfunc_3e8(); virtual void vfunc_3f0(); virtual void vfunc_3f8();
    virtual void vfunc_400(); virtual void vfunc_408(); virtual void vfunc_410(); virtual void vfunc_418();
    virtual void vfunc_420(); virtual void vfunc_428(); virtual void vfunc_430(); virtual void vfunc_438();
    virtual void vfunc_440(); virtual void vfunc_448(); virtual void vfunc_450(); virtual void vfunc_458();
    virtual NiAVObject* Get3D() const;   // +0x460
    virtual void vfunc_468(); virtual void vfunc_470(); virtual void vfunc_478(); virtual void vfunc_480();
    virtual TESRace* GetVisualsRace() const;   // +0x488

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;
};

class Actor : public TESObjectREFR
{
public:
    unsigned char unk08[0x2c8];
    unsigned int m_uFlags;   // 0x2d0

    bool IsRagdollAtRest();
};

// src: PC_PDB_2019 0x140da4880
bool Actor::IsRagdollAtRest()
{
    NiAVObject* pNode3D = Get3D();
    if (pNode3D != nullptr)
    {
        float fRootVelocitySqr = 0.0f;
        float fHeadVelocitySqr = 0.0f;
        BGSBodyPartData* pBodyPartData = nullptr;
        if (BGSBodyPartData_pPlayerBodyPartData != nullptr && this == TESObjectREFR::pPlayerRefr)
            pBodyPartData = BGSBodyPartData_pPlayerBodyPartData;
        TESRace* pRace = GetVisualsRace();
        if (pBodyPartData == nullptr)
        {
            if (pRace != nullptr)
                pBodyPartData = pRace->GetBodyPartData();
            if (pBodyPartData == nullptr)
                pBodyPartData = BGSBodyPartData_pDefaultBodyPartData;
        }
        if (pBodyPartData != nullptr)
        {
            BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD);
            if (pBodyPart != nullptr && pBodyPart->NodeName.QString() != nullptr)
            {
                NiAVObject* pNode = BSUtilities::GetObjectByName(pNode3D, pBodyPart->NodeName, false, true);
                if (pNode != nullptr)
                {
                    bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(pNode);
                    fHeadVelocitySqr = GetVelocitySqr(pCollisionObject);
                }
            }
        }
        bhkNPCollisionObject* pFirstCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(pNode3D);
        hkVector4f linearVelocity;
        if (pFirstCollisionObject != nullptr)
        {
            if (pFirstCollisionObject->GetLinearVelocity(linearVelocity))
                fRootVelocitySqr = linearVelocity.lengthSquared3().getReal();
            else
                fRootVelocitySqr = 0.0f;   // Q14: mirrors inlined GetVelocitySqr and weights fRootVelocitySqr into xmm6
        }
        if (!(fHeadVelocitySqr > fRootVelocitySqr))
            fHeadVelocitySqr = fRootVelocitySqr;
        bool bAtRest;
        bool bInWater = (((m_uFlags & 0x40000) >> 18) != 0);   // Q14: bool temp keeps shr/test al,1 and separate epilogues
        if (bInWater)
            bAtRest = fHeadVelocitySqr < 0.15f;
        else
            bAtRest = fHeadVelocitySqr < 0.025f;
        return bAtRest;
    }
    return true;
}
}   // namespace f4m_140da4880
