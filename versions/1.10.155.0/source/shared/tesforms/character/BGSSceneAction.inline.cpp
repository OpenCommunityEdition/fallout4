// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSceneActionDialogue;
class __declspec(dllexport) BGSSceneActionNPCResponseDialogue;
class __declspec(dllexport) BGSSceneActionPackage;
class __declspec(dllexport) BGSSceneActionRadio;
class __declspec(dllexport) BGSSceneAction;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactiondialogue.h"
#include "shared/tesforms/character/bgssceneactionnpcresponsedialogue.h"
#include "shared/tesforms/character/bgssceneactionpackage.h"
#include "shared/tesforms/character/bgssceneactionradio.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSSceneActionDialogue *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BGSSceneActionDialogue *const &, FOVDATA const &) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>>>::Remove(BGSSceneActionDialogue *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSSceneActionDialogue *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSSceneActionDialogue *const &);
