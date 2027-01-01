#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/character/bgsidlemarker.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSIdleMarker::BGSIdleMarker() {
    SetFormType(IDLM_ID);
    pAnimArchType = 0;
    pFlavorAnim = 0;
}

BGSIdleMarker::~BGSIdleMarker() {}

void BGSIdleMarker::UnClone3D(TESObjectREFR *apRequester) {
    ClearRequesterHandle(apRequester);
}
