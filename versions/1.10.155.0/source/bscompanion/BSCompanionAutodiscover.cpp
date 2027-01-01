#include "bscompanion/bscompanionautodiscover.h"
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "BSCompanionAutodiscover.cpp"

BSCompanionAutodiscover::~BSCompanionAutodiscover() {}

void BSCompanionAutodiscover::Initialize() {
    bShouldRun = true;
    Thread.Start(sRun, this, "Auto-discover");
}

void BSCompanionAutodiscover::Shutdown() {
    bShouldRun = false;
    Thread.Close();
}

unsigned int BSCompanionAutodiscover::sRun(void *apArg) {
    BSASSERT(119, apArg != 0, "nullptr != pautoDiscover");
    static_cast<BSCompanionAutodiscover *>(apArg)->Run();
    return 0;
}

void BSCompanionAutodiscover::SetIsBusy(bool aIsBusy) {
    if (&QInstance())
        QInstance().bIsBusy = aIsBusy;
}
