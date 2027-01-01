#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bsilimbikmodifiersingleton.h"
#ifdef BETAVERSION
class bhkPickData;
#endif

class BSLimbIKModifierCastInfo;
class BSLimbIKModifierUtility;
class bhkWorld;
class hkBool;
class hkVector4f;
class hkbContext;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSLimbIKModifierUtilityCastInfo : public BSLimbIKModifierCastInfo {
public:
    BSLimbIKModifierUtilityCastInfo();
    virtual ~BSLimbIKModifierUtilityCastInfo();
    bool SetCastInfo(const hkbContext & arContext);
    unsigned int QGroup() const { return uiGroup; }
    bhkWorld * QWorld() const { return pWorld; }
private:
    unsigned int uiGroup;  // 0x8
    bhkWorld * pWorld;  // 0x10
};

class BSLimbIKModifierUtility : public BSILimbIKModifierSingleton, public BSTSingletonSDM<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer> {
public:
    BSLimbIKModifierUtility();
    virtual ~BSLimbIKModifierUtility();
    static void InitSDM();
    static void KillSDM();
private:
    virtual float GetConversionScaleImpl();
    virtual hkBool ConstructPickCacheImpl(BSLimbIKModifierCastInfo *&, const hkbContext &, const hkVector4f &, const hkVector4f &);
    virtual hkBool CastRayImpl(BSLimbIKModifierCastInfo * apCastInfo, const hkVector4f & arFromWS, const hkVector4f & arToWS, float & arHitFractionOut, hkVector4f & arNormalWSOut);
#ifdef BETAVERSION
private:
    void DisplayDebugInfo(const bhkPickData &arPickData, int aiCastColor) const;
#endif
};
