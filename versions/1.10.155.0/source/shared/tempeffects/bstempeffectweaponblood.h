#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"

class BSTempEffectWeaponBlood;
class NiAVObject;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

class BSTempEffectWeaponBlood : public BSTempEffect {
    BSTempEffectWeaponBlood(float afLifetime, NiAVObject * apWeapon);
public:
    static BSTempEffectWeaponBlood * GetEffectForWeapon(NiAVObject * apWeapon3D);
    static void ClearEffectForWeapon(NiAVObject * apWeapon3D);
    static void ClearAllEffects();
    void SetBlood(float afStrength, bool abResetLifetime);
    void AddBlood(float afAmount);
    virtual ~BSTempEffectWeaponBlood();
    virtual bool Update(float afTimeDelta);
    virtual TEMP_EFFECT_TYPE GetType() const;
    static float QFalloffThreshold();
    static float QAlphaToRGBScale();
protected:
    static BSTHashMap<NiAVObject *, NiPointer<BSTempEffectWeaponBlood>, BSTDefaultScatterTable> EffectMap;
    NiPointer<NiAVObject> spWeapon;  // 0x30
    float fBloodAmount;  // 0x38
};
