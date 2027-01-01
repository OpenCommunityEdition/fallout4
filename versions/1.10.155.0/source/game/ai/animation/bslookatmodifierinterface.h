#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/modifier/bslookat/bsilookatmodifiersingleton.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#endif

class BSLookAtModifierInterface;
class hkBool;
class hkVector4f;
class hkbContext;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSLookAtModifierInterface : public BSILookAtModifierSingleton, public BSTSingletonSDM<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer> {
public:
    BSLookAtModifierInterface();
    virtual ~BSLookAtModifierInterface();

    static void InitSDM() {
        BSTSingletonSDM::InitSDM();
        SetInstance(&QInstance());
    }

    static void KillSDM() {
        SetInstance(0);
        BSTSingletonSDM::KillSDM();
    }
#ifdef BETAVERSION
    void UpdateDebugGeometry();
    const NiPointer<NiNode> &QDebugGeometry() const { return spDebugGeometry; }
    void SetShowDebugGeometry(bool aShowDebugGeometry);
    bool QShowDebugGeometry() const { return ShowDebugGeometry; }
#endif
private:
    virtual void GetTargetInfoImpl(const hkbContext & arContextC, hkBool & arHasTarget, hkVector4f & arTargetLocation);
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext & arContext, hkVector4f & arLocation);
#ifdef BETAVERSION
    NiPointer<NiNode> spDebugGeometry;
    bool ShowDebugGeometry;
#endif
};
