#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BaseFormComponent *GetComponentsTESObjectSTAT(TESForm *, unsigned int);

namespace {

RegisterComponentAccessFunction STATregister(36, GetComponentsTESObjectSTAT);

}  // namespace

TESObjectSTAT::TESObjectSTAT() {
    SetFormType(STAT_ID);
}

TESObjectSTAT::~TESObjectSTAT() {}

void TESObjectSTAT::ClearData() {}

void TESObjectSTAT::SetIsSkyObject(bool abSetting) {
    SetInGameFormFlags(32, abSetting);
}

bool TESObjectSTAT::QIsSkyObject() const {
    return CheckInGameFormFlags(0x20);
}

void TESObjectSTAT::Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d) {
    TESBoundObject::Clone3D(apRequester, arsp3d);
    if (arsp3d) {
        BSFadeNode *pFadeNode = arsp3d->IsFadeNode();
        if (pFadeNode) {
            BSLeafAnimNode *pLeafAnimNode = pFadeNode->IsLeafAnimNode();
            if (pLeafAnimNode) {
                pLeafAnimNode->SetReferenceAmplitude(data.fLeafAmplitude);
                pLeafAnimNode->SetFrequency(data.fLeafFrequency);
            }
        }
    }
}
