// The inline functions and templates of headers that the original's compiler wrote out for TESActorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEquipIndex;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BGSBodyPart;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/tesrace.h"

template EquipSlotData const & BSTArray<EquipSlotData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
