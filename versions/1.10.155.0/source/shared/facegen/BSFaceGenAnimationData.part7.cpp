// @f4 0x140668750
// BSFaceGenAnimationData::KillSDM   bsfacegenanimationdata.cpp:248
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// Nothing to undo at shutdown: the setting handlers InitSDM installed stay in place.
// src: PC_PDB_2019 (the name, as the callers' copies declare it)
void BSFaceGenAnimationData::KillSDM()
{
}
