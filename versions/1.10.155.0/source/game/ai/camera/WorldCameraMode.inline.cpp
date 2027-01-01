// The inline functions and templates of headers that the original's compiler wrote out for WorldCameraMode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "game/ai/camera/worldcameramode.local.h"
#include "shared/fileio/tes.h"
#include "shared/misc/gridcell.h"
#include "shared/tesforms/world/tesobjectcell.h"

template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<CullCellNodeFunctor>(CullCellNodeFunctor const &, TESObjectCELL *);
template BSContainer::ForEachResult TES::ForEachLoadedCell<CullCellNodeFunctor>(CullCellNodeFunctor const &, TESObjectCELL *) const;
