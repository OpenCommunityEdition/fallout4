// The inline functions and templates of headers that the original's compiler wrote out for BipedAnim.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCloningProcess;
namespace BSModelDB { class __declspec(dllexport) HandleListHead; }
class __declspec(dllexport) OwnedController;
class __declspec(dllexport) BGSObjectInstance;
namespace InventoryInterface { class __declspec(dllexport) Handle; }
class __declspec(dllexport) NiNode;
class __declspec(dllexport) BSFlattenedBoneRef;
class __declspec(dllexport) WeaponAnimationGraphManagerHolder;
class __declspec(dllexport) NiObject;
namespace BSConnectPoint { class __declspec(dllexport) Parents; }
class __declspec(dllexport) TESObjectARMO;
class __declspec(dllexport) BipedAnim;
class __declspec(dllexport) TESBipedModelForm;
class __declspec(dllexport) TESObjectARMA;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) TESModel;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) NiStringExtraData;
class __declspec(dllexport) Main;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) BSBehaviorGraphExtraData;
class __declspec(dllexport) BSClothExtraData;
class __declspec(dllexport) BGSTextureSet;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSEquipIndex;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) NiAVObject;
namespace BSSkin { class __declspec(dllexport) Instance; }
class __declspec(dllexport) NiCloningProcess;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsclothextradata.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsbehaviorgraphextradata.h"
#include "bsmain/bscloningprocess.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistringextradata.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/animation/weaponanimationgraphmanagerholder.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/formcomponents/tesbipedmodelform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanim.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarma.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BGSObjectInstance::operator==<TESForm const>(TESForm const *) const;
template bool BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::operator==<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BGSObjectInstance::operator==<TESForm>(TESForm *) const;
template bool BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator!=<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BGSObjectInstance::operator!=<TESObjectARMA>(TESObjectARMA *) const;
template struct EmitConversion<BGSObjectInstance, TESAmmo *>;
template struct EmitConversion<BGSObjectInstance, TESObjectLIGH *>;
template struct EmitConversion<BGSObjectInstance, TESObjectWEAP *>;
template unsigned int BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::Add<NiAVObject *>(NiAVObject *);
template void AllocateSufficient<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, unsigned int);
template BGSKeyword * BSBetaDyncast<BGSKeyword *, TESForm *>(TESForm *);
template void BSSwap<BSModelDB::HandleListHead::HandleList *>(BSModelDB::HandleListHead::HandleList *&, BSModelDB::HandleListHead::HandleList *&);
template void BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::ConstructItems<BGSObjectInstance const &>(unsigned int, unsigned int, BGSObjectInstance const &);
template void BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::ConstructItems<NiAVObject *>(unsigned int, unsigned int, NiAVObject *);
template unsigned int Find<BGSObjectInstance, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>, BSTArrayHeapAllocator, BGSObjectInstance>(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &, BGSObjectInstance const &, unsigned int, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance> const &);
template ModelReferenceEffect * ReferenceEffect::InstantiateBipedAnimHitEffect<BGSArtObject, ModelReferenceEffect>(TESObjectREFR *, BGSArtObject *);
template bool IsInArray<BGSObjectInstance, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>, BSTArrayHeapAllocator, BGSObjectInstance>(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &, BGSObjectInstance const &, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance> const &);
template bool IsInArray<BGSObjectInstance, BSTArrayHeapAllocator, BGSObjectInstance>(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &, BGSObjectInstance const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<DoAdjustSkinComplexion>(NiAVObject *, DoAdjustSkinComplexion &);
template BSModelDB::HandleListHead::HandleList *&& std::move<BSModelDB::HandleListHead::HandleList *&>(BSModelDB::HandleListHead::HandleList *&);
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const && std::move<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &>(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const && std::move<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &);
template BGSObjectInstanceT<TESObjectARMO>::BGSObjectInstanceT(TESObjectARMO *, TBO_InstanceData *);
template BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(BGSObjectInstance const &);
template BSScrapArray<NiPointer<NiAVObject>>::BSScrapArray(unsigned int);
template BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<NiAVObject const *>::BSTArrayConstIterator(NiAVObject const *const *);
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BipedAnim *);
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(WeaponAnimationGraphManagerHolder *);
template BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiPointer<BSClothExtraData>::NiPointer(BSClothExtraData *);
template NiPointer<BSFaceGenNiNode>::NiPointer(BSFaceGenNiNode *);
template NiPointer<BSLight>::NiPointer();
template NiPointer<ModelReferenceEffect>::NiPointer();
template NiPointer<NiLight>::NiPointer(NiLight *);
template NiPointer<NiLight>::NiPointer();
template NiPointer<NiObject>::NiPointer(NiObject *);
template NiPointer<NiObject>::NiPointer();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::RHandleType(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &);
template BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<NiAVObject const *>::~BSTArrayConstIterator();
template BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<BSClothExtraData>::~NiPointer();
template NiPointer<ModelReferenceEffect>::~NiPointer();
template NiPointer<NiObject>::~NiPointer();
template BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::operator=(WeaponAnimationGraphManagerHolder *);
template NiPointer<ModelReferenceEffect> & NiPointer<ModelReferenceEffect>::operator=(NiPointer<ModelReferenceEffect> const &);
template NiPointer<ModelReferenceEffect> & NiPointer<ModelReferenceEffect>::operator=(ModelReferenceEffect *);
template NiPointer<NiNode> & NiPointer<NiNode>::operator=(NiPointer<NiNode> const &);
template NiPointer<NiObject> & NiPointer<NiObject>::operator=(NiObject *);
template NiPointer<NiTexture> & NiPointer<NiTexture>::operator=(NiPointer<NiTexture> const &);
template bool BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::operator==(WeaponAnimationGraphManagerHolder const *) const;
template bool NiPointer<TESObjectREFR>::operator==(TESObjectREFR *) const;
template bool BSTArrayConstIterator<NiAVObject const *>::operator!=(BSTArrayConstIterator<NiAVObject const *> const &) const;
template bool BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::operator!=(WeaponAnimationGraphManagerHolder const *) const;
template bool NiPointer<BSClothExtraData>::operator!=(BSClothExtraData *) const;
template bool NiPointer<NiAVObject>::operator!=(NiPointer<NiAVObject> const &) const;
template bool NiPointer<NiNode>::operator!=(NiNode *) const;
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<BSClothExtraData>, BSClothExtraData *>;
template struct EmitConversion<NiPointer<BSFaceGenNiNode>, BSFaceGenNiNode *>;
template struct EmitConversion<NiPointer<ModelReferenceEffect>, ModelReferenceEffect *>;
template struct EmitConversion<NiPointer<NiLight>, NiLight *>;
template struct EmitConversion<NiPointer<NiObject>, NiObject *>;
template struct EmitConversion<hkRefPtr<hclBSWorld>, hclBSWorld *>;
template TESObjectARMO * BGSObjectInstanceT<TESObjectARMO>::operator->() const;
template WeaponAnimationGraphManagerHolder * BSTSmartPointer<WeaponAnimationGraphManagerHolder, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template NiObject * NiPointer<NiObject>::operator->() const;
template NiAVObject const *const & BSTArrayConstIterator<NiAVObject const *>::operator*() const;
template NiAVObject & NiPointer<NiAVObject>::operator*() const;
template NiNode & NiPointer<NiNode>::operator*() const;
template BSTArrayConstIterator<NiAVObject const *> & BSTArrayConstIterator<NiAVObject const *>::operator++();
template BSConnectPoint::Parent * BSTSmartPointerIntrusiveRefCount<BSConnectPoint::Parent>::Acquire(BSConnectPoint::Parent *);
template WeaponAnimationGraphManagerHolder * BSTSmartPointerIntrusiveRefCount<WeaponAnimationGraphManagerHolder>::Acquire(WeaponAnimationGraphManagerHolder *);
template BSClothExtraData * NiPointer<BSClothExtraData>::Acquire(BSClothExtraData *);
template BSFaceGenNiNode * NiPointer<BSFaceGenNiNode>::Acquire(BSFaceGenNiNode *);
template ModelReferenceEffect * NiPointer<ModelReferenceEffect>::Acquire(ModelReferenceEffect *);
template NiObject * NiPointer<NiObject>::Acquire(NiObject *);
template unsigned int BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::Add(BGSObjectInstance const &);
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Add(BSFixedString const &);
template struct Emit<BSModelDB::HandleListHead::HandleList * (*)(BSModelDB::HandleListHead::HandleList *, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&), &BSModelDB::HandleListHead::HandleList::AddTo>;
template unsigned int BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::AddUninitialized();
template NiPointer<NiAVObject> * NiTNewInterface<NiPointer<NiAVObject>>::Allocate(unsigned int);
template void BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::Clear(bool);
template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::Compact();
template void NiTNewInterface<NiPointer<NiAVObject>>::Deallocate(NiPointer<NiAVObject> *);
template void BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::QAllocSize() const;
template BGSDismembermentManager & BSTSingletonSDM<BGSDismembermentManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSDismembermentManager & BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInstance();
template TESObjectWEAP::InstanceData const * BGSObjectInstanceT<TESObjectWEAP>::QInstanceData() const;
template BGSDismembermentManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInstancePtr();
template TESObjectARMO * BGSObjectInstanceT<TESObjectARMO>::QObject() const;
template void BSTSmartPointerIntrusiveRefCount<WeaponAnimationGraphManagerHolder>::Release(WeaponAnimationGraphManagerHolder *);
template void NiPointer<BSClothExtraData>::Release(BSClothExtraData *);
template void NiPointer<ModelReferenceEffect>::Release(ModelReferenceEffect *);
template void NiPointer<NiObject>::Release(NiObject *);
template bool BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::UpdateSize();
template BSTArrayConstIterator<NiAVObject const *> BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiAVObject const *> BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::end() const;
template hclBSWorld * hkRefPtr<hclBSWorld>::val() const;

#ifdef BETAVERSION
template BSBehaviorGraphExtraData * NiAssertCastHelper<BSBehaviorGraphExtraData, NiExtraData>(NiExtraData *);
template BSClothExtraData * NiAssertCastHelper<BSClothExtraData, NiExtraData>(NiExtraData *);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > && a0) { ::new (p) BSModelDB::HandleListHead::HandleList(static_cast<const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&>(a0)); }
#pragma inline_depth()
