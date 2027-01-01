#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class BSIPassByTargetTriggerModifierSingleton;
class hkBool;
class hkVector4f;
class hkbContext;

class BSIPassByTargetTriggerModifierSingleton {
protected:
    virtual ~BSIPassByTargetTriggerModifierSingleton();
private:
    virtual bool GetEnabledImpl(const hkbContext &) = 0;
    virtual void GetInfoImpl(const hkbContext &, hkVector4f &, hkVector4f &) = 0;
    virtual void GetMovementDirectionImpl(const hkbContext &, hkVector4f &) = 0;
public:

    static bool GetEnabled(const hkbContext &a0) {
        return pInstanceS ? pInstanceS->GetEnabledImpl(a0) : false;
    }

    static void GetInfo(const hkbContext &a0, hkVector4f &a1, hkVector4f &a2) {
        if (pInstanceS)
            pInstanceS->GetInfoImpl(a0, a1, a2);
    }

    static void GetMovementDirection(const hkbContext &a0, hkVector4f &a1) {
        if (pInstanceS)
            pInstanceS->GetMovementDirectionImpl(a0, a1);
    }

    static hkBool QInitialized() { return pInstanceS != nullptr; }
private:
    BSIPassByTargetTriggerModifierSingleton(const BSIPassByTargetTriggerModifierSingleton &);
protected:
    BSIPassByTargetTriggerModifierSingleton();
    static void SetInstance(BSIPassByTargetTriggerModifierSingleton * apInstance) { pInstanceS = apInstance; }
private:
    BSIPassByTargetTriggerModifierSingleton & operator=(const BSIPassByTargetTriggerModifierSingleton &);
    static BSIPassByTargetTriggerModifierSingleton * pInstanceS;
};
