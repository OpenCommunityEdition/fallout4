#pragma once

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
    static bool GetEnabled(const hkbContext &);
    static void GetInfo(const hkbContext &, hkVector4f &, hkVector4f &);
    static void GetMovementDirection(const hkbContext &, hkVector4f &);
    static hkBool QInitialized();
private:
    BSIPassByTargetTriggerModifierSingleton(const BSIPassByTargetTriggerModifierSingleton &);
protected:
    BSIPassByTargetTriggerModifierSingleton();
    static void SetInstance(BSIPassByTargetTriggerModifierSingleton * apInstance);
private:
    BSIPassByTargetTriggerModifierSingleton & operator=(const BSIPassByTargetTriggerModifierSingleton &);
    static BSIPassByTargetTriggerModifierSingleton * pInstanceS;
};
