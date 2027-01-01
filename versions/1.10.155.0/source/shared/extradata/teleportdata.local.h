#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct FILE_TELEPORT_DATA {
    unsigned int iLinkedDoorID;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
    unsigned int iTransitionCellID;
};
