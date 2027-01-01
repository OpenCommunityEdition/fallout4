#pragma once

class BSILimbIKModifierSingleton;
class BSLimbIKModifierCastInfo;
class hkBool;
class hkVector4f;
class hkbContext;

class BSLimbIKModifierCastInfo {
public:
    virtual ~BSLimbIKModifierCastInfo();
    BSLimbIKModifierCastInfo();
};

class BSILimbIKModifierSingleton {
protected:
    virtual ~BSILimbIKModifierSingleton();
private:
    virtual float GetConversionScaleImpl() = 0;
    virtual hkBool ConstructPickCacheImpl(BSLimbIKModifierCastInfo *&, const hkbContext &, const hkVector4f &, const hkVector4f &) = 0;
    virtual hkBool CastRayImpl(BSLimbIKModifierCastInfo *, const hkVector4f &, const hkVector4f &, float &, hkVector4f &) = 0;
public:
    static float GetConversionScale();
    static hkBool ConstructPickCache(BSLimbIKModifierCastInfo *&, const hkbContext &, const hkVector4f &, const hkVector4f &);
    static hkBool CastRay(BSLimbIKModifierCastInfo *, const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
    static hkBool QInitialized();
private:
    BSILimbIKModifierSingleton(const BSILimbIKModifierSingleton &);
protected:
    BSILimbIKModifierSingleton();
    static void SetInstance(BSILimbIKModifierSingleton * apInstance);
private:
    BSILimbIKModifierSingleton & operator=(const BSILimbIKModifierSingleton &);
    static BSILimbIKModifierSingleton * pInstanceS;
};
