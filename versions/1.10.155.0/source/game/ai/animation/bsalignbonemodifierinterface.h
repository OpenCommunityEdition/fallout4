#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsalignbonemodifier.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsialignbonemodifiersingleton.h"

class BSAlignBoneModifierInterface;
class hkBool;
class hkQsTransformf;
class hkbContext;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSAlignBoneModifierInterface : public BSIAlignBoneModifierSingleton, public BSTSingletonSDM<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer> {
public:
    BSAlignBoneModifierInterface();
    virtual ~BSAlignBoneModifierInterface();

    static void InitSDM() {
        BSTSingletonSDM::InitSDM();
        SetInstance(&QInstance());
    }

    static void KillSDM() {
        SetInstance(0);
        BSTSingletonSDM::KillSDM();
    }
private:
    virtual void GetTargetInfoImpl(const hkbContext & arContext, BSAlignBoneModifier::CONTEXT aModifierContext, const char * apTargetBoneNameC, hkBool abMirrored, const hkQsTransformf & arWeapParentMSC, hkQsTransformf & arWeapMS, const hkQsTransformf & arWeapMirrorMSC, hkBool & arHasTarget, hkQsTransformf & arTargetMS);
};
