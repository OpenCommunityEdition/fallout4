#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"

void BSLight::RemoveObject(NiAVObject *apAVObject) {
    if (apAVObject) {
        NiNode *pNode = apAVObject->IsNode();
        if (pNode)
            ParseObjectRemove(pNode);
    }
}

void BSLight::SetPointLight(bool abPointLight) {
    bPointLight = abPointLight;
}

void BSLight::KillSDM() {
    spFadeNodeListFenceObject = 0;
}

void BSLight::RemoveUnusedGeom() {
    BSAutoLock<BSSpinLock> autoLock(FadeNodeListLock);
    lFadeNodeList.DeleteAfterFence(kGeomListFence, this);
}
