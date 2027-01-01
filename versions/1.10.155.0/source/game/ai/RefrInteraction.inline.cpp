// The inline functions and templates of headers that the original's compiler wrote out for RefrInteraction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/refrinteraction.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrInteraction::INTERACT_METHOD>, BSTStaticHashMapBase<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<IBSTCreator<RefrInteraction> const *>(BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, RefrInteraction::INTERACT_METHOD const &, IBSTCreator<RefrInteraction> const *&) const;
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(RefrInteraction *);
template RefrInteraction * BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>::Create(RefrInteraction::INTERACT_METHOD const &);
template bool BSTHashMapBase<BSTHashMapTraits<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, BSTStaticHashMapBase<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *>>>::GetAt(RefrInteraction::INTERACT_METHOD const &, IBSTCreator<RefrInteraction> const *&) const;
template BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrInteraction::INTERACT_METHOD>, BSTStaticHashMapBase<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, RefrInteraction::INTERACT_METHOD const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrInteraction::INTERACT_METHOD>, BSTStaticHashMapBase<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(RefrInteraction::INTERACT_METHOD const &, IBSTCreator<RefrInteraction> const *&) const;
template IBSTCreator<RefrInteraction> const * BSTFactoryManager<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction>, 2, ::BSTSingletonImplicit>::GetFactory(RefrInteraction::INTERACT_METHOD const &);
template BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrInteraction::INTERACT_METHOD>, BSTStaticHashMapBase<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
