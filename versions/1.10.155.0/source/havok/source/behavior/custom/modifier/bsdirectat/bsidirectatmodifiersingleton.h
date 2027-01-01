#pragma once
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"

class BSIDirectAtModifierSingleton;
class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkbContext;

class BSIDirectAtModifierSingleton {
protected:
    virtual ~BSIDirectAtModifierSingleton();
private:
    virtual void GetTargetInfoImpl(const hkbContext &, BSDirectAtModifier::CONTEXT, hkBool &, hkVector4f &, hkQsTransformf &) = 0;
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &, hkVector4f &) = 0;
public:
    static void GetTargetInfo(const hkbContext &, BSDirectAtModifier::CONTEXT, hkBool &, hkVector4f &, hkQsTransformf &);
    static void TransformTargetLocationToCharacterWorldSpace(const hkbContext &, hkVector4f &);
    static hkBool QInitialized();
private:
    BSIDirectAtModifierSingleton(const BSIDirectAtModifierSingleton &);
protected:
    BSIDirectAtModifierSingleton();
    static void SetInstance(BSIDirectAtModifierSingleton * apInstance);
    static BSIDirectAtModifierSingleton * GetInstance();
private:
    BSIDirectAtModifierSingleton & operator=(const BSIDirectAtModifierSingleton &);
    static BSIDirectAtModifierSingleton * pInstanceS;
};
