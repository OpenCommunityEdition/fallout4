#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class BSILookAtModifierSingleton;
class hkBool;
class hkVector4f;
class hkbContext;

class BSILookAtModifierSingleton {
protected:
    virtual ~BSILookAtModifierSingleton();
private:
    virtual void GetTargetInfoImpl(const hkbContext &, hkBool &, hkVector4f &) = 0;
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &, hkVector4f &) = 0;
public:

    static void GetTargetInfo(const hkbContext &a0, hkBool &a1, hkVector4f &a2) {
        if (pInstanceS)
            pInstanceS->GetTargetInfoImpl(a0, a1, a2);
    }

    static void TransformTargetLocationToCharacterWorldSpace(const hkbContext &a0, hkVector4f &a1) {
        if (pInstanceS)
            pInstanceS->TransformTargetLocationToCharacterWorldSpaceImpl(a0, a1);
    }

    static hkBool QInitialized() { return pInstanceS != nullptr; }
private:
    BSILookAtModifierSingleton(const BSILookAtModifierSingleton &);
protected:
    BSILookAtModifierSingleton();
    static void SetInstance(BSILookAtModifierSingleton * apInstance) { pInstanceS = apInstance; }
private:
    BSILookAtModifierSingleton & operator=(const BSILookAtModifierSingleton &);
    static BSILookAtModifierSingleton * pInstanceS;
};
