#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/modifier/bslookat/bsilookatmodifiersingleton.h"

class BSLookAtModifierInterface;
class hkBool;
class hkVector4f;
class hkbContext;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSLookAtModifierInterface : public BSILookAtModifierSingleton, public BSTSingletonSDM<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer> {
public:
    BSLookAtModifierInterface();
    virtual ~BSLookAtModifierInterface();
    static void InitSDM();
    static void KillSDM();
private:
    virtual void GetTargetInfoImpl(const hkbContext & arContextC, hkBool & arHasTarget, hkVector4f & arTargetLocation);
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext & arContext, hkVector4f & arLocation);
};
