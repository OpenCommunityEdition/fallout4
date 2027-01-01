#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSAcousticSpace::~BGSAcousticSpace() {}

void BGSAcousticSpace::InitializeData() {
    pLoopingSound = 0;
    pSoundRegion = 0;
    pReverbType = 0;
    WeatherAttenMillibels = 0;
    bIsInterior = false;
}

void BGSAcousticSpace::Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d) {
    arsp3d = 0;
}

void BGSAcousticSpace::UnClone3D(TESObjectREFR *apRequester) {
    ClearRequesterHandle(apRequester);
}
