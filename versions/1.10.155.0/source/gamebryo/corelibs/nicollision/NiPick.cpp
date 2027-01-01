#include "gamebryo/corelibs/nicollision/nipick.h"

void NiPick::ClearResultsArray(bool bDeallocateRecords) {
    m_pickResults.ClearArray(bDeallocateRecords);
}
