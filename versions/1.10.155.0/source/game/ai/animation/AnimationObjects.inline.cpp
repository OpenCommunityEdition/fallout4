// The inline functions and templates of headers that the original's compiler wrote out for AnimationObjects.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectANIO;

#include "bsanimation/bsanimationstream.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/tesforms/objects/tesobjectanio.h"

template bool BGSLoadGameBuffer::LoadFormID<TESObjectANIO>(TESObjectANIO *&);
template bool IAnimationStreamRead::Read<unsigned int>(unsigned int &);
template bool IAnimationStreamWrite::Write<unsigned int>(unsigned int const &);
