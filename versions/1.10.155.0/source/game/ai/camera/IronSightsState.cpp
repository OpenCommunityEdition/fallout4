#include "game/ai/camera/ironsightsstate.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

extern NiPointer<PlayerCharacter> pPlayer;

IronSightsState::~IronSightsState() {}

void IronSightsState::Begin() {
    pPlayer->Show1stPerson(true);
}

void IronSightsState::GetRotation(NiQuaternion &arRotation) const {
    if (pCameraObject)
        arRotation.FromRotation(pCameraObject->GetWorldTransform().m_Rotate);
    else
        arRotation = NiQuaternion::IDENTITY;
}

void IronSightsState::GetTranslation(NiPoint3 &arTranslation) const {
    NiAVObject *pCameraObject2 = pCameraObject;
    if (pCameraObject2)
        arTranslation = pCameraObject2->GetWorldTransform().m_Translate;
    else
        arTranslation = NiPoint3::ZERO;
}
