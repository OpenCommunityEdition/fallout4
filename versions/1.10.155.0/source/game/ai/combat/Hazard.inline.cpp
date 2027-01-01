// The inline functions and templates of headers that the original's compiler wrote out for Hazard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSHazard;

#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/tesforms/objects/bgshazard.h"

template bool BGSLoadGameBuffer::LoadFormID<BGSHazard>(BGSHazard *&);
