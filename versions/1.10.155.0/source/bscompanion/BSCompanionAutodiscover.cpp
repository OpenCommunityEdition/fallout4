#include "bscompanion/bscompanionautodiscover.h"
#include "bscore/bsassert.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssocketerror.h"

#undef BS_FILE
#define BS_FILE "BSCompanionAutodiscover.cpp"

const BSFixedString BSCompanionAutodiscover::IS_BUSY_KEY("IsBusy");
const BSFixedString BSCompanionAutodiscover::MACHINE_TYPE_KEY("MachineType");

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

bool BSCompanionAutodiscover::ContinueOnError(BSSocketError socketError) {
    return socketError == BSSocketError::WOULDBLOCK || socketError == BSSocketError::TIMEDOUT || socketError == BSSocketError::CONNRESET;
}

void BSCompanionAutodiscover::SetIsBusy(bool aIsBusy) {
    if (&QInstance())
        QInstance().bIsBusy = aIsBusy;
}
