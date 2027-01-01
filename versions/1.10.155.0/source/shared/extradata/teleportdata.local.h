#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct FILE_TELEPORT_DATA {
    unsigned int iLinkedDoorID;  // 0x0
    NiPoint3 position;  // 0x4
    NiPoint3 rotation;  // 0x10
    unsigned char cFlags;  // 0x1c
    unsigned int iTransitionCellID;  // 0x20
};
