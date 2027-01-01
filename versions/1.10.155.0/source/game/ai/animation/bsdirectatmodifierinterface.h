#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsidirectatmodifiersingleton.h"

class BSDirectAtModifierInterface;
class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkbContext;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSDirectAtModifierInterface : public BSIDirectAtModifierSingleton, public BSTSingletonSDM<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer> {
public:
    BSDirectAtModifierInterface();
    virtual ~BSDirectAtModifierInterface();

    static void InitSDM() {
        BSTSingletonSDM::InitSDM();
        SetInstance(&QInstance());
    }

    static void KillSDM() {
        SetInstance(0);
        BSTSingletonSDM::KillSDM();
    }
private:
    virtual void GetTargetInfoImpl(const hkbContext & arContext, BSDirectAtModifier::CONTEXT aContext, hkBool & arHasTarget, hkVector4f & arLocation, hkQsTransformf & arWorldTransform);
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext & arContext, hkVector4f & arLocation);
};
