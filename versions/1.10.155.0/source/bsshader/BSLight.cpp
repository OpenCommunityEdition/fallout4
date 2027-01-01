#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"

#undef BS_FILE
#define BS_FILE "BSLight.cpp"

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
    BSASSERT(1294, kGeomListFence != 0, "BSLight::RemoveUnusedGeom missing fence");
    BSAutoLock<BSSpinLock> autoLock(FadeNodeListLock);
    lFadeNodeList.DeleteAfterFence(kGeomListFence, this);
}
