#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class BSILimbIKModifierSingleton;
class BSLimbIKModifierCastInfo;
class hkBool;
class hkVector4f;
class hkbContext;

class BSLimbIKModifierCastInfo {
public:
    virtual ~BSLimbIKModifierCastInfo();
    BSLimbIKModifierCastInfo() {}
};

class BSILimbIKModifierSingleton {
protected:
    virtual ~BSILimbIKModifierSingleton() {}
private:
    virtual float GetConversionScaleImpl() = 0;
    virtual hkBool ConstructPickCacheImpl(BSLimbIKModifierCastInfo *&, const hkbContext &, const hkVector4f &, const hkVector4f &) = 0;
    virtual hkBool CastRayImpl(BSLimbIKModifierCastInfo *, const hkVector4f &, const hkVector4f &, float &, hkVector4f &) = 0;
public:

    static float GetConversionScale() {
        return pInstanceS ? pInstanceS->GetConversionScaleImpl() : 0.0f;
    }

    static hkBool ConstructPickCache(BSLimbIKModifierCastInfo *&a0, const hkbContext &a1, const hkVector4f &a2, const hkVector4f &a3) {
        return pInstanceS ? pInstanceS->ConstructPickCacheImpl(a0, a1, a2, a3) : hkBool(false);
    }

    static hkBool CastRay(BSLimbIKModifierCastInfo *a0, const hkVector4f &a1, const hkVector4f &a2, float &a3, hkVector4f &a4) {
        return pInstanceS ? pInstanceS->CastRayImpl(a0, a1, a2, a3, a4) : hkBool(false);
    }

    static hkBool QInitialized() { return pInstanceS != nullptr; }
private:
    BSILimbIKModifierSingleton(const BSILimbIKModifierSingleton &);
protected:
    BSILimbIKModifierSingleton() {}
    static void SetInstance(BSILimbIKModifierSingleton * apInstance) { pInstanceS = apInstance; }
private:
    BSILimbIKModifierSingleton & operator=(const BSILimbIKModifierSingleton &);
    static BSILimbIKModifierSingleton * pInstanceS;
};
