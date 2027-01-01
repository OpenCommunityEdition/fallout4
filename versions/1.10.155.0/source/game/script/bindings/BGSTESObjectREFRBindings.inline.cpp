// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectREFRBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) AnimCallbackMgr; }
class __declspec(dllexport) TrapData;
class __declspec(dllexport) IOManager;

#include <functional>
#include <xmmintrin.h>
#include <xtr1common>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/iomanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgstesobjectrefrbindings.local.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "shared/ai/actorvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/havok/testraplistener.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESNPC)(const TESNPC *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESNPC>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSLocation)(const BGSLocation *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSLocation>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSScene)(const BGSScene *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSScene>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSEncounterZone)(const BGSEncounterZone *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSEncounterZone>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESFaction)(const TESFaction *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESFaction>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESKey)(const TESKey *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESKey>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectCELL)(const TESObjectCELL *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectCELL>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSVoiceType)(const BGSVoiceType *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSVoiceType>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESWorldSpace)(const TESWorldSpace *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESWorldSpace>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
void (*pBSScript_Internal_BindCObject_TESNPC)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESNPC *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESNPC>;
void (*pBSScript_Internal_BindCObject_BGSLocation)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSLocation *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSLocation>;
void (*pBSScript_Internal_BindCObject_BGSScene)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSScene *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSScene>;
void (*pBSScript_Internal_BindCObject_BGSEncounterZone)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSEncounterZone *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSEncounterZone>;
void (*pBSScript_Internal_BindCObject_TESFaction)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESFaction *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESFaction>;
void (*pBSScript_Internal_BindCObject_TESKey)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESKey *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESKey>;
void (*pBSScript_Internal_BindCObject_TESObjectCELL)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectCELL *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectCELL>;
void (*pBSScript_Internal_BindCObject_BGSVoiceType)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSVoiceType *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSVoiceType>;
void (*pBSScript_Internal_BindCObject_TESWorldSpace)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESWorldSpace *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESWorldSpace>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSLocationRefType)(const BGSLocationRefType *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSLocationRefType>;
void (*pBSScript_Internal_BindCObject_BGSLocationRefType)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSLocationRefType *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSLocationRefType>;
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::AddItemFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::ApplyHavokImpulseFunctor *);
template BSScript::ArrayWrapper<TESObjectREFR *>::ArrayWrapper(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, BSScript::IVirtualMachine &);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::ClearDestructionFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::DamageObjectFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::DeleteFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::DisableFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::DropObjectFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::DropRefFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::EnableFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::ForceAddRemoveRagdollFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::MoveToFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::MoveToNearestNavmeshLocFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::MoveToOwnEditorLocFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::NonLatentDeleteFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::RemoveComponentFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::RemoveItemFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::ResetFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SetAngleFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SetMotionTypeFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SetPositionFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SetScaleFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::WaitFor3DFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::WaitForResourceRecalcFunctor *);
template unsigned int BSTArray<BGSComponent const *, BSScrapArrayAllocator>::Add<BGSComponent *>(BGSComponent *);
template unsigned int BSTArray<TESForm *, BSScrapArrayAllocator>::Add<TESBoundObject *>(TESBoundObject *);
template unsigned int BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::Add<TESForm *, BGSTypedFormValuePair::SharedVal>(TESForm *, BGSTypedFormValuePair::SharedVal);
template unsigned int AddUnique<TESBoundObject *, BSScrapArrayAllocator>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> &, TESBoundObject *const &);
template void BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::ConstructItems<BGSLocationRefType *const &>(unsigned int, unsigned int, BGSLocationRefType *const &);
template void BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::ConstructItems<GameScript::FadeStatus const &>(unsigned int, unsigned int, GameScript::FadeStatus const &);
template void BSTArray<BGSComponent const *, BSScrapArrayAllocator>::ConstructItems<BGSComponent *>(unsigned int, unsigned int, BGSComponent *);
template void BSTArray<TESForm *, BSScrapArrayAllocator>::ConstructItems<TESBoundObject *>(unsigned int, unsigned int, TESBoundObject *);
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::ConstructItems<TESForm *, BGSTypedFormValuePair::SharedVal>(unsigned int, unsigned int, TESForm *, BGSTypedFormValuePair::SharedVal);
template void ExtraDataList::ForEachLinkedRefChild<GameScript::GetWorkshopOwnedObjectsLinkedRefChildVisitor>(GameScript::GetWorkshopOwnedObjectsLinkedRefChildVisitor &, BGSKeyword *);
template void ExtraDataList::ForEachLinkedRefChild<GameScript::GetWorkshopResourceObjectsLinkedRefChildVisitor>(GameScript::GetWorkshopResourceObjectsLinkedRefChildVisitor &, BGSKeyword *);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[17]>(char const (&)[17], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[23]>(char const (&)[23], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[23]>(char const (&)[23], BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[31]>(char const (&)[31], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[73]>(char const (&)[73], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[86]>(char const (&)[86], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[89]>(char const (&)[89], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[97]>(char const (&)[97], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[100]>(char const (&)[100], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSStorageDefs::ErrorCode BSStorage::Read<float>(float &) const;
template void BSScript::ArrayWrapper<BGSLocationRefType *>::ReplaceArray<BSScrapArrayAllocator>(BSTArray<BGSLocationRefType *, BSScrapArrayAllocator> const &, BSScript::IVirtualMachine &);
template void BSScript::ArrayWrapper<TESObjectREFR *>::ReplaceArray<BSScrapArrayAllocator>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, BSScript::IVirtualMachine &);
template void BSScript::ArrayWrapper<BGSLocationRefType *>::ReplaceArray<BSTArrayHeapAllocator>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BSScript::IVirtualMachine &);
template BSStorageDefs::ErrorCode BSStorage::Write<float>(float);
template void BSStorageDefs::StreamBuffer::Write<float>(float);
template BSStorageDefs::ErrorCode BSStorage::Write<bool>(bool);
template void BSStorageDefs::StreamBuffer::Write<bool>(bool);
template ExtraDataList & std::forward<ExtraDataList &>(ExtraDataList &);
template std::function<void (ExtraDataList &)> && std::forward<std::function<void (ExtraDataList &)>>(std::function<void (ExtraDataList &)> &);
template GameScript::AnimCallbackMgr::AnimEvent && std::move<GameScript::AnimCallbackMgr::AnimEvent &>(GameScript::AnimCallbackMgr::AnimEvent &);
template BSScript::ArrayWrapper<float>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<float>::ArrayWrapper(BSScript::ArrayWrapper<float> const &);
template BSScript::ArrayWrapper<BGSLocationRefType *>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<BGSLocationRefType *>::ArrayWrapper(BSScript::ArrayWrapper<BGSLocationRefType *> const &);
template BSScript::ArrayWrapper<TESObjectREFR *>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<TESObjectREFR *>::ArrayWrapper(BSScript::ArrayWrapper<TESObjectREFR *> const &);
template BSScrapArray<BGSLocationRefType *>::BSScrapArray(unsigned int);
template BSScrapArray<BGSComponent const *>::BSScrapArray();
template BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSComponent const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSComponent const *>::BSTArrayConstIterator(BGSComponent const *const *);
template BSTArrayConstIterator<GameScript::FadeStatus>::BSTArrayConstIterator(GameScript::FadeStatus const *);
template BSTArrayConstIterator<GameScript::FadeStatus>::BSTArrayConstIterator(BSTArrayConstIterator<GameScript::FadeStatus> const &);
template BSTArrayIterator<BGSComponent const *>::BSTArrayIterator(BGSComponent const **);
template BSTArrayIterator<GameScript::FadeStatus>::BSTArrayIterator(GameScript::FadeStatus *);
template BSTArrayIterator<GameScript::FadeStatus>::BSTArrayIterator(BSTArrayIterator<GameScript::FadeStatus> const &);
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<GameScript::AnimCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>::BSTTuple(TESForm *const &, BGSTypedFormValuePair::SharedVal const &);
template GameScript::ConcreteDelayFunctorFactory<GameScript::AddItemFunctor, 19>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ApplyHavokImpulseFunctor, 16>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ClearDestructionFunctor, 27>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DamageObjectFunctor, 2>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DeleteFunctor, 5>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DisableFunctor, 4>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DropObjectFunctor, 12>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DropRefFunctor, 30>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::EnableFunctor, 3>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ForceAddRemoveRagdollFunctor, 15>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToFunctor, 0>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToNearestNavmeshLocFunctor, 26>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToOwnEditorLocFunctor, 1>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::NonLatentDeleteFunctor, 9>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::RemoveComponentFunctor, 29>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::RemoveItemFunctor, 23>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ResetFunctor, 17>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetAngleFunctor, 7>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetMotionTypeFunctor, 8>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetPositionFunctor, 6>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetScaleFunctor, 11>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::WaitFor3DFunctor, 24>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::WaitForResourceRecalcFunctor, 28>::ConcreteDelayFunctorFactory();
template std::function<void (ExtraDataList &)>::function(std::function<void (ExtraDataList &)> &&);
template BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSComponent const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSComponent const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<GameScript::FadeStatus>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSComponent const *>::~BSTArrayIterator();
template BSTArrayIterator<GameScript::FadeStatus>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<GameScript::AnimCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::~BSTSingletonSDMOpStaticBuffer();
template BSTThreadScrapFunction<void (ExtraDataList &)>::~BSTThreadScrapFunction();
template GameScript::ConcreteDelayFunctorFactory<GameScript::AddItemFunctor, 19>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ApplyHavokImpulseFunctor, 16>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ClearDestructionFunctor, 27>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DamageObjectFunctor, 2>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DeleteFunctor, 5>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DisableFunctor, 4>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DropObjectFunctor, 12>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::DropRefFunctor, 30>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::EnableFunctor, 3>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ForceAddRemoveRagdollFunctor, 15>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToFunctor, 0>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToNearestNavmeshLocFunctor, 26>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToOwnEditorLocFunctor, 1>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::NonLatentDeleteFunctor, 9>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::RemoveComponentFunctor, 29>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::RemoveItemFunctor, 23>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ResetFunctor, 17>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetAngleFunctor, 7>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetMotionTypeFunctor, 8>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetPositionFunctor, 6>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SetScaleFunctor, 11>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::WaitFor3DFunctor, 24>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::WaitForResourceRecalcFunctor, 28>::~ConcreteDelayFunctorFactory();
template std::_Func_base<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<void (ExtraDataList &)>::~function();
template BSTArrayIterator<GameScript::FadeStatus> const & BSTArrayIterator<GameScript::FadeStatus>::operator=(BSTArrayIterator<GameScript::FadeStatus> const &);
template bool BSTArrayConstIterator<BGSComponent const *>::operator!=(BSTArrayConstIterator<BGSComponent const *> const &) const;
template bool BSTArrayConstIterator<GameScript::FadeStatus>::operator!=(BSTArrayConstIterator<GameScript::FadeStatus> const &) const;
template float const & BSTArray<float, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSLocationRefType *const & BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSComponent const *& BSTArrayIterator<BGSComponent const *>::operator*() const;
template GameScript::FadeStatus & BSTArrayIterator<GameScript::FadeStatus>::operator*() const;
template BSTArrayIterator<BGSComponent const *> & BSTArrayIterator<BGSComponent const *>::operator++();
template BSTArrayIterator<GameScript::FadeStatus> & BSTArrayIterator<GameScript::FadeStatus>::operator++();
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(ExtraDataList &) const;
template unsigned int BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::Add(BGSLocationRefType *const &);
template unsigned int BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>::Add(GameScript::AnimCallbackMgr::AnimEvent &&);
template unsigned int BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::Add(GameScript::FadeStatus &&);
template unsigned int BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::Add(GameScript::FadeStatus const &);
template unsigned int BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSComponent const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSComponent const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::Clear(bool);
template GameScript::AnimCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::Create();
template void BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::Destroy(GameScript::AnimCallbackMgr *);
template void BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSComponent const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template TESForm *const & BSTArray<TESForm *, BSScrapArrayAllocator>::GetAt(BSTArrayConstIterator<TESForm *>) const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::AddItemFunctor, 19>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::ApplyHavokImpulseFunctor, 16>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::ClearDestructionFunctor, 27>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::DamageObjectFunctor, 2>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::DeleteFunctor, 5>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::DisableFunctor, 4>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::DropObjectFunctor, 12>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::DropRefFunctor, 30>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::EnableFunctor, 3>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::ForceAddRemoveRagdollFunctor, 15>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToFunctor, 0>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToNearestNavmeshLocFunctor, 26>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToOwnEditorLocFunctor, 1>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::NonLatentDeleteFunctor, 9>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::RemoveComponentFunctor, 29>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::RemoveItemFunctor, 23>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::ResetFunctor, 17>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::SetAngleFunctor, 7>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::SetMotionTypeFunctor, 8>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::SetPositionFunctor, 6>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::SetScaleFunctor, 11>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::WaitFor3DFunctor, 24>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::WaitForResourceRecalcFunctor, 28>::GetFunctorType() const;
template unsigned int BSTArray<TESForm *, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<TESForm *>);
template unsigned int BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<GameScript::FadeStatus>);
template void BSTSingletonSDM<GameScript::AnimCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::InitSDM();
template bool BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template struct Emit<bool (*)(GameScript::RefrOrInventoryObj &), &BSScript::SelfTraits<GameScript::RefrOrInventoryObj>::IsValid>;
template bool BSScript::SelfTraits<TESObjectREFR>::IsValid(TESObjectREFR *&);
template void BSTSingletonSDM<GameScript::AnimCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::KillSDM();
template void BSTArray<TESForm *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void * BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::QBuffer();
template struct Emit<bool (BGSInventoryItem::ModifyModDataFunctor::*)() const, &BGSInventoryItem::ModifyModDataFunctor::QEquipLocked>;
template struct Emit<TESBoundObject * (BGSInventoryItem::ModifyModDataFunctor::*)() const, &BGSInventoryItem::ModifyModDataFunctor::QFoundObject>;
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSScript::TypeInfo BSScript::ArrayWrapper<float>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::ArrayWrapper<BGSLocationRefType *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::ArrayWrapper<TESObjectREFR *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::ArrayWrapper<float>::QVariable() const;
template BSScript::Variable BSScript::ArrayWrapper<BGSLocationRefType *>::QVariable() const;
template BSScript::Variable BSScript::ArrayWrapper<TESObjectREFR *>::QVariable() const;
template void BSTArray<TESForm *, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<TESForm *>);
template BSTArrayIterator<GameScript::FadeStatus> BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<GameScript::FadeStatus>);
template BSTArrayIterator<GameScript::FadeStatus> BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<GameScript::FadeStatus>);
template void BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template struct Emit<void (TESObjectREFR::*)(bool), &TESObjectREFR::SetNoFavorAllowed>;
template struct Emit<GameScript::RefrOrInventoryObj * (*)(GameScript::RefrOrInventoryObj &), &BSScript::SelfTraits<GameScript::RefrOrInventoryObj>::TypeToPointer>;
template TESObjectREFR * BSScript::SelfTraits<TESObjectREFR>::TypeToPointer(TESObjectREFR *&);
template bool std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Resetm(std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> &&);
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayIterator<BGSComponent const *> BSTArray<BGSComponent const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<GameScript::FadeStatus> BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSComponent const *> BSTArray<BGSComponent const *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<GameScript::FadeStatus> BSTArray<GameScript::FadeStatus, BSTArrayHeapAllocator>::end();
