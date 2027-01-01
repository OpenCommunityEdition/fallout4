#include "game/magic/magiclight.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void MagicLight::Fade(bool abIn, float afTime) {
    fFadeTargetTime = afTime;
    bFadeIn = abIn;
    fFadeTimer = 0.0f;
}

void MagicLight::Transfer(TESObjectREFR *apRef) {
    if (apRef->Get3D()) {
        NiAVObject *pGet3D = apRef->Get3D();
        if (pLightObject) {
            pParent = static_cast<NiNode *>(pGet3D);
            pParent->AttachChild(LightData.spLight, true);
        }
    }
}

void MagicLight::Transfer(NiAVObject *apRef) {
    if (pLightObject) {
        pParent = static_cast<NiNode *>(apRef);
        pParent->AttachChild(LightData.spLight, true);
    }
}
