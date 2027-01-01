// The inline functions and templates of headers that the original's compiler wrote out for FreeCameraState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

template void BGSLoadGameBuffer::LoadData<float>(BSTPoint2<float, BSTPointDefaultOps<float>> *, unsigned int);
template void BGSSaveGameBuffer::SaveData<float>(BSTPoint2<float, BSTPointDefaultOps<float>> const *, unsigned int, unsigned int);
