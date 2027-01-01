#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

unsigned int NiTimeController::ItemsInList() const {
    unsigned int uiCount = 0;
    for (const NiTimeController * pkControl = this; pkControl; pkControl = pkControl->m_spNext)
        ++uiCount;
    return uiCount;
}

void NiTimeController::OnPreDisplay() {
}
