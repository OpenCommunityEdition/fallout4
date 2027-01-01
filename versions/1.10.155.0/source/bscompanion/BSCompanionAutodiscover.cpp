#include "bscompanion/bscompanionautodiscover.h"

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
    static_cast<BSCompanionAutodiscover *>(apArg)->Run();
    return 0;
}

void BSCompanionAutodiscover::SetIsBusy(bool aIsBusy) {
    if (&QInstance())
        QInstance().bIsBusy = aIsBusy;
}
