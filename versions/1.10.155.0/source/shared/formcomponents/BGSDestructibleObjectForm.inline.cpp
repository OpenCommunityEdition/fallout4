// The inline functions and templates of headers that the original's compiler wrote out for BGSDestructibleObjectForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCriticalSection;
class __declspec(dllexport) DestructibleObjectStage;
class __declspec(dllexport) NiMatrix3;
struct __declspec(dllexport) SAVE_DESTRUCTIBLE_OBJECT_DATA;
class __declspec(dllexport) BGSObjectInstance;
class __declspec(dllexport) NiControllerManager;
class __declspec(dllexport) BGSDestructibleObjectForm;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) CFilter;
class __declspec(dllexport) IAnimationGraphManagerHolder;
class __declspec(dllexport) BSRangeNode;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) Explosion;
class __declspec(dllexport) BSFadeNode;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsblastnode.h"
#include "bsmain/bsdamagestage.h"
#include "bsmain/bsdebrisnode.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsrangenode.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsutilities.h"
#include "bsmain/queuedfiles.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::Add<BGSExplosion *, float>(BGSExplosion *, float);
template unsigned int BSTArray<NiNode *, BSTArrayHeapAllocator>::Add<BSBlastNode *>(BSBlastNode *);
template unsigned int BSTArray<NiNode *, BSTArrayHeapAllocator>::Add<BSDamageStage *>(BSDamageStage *);
template unsigned int BSTArray<NiNode *, BSTArrayHeapAllocator>::Add<BSDebrisNode *>(BSDebrisNode *);
template void BSTArray<NiNode *, BSTArrayHeapAllocator>::ConstructItems<NiNode *const &>(unsigned int, unsigned int, NiNode *const &);
template void BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::ConstructItems<BGSExplosion *, float>(unsigned int, unsigned int, BGSExplosion *, float);
template void BSTArray<NiNode *, BSTArrayHeapAllocator>::ConstructItems<BSBlastNode *>(unsigned int, unsigned int, BSBlastNode *);
template void BSTArray<NiNode *, BSTArrayHeapAllocator>::ConstructItems<BSDamageStage *>(unsigned int, unsigned int, BSDamageStage *);
template void BSTArray<NiNode *, BSTArrayHeapAllocator>::ConstructItems<BSDebrisNode *>(unsigned int, unsigned int, BSDebrisNode *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiControllerSequence *>(BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, NiControllerSequence *&) const;
template BSAutoLock<BSCriticalSection, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSCriticalSection &);
template BSAutoLockDefaultPolicy<BSCriticalSection>::BSAutoLockDefaultPolicy();
template BSTArray<NiNode *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::BSTArrayConstIterator(BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const *);
template BSTTuple<BGSExplosion *, float>::BSTTuple(BGSExplosion *const &, float const &);
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>::BSTTuple(BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const &);
template NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::NiTMapBase(unsigned int);
template NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::NiTMapItem();
template DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>::AllocNode::AllocNode();
template BSAutoLock<BSCriticalSection, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSCriticalSection>::~BSAutoLockDefaultPolicy();
template BSTArray<NiNode *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::~BSTArrayConstIterator();
template NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::~NiTMapBase();
template BGSObjectInstanceT<TESObjectWEAP> & BGSObjectInstanceT<TESObjectWEAP>::operator=(BGSObjectInstanceT<TESObjectWEAP> const &);
template bool BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::operator!=(BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> const &) const;
template QueuedFile * NiPointer<QueuedFile>::operator->() const;
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const & BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> & BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::operator++();
template unsigned int BSTArray<NiNode *, BSTArrayHeapAllocator>::Add(NiNode *const &);
template unsigned int BSTArray<NiNode *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSExplosion *, float>, BSScrapArrayAllocator>::AddUninitialized();
template void * DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>::Allocate();
template void BSTArray<NiNode *, BSTArrayHeapAllocator>::Clear(bool);
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::ClearValue(NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> *);
template void DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>::Deallocate(void *);
template void NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::DeleteItem(NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> *);
template void BSTArray<NiNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<float (*)(float), &FloatCeil>;
template NiNode *const & BSTArray<NiNode *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiControllerSequence *, BSTDefaultScatterTable<BSFixedString, NiControllerSequence *>>>::GetAt(BSFixedString const &, NiControllerSequence *&) const;
template BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, NiControllerSequence *&) const;
template void * NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::GetFirstPos() const;
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::GetNext(void *&, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &, unsigned int &) const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (Projectile::*)() const, &Projectile::GetShooter>;
template BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::IsKeysEqual(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::KeyToHashIndex(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>) const;
template void BSAutoLockDefaultPolicy<BSCriticalSection>::Lock(BSCriticalSection &);
template NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> * NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::NewItem();
template CombatThreatMap & BSTSingletonSDM<CombatThreatMap, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatThreatMap & BSTSingletonSDMBase<BSTSDMTraits<CombatThreatMap, BSTSingletonSDMOpStaticBuffer<CombatThreatMap>>>::QInstance();
template CombatThreatMap *& BSTSingletonSDMBase<BSTSDMTraits<CombatThreatMap, BSTSingletonSDMOpStaticBuffer<CombatThreatMap>>>::QInstancePtr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, NiControllerSequence *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template NiControllerSequence *const & BSTScatterTableDefaultKVStorage<BSFixedString, NiControllerSequence *>::QValue() const;
template NiControllerSequence *const & BSTScatterTableEntry<BSFixedString, NiControllerSequence *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<const BGSObjectInstanceT<TESObjectWEAP> & (Projectile::*)() const, &Projectile::QWeaponSource>;
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::RemoveAll();
template bool NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::RemoveAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::SetAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int);
template void NiTFlags<unsigned short, NiTimeController>::SetBit(bool, unsigned short);
template void NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::SetValue(NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int);
template void BSAutoLockDefaultPolicy<BSCriticalSection>::Unlock(BSCriticalSection &);
template BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::end() const;
