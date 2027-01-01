#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"

class BSTempEffectDebris;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class NiRTTI;
class TESObjectCELL;
class TESObjectREFR;
template <class T> class BSList;

class BSTempEffectDebris : public BSTempEffect {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSTempEffectDebris(TESObjectCELL * apCell, float afLifetime, const char * apFilename, TESObjectREFR * apSourceRef, const NiPoint3 & aPosition, const NiMatrix3 & aRotation, const NiPoint3 & aStartLinearVelocity, const NiPoint3 & aStartAngularVelocity, float afScale, bool bUseCache, bool abAddDebrisCount, bool ab1stPerson);
    BSTempEffectDebris();
    virtual ~BSTempEffectDebris();
    void InitHavok(TESObjectREFR * apSourceRef);
    virtual bool Update(float afTimeDelta);
    virtual TEMP_EFFECT_TYPE GetType() const { return TEMP_EFFECT_DEBRIS; }
    virtual NiAVObject * Get3D() const;
    bool GetUseDebrisCounter();
    bool GetForceDelete();
    void SetForceDelete(bool abValue) { bForceDelete = abValue; }
    bool Q1stPerson() const { return b1stPerson; }
    static void AddtoDebrisCounter(BSTempEffectDebris * abDebrisObject);
    static void RemoveFromDebrisCounter(BSTempEffectDebris * abDebrisObject);
    static void LimitDebrisObjects();
    static const NiRTTI ms_RTTI;
protected:
    static BSList<BSTempEffectDebris *> DebrisLimitList;
    NiPointer<NiAVObject> sp3D;  // 0x30
    const char * pFilename;  // 0x38
    bool bUseDebrisCounter;  // 0x40
    bool bForceDelete;  // 0x41
    bool b1stPerson;  // 0x42
};
