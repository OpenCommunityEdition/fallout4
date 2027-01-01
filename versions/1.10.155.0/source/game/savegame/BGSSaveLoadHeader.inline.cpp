// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadHeader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSaveLoadManager;
class __declspec(dllexport) BGSSaveLoadFileEntry;

#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadmanager.h"

template BSTPoint2Base<unsigned int>::BSTPoint2Base(BSTPoint2Base<unsigned int> const &);
template bool BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator==(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
template bool BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator!=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
