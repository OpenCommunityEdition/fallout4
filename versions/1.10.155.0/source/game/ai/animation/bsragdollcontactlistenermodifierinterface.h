#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsiragdollcontactlistenermodifiersingleton.h"

class BSRagdollContactListenerModifier;
class BSRagdollContactListenerModifierInterface;
class NiAVObject;
class hkbContext;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton, public BSTSingletonSDM<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer> {
public:
    BSRagdollContactListenerModifierInterface();
    virtual ~BSRagdollContactListenerModifierInterface();

    static void InitSDM() {
        BSTSingletonSDM::InitSDM();
        SetInstance(&QInstance());
    }

    static void KillSDM() {
        SetInstance(0);
        BSTSingletonSDM::KillSDM();
    }

    void ProcessQueue();
    static bool ReleaseRagdoll(NiAVObject * ap3d);
private:
    virtual void ModifyListenerAttachmentImpl(const hkbContext & arContext, BSRagdollContactListenerModifier & arListener, bool abAttach);
    virtual bool ShouldBodiesCollideImpl(unsigned int uiCollisionFilterInfoA, unsigned int uiCollisionFilterInfoB);
};
