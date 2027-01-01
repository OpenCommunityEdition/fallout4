#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/alarmpackage.local.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

unsigned int Crime::CalculateValueofStolenItem() const {
    return iValue;
}

StopActorsRespondingToCrimeVisitor::StopActorsRespondingToCrimeVisitor(Crime *apCrime) : pCrime(apCrime) {}

void Crime::SetCrimeTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    hCrimetarget = ahRef;
}

unsigned int Crime::GetRefCount() const {
    return iRefCount;
}

AlarmPackage::AlarmPackage() {}

void AlarmPackage::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::InitLoadGame(apLoadGameBuffer);
}
