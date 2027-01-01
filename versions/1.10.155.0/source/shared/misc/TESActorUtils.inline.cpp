// The inline functions and templates of headers that the original's compiler wrote out for TESActorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEquipIndex;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BGSBodyPart;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/tesrace.h"

template EquipSlotData const & BSTArray<EquipSlotData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
