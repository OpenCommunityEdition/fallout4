#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bsipassbytargettriggermodifiersingleton.h"

class BSPassByTargetTriggerModifierInterface;
class hkVector4f;
class hkbContext;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSPassByTargetTriggerModifierInterface : public BSIPassByTargetTriggerModifierSingleton, public BSTSingletonSDM<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer> {
public:
    BSPassByTargetTriggerModifierInterface();
    virtual ~BSPassByTargetTriggerModifierInterface();

    static void InitSDM() {
        BSTSingletonSDM::InitSDM();
        SetInstance(&QInstance());
    }

    static void KillSDM() {
        SetInstance(0);
        BSTSingletonSDM::KillSDM();
    }
private:
    virtual bool GetEnabledImpl(const hkbContext & arContext);
    virtual void GetInfoImpl(const hkbContext & arContext, hkVector4f & arActorPosition, hkVector4f & arTargetPosition);
    virtual void GetMovementDirectionImpl(const hkbContext & arContext, hkVector4f & arMovementDirection);
};
