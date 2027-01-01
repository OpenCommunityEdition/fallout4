#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/alarmpackage.local.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/packagedefs.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

unsigned int Crime::CalculateValueofStolenItem() const {
    return iValue;
}

StopActorsRespondingToCrimeVisitor::StopActorsRespondingToCrimeVisitor(Crime *apCrime) : pCrime(apCrime) {}

bool Crime::IsCrimeViolent() {
    bool bviolent = false;
    PackageNS::CRIME_TYPE s = ecrime;
    if (s >= PackageNS::CRIME_TYPE_ATTACK && s <= PackageNS::CRIME_TYPE_MURDER)
        bviolent = true;
    return bviolent;
}

void Crime::SetCrimeTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    hCrimetarget = ahRef;
}

unsigned int Crime::GetRefCount() const {
    return iRefCount;
}

AlarmPackage::AlarmPackage() {}

bool AlarmPackage::IsCrimeInList(Crime *apCrime) {
    BSSimpleList<Crime *> *pkFirst = &Crimes;
    while (pkFirst && pkFirst->GetItem() != apCrime)
        pkFirst = pkFirst->GetNext();
    return pkFirst != 0;
}

void AlarmPackage::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::InitLoadGame(apLoadGameBuffer);
}
