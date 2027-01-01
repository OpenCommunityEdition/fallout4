#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/los/bgslosdata.h"
#include "shared/los/bgslosdata.local.h"
#include "shared/los/bgslosutilities.h"

BitReader::BitReader(unsigned char *apInput) : pInput(apInput), uiPosition(0) {}

bool BitReader::ReadBit() {
    unsigned int uiPosition2 = uiPosition;
    uiPosition = uiPosition2 + 1;
    return BGSLOSUtilities::TestBit(pInput, uiPosition2);
}

BGSLOSData::BGSLOSData() : pLOSData(0), pQuadGridOffsetArray(0), uiLOSDataSize(0), usIndexCount(0) {}
