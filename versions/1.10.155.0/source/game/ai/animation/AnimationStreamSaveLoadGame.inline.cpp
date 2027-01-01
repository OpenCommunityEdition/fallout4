// The inline functions and templates of headers that the original's compiler wrote out for AnimationStreamSaveLoadGame.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) BGSSaveGameBuffer;

#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

template bool IAnimationStreamRead::Read<unsigned __int64>(unsigned __int64 &);
template bool IAnimationStreamWrite::Write<unsigned __int64>(unsigned __int64 const &);
