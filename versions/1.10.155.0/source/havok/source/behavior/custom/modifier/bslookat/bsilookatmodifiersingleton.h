#pragma once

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
    static void GetTargetInfo(const hkbContext &, hkBool &, hkVector4f &);
    static void TransformTargetLocationToCharacterWorldSpace(const hkbContext &, hkVector4f &);
    static hkBool QInitialized();
private:
    BSILookAtModifierSingleton(const BSILookAtModifierSingleton &);
protected:
    BSILookAtModifierSingleton();
    static void SetInstance(BSILookAtModifierSingleton * apInstance);
private:
    BSILookAtModifierSingleton & operator=(const BSILookAtModifierSingleton &);
    static BSILookAtModifierSingleton * pInstanceS;
};
