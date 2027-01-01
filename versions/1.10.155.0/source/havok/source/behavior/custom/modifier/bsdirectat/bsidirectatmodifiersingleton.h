#pragma once
#include "havok/common/base/types/hkbasetypes.h"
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

    static void GetTargetInfo(const hkbContext &a0, BSDirectAtModifier::CONTEXT a1, hkBool &a2, hkVector4f &a3, hkQsTransformf &a4) {
        if (pInstanceS)
            pInstanceS->GetTargetInfoImpl(a0, a1, a2, a3, a4);
    }

    static void TransformTargetLocationToCharacterWorldSpace(const hkbContext &a0, hkVector4f &a1) {
        if (pInstanceS)
            pInstanceS->TransformTargetLocationToCharacterWorldSpaceImpl(a0, a1);
    }

    static hkBool QInitialized() { return pInstanceS != nullptr; }
private:
    BSIDirectAtModifierSingleton(const BSIDirectAtModifierSingleton &);
protected:
    BSIDirectAtModifierSingleton();
    static void SetInstance(BSIDirectAtModifierSingleton * apInstance) { pInstanceS = apInstance; }
    static BSIDirectAtModifierSingleton * GetInstance() { return pInstanceS; }
private:
    BSIDirectAtModifierSingleton & operator=(const BSIDirectAtModifierSingleton &);
    static BSIDirectAtModifierSingleton * pInstanceS;
};
