#include "bsmain/bspointerhandle.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/alarmpackage.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

StopActorsRespondingToCrimeVisitor::StopActorsRespondingToCrimeVisitor(Crime *apCrime) : pCrime(apCrime) {}

void Crime::SetCrimeTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    hCrimetarget = ahRef;
}

unsigned int Crime::GetRefCount() const {
    return iRefCount;
}
