// The inline functions and templates of headers that the original's compiler wrote out for VATSMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDActionPointData;
namespace Scaleform { class __declspec(dllexport) RefCountImplCore; }
class __declspec(dllexport) SWFToCodeFunctionHandler;
class __declspec(dllexport) ShowingVATSCritAnim;
class __declspec(dllexport) VATSCommandTargetEvent;
class __declspec(dllexport) VATSForcedEnemyHealthPercentEvent;
namespace Scaleform { namespace GFx { class __declspec(dllexport) FunctionHandler; } }
class __declspec(dllexport) PlayerControls;
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) ScreenSplatter;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) PlayerCharacter;
namespace VATSCamera { class __declspec(dllexport) BaseCamera; }
class __declspec(dllexport) VatsEffectTarget;
class __declspec(dllexport) BGSEquipIndex;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) FavoritesManager;
class __declspec(dllexport) bhkCollisionQueryRequest;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) ImageSpaceModifierInstance;

#include <memory>
#include <new>
#include <xmemory0>
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bscore/bsweightedrandom.h"
#include "bshavok/bhkcollisionquery.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/vatscamerastates.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/vatsmenu.h"
#include "game/interface/menus/vatsmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/actorvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/screensplatter.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "shared/ai/actionpoints.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(HUDActionPointData *, std::default_delete<HUDActionPointData>);
template std::default_delete<UIMessage>::default_delete(std::default_delete<HUDActionPointData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> &&, void **);
template bool operator==<TESObjectREFR *, BGSBodyPart const *>(BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &, BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &);
template bool BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator==<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator!=<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void VATSCamera::Camera::ActivateState<VATSCamera::ActorLookCameraState, VATSCamera::ActorLookCameraState::Data>(VATSCamera::ActorLookCameraState::Data const &, float);
template void VATSCamera::Camera::ActivateState<VATSCamera::LookAtCameraState, VATSCamera::LookAtCameraState::Data>(VATSCamera::LookAtCameraState::Data const &, float);
template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<VATSMenuPrivate::VatsMenuObj> *>(BSTFunction<VATSMenuPrivate::VatsMenuObj> *);
template unsigned int BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::Add<VATSMenuPrivate::VatsMenuObj::FXPartInfo *>(VATSMenuPrivate::VatsMenuObj::FXPartInfo *);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<VATSMenuPrivate::VatsMenuObj *>(VATSMenuPrivate::VatsMenuObj *);
template unsigned int BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::Add<BGSBodyPart const *, NiAVObject *>(BGSBodyPart const *, NiAVObject *);
template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template VATSMenuPrivate::VatsMenuObj::FXPartInfo & BSGFxDisplayObject::AddChild<BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, 16>, VATSMenuPrivate::VatsMenuObj::FXPartInfo::PartInfoInit>(BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, 16> &, VATSMenuPrivate::VatsMenuObj::FXPartInfo::PartInfoInit const &);
template void UsesBSGFXFunctionHandler::AddFunction<VATSMenuPrivate::VatsMenuObj>(VATSMenuPrivate::VatsMenuObj &, void (VATSMenuPrivate::VatsMenuObj::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template void UIMessageQueue::AddMessage<HUDActionPointData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> &);
template unsigned int ArrayPartitionRecursive<VATSMenuPrivate::TargetHeading, int (VATSMenuPrivate::TargetHeading const &, VATSMenuPrivate::TargetHeading const &), BSTArrayHeapAllocator>(BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator> &, int (&)(VATSMenuPrivate::TargetHeading const &, VATSMenuPrivate::TargetHeading const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<VATSMenuPrivate::TargetHeading, int (VATSMenuPrivate::TargetHeading const &, VATSMenuPrivate::TargetHeading const &), BSTArrayHeapAllocator>(BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator> &, int (&)(VATSMenuPrivate::TargetHeading const &, VATSMenuPrivate::TargetHeading const &), unsigned int, unsigned int);
template BSUIScaleformData * BSBetaDyncast<BSUIScaleformData *, IUIMessageData *>(IUIMessageData *);
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template void BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &>(unsigned int, unsigned int, BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &);
template void BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::ConstructItems<VATSMenuPrivate::ActionInfo const &>(unsigned int, unsigned int, VATSMenuPrivate::ActionInfo const &);
template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::ConstructItems<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> const &>(unsigned int, unsigned int, BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> const &);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<VATSMenuPrivate::VatsMenuObj> *>(unsigned int, unsigned int, BSTFunction<VATSMenuPrivate::VatsMenuObj> *);
template void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::ConstructItems<VATSMenuPrivate::VatsMenuObj::FXPartInfo *>(unsigned int, unsigned int, VATSMenuPrivate::VatsMenuObj::FXPartInfo *);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<VATSMenuPrivate::VatsMenuObj *>(unsigned int, unsigned int, VATSMenuPrivate::VatsMenuObj *);
template void BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(unsigned int, unsigned int, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template unsigned int Find<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, NiPointer<TESObjectREFR>>, BSScrapArrayAllocator, NiPointer<TESObjectREFR>>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, NiPointer<TESObjectREFR> const &, unsigned int, ArrayEqualFunctor<TESObjectREFR *, NiPointer<TESObjectREFR>> const &);
template unsigned int Find<TESObjectREFR *, BSScrapArrayAllocator, NiPointer<TESObjectREFR>>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, NiPointer<TESObjectREFR> const &);
template unsigned int Find<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, ArrayEqualFunctor<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSTTuple<TESObjectREFR *, BGSBodyPart const *>>, BSScrapArrayAllocator, BSTTuple<TESObjectREFR *, BGSBodyPart const *>>(BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator> const &, BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &, unsigned int, ArrayEqualFunctor<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSTTuple<TESObjectREFR *, BGSBodyPart const *>> const &);
template unsigned int Find<NiPointer<TESObjectREFR>, ArrayEqualFunctor<NiPointer<TESObjectREFR>, NiPointer<TESObjectREFR>>, BSTArrayHeapAllocator, NiPointer<TESObjectREFR>>(BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const &, NiPointer<TESObjectREFR> const &, unsigned int, ArrayEqualFunctor<NiPointer<TESObjectREFR>, NiPointer<TESObjectREFR>> const &);
template bool IsInArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, ArrayEqualFunctor<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSTTuple<TESObjectREFR *, BGSBodyPart const *>>, BSScrapArrayAllocator, BSTTuple<TESObjectREFR *, BGSBodyPart const *>>(BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator> const &, BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &, ArrayEqualFunctor<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSTTuple<TESObjectREFR *, BGSBodyPart const *>> const &);
template bool IsInArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator, BSTTuple<TESObjectREFR *, BGSBodyPart const *>>(BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator> const &, BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &);
template bool IsInArray<NiPointer<TESObjectREFR>, ArrayEqualFunctor<NiPointer<TESObjectREFR>, NiPointer<TESObjectREFR>>, BSTArrayHeapAllocator, NiPointer<TESObjectREFR>>(BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const &, NiPointer<TESObjectREFR> const &, ArrayEqualFunctor<NiPointer<TESObjectREFR>, NiPointer<TESObjectREFR>> const &);
template bool IsInArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator, NiPointer<TESObjectREFR>>(BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const &, NiPointer<TESObjectREFR> const &);
template void BSTGlobalEvent::Notify<ShowingVATSCritAnim>(ShowingVATSCritAnim const &);
template void BSTGlobalEvent::Notify<VATSCommandTargetEvent>(VATSCommandTargetEvent const &);
template void BSTGlobalEvent::Notify<VATSForcedEnemyHealthPercentEvent>(VATSForcedEnemyHealthPercentEvent const &);
template BGSMaterialType * BGSDefaultObject::QFormT<BGSMaterialType>() const;
template BGSPerk * BGSDefaultObject::QFormT<BGSPerk>() const;
template void QuickSort<VATSMenuPrivate::TargetHeading, int (VATSMenuPrivate::TargetHeading const &, VATSMenuPrivate::TargetHeading const &), BSTArrayHeapAllocator>(BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator> &, int (&)(VATSMenuPrivate::TargetHeading const &, VATSMenuPrivate::TargetHeading const &));
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingVATSCritAnim>>(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingVATSCritAnim>>(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template HUDActionPointData * std::addressof<HUDActionPointData>(HUDActionPointData &);
template VATSMenuPrivate::VatsMenuObj * std::addressof<VATSMenuPrivate::VatsMenuObj>(VATSMenuPrivate::VatsMenuObj &);
template std::default_delete<HUDActionPointData> && std::forward<std::default_delete<HUDActionPointData>>(std::default_delete<HUDActionPointData> &);
template std::default_delete<VATSMenuPrivate::VatsMenuObj> && std::forward<std::default_delete<VATSMenuPrivate::VatsMenuObj>>(std::default_delete<VATSMenuPrivate::VatsMenuObj> &);
template void BSGFxObject::make_unique_ptr<VATSMenuPrivate::VatsMenuObj, Scaleform::GFx::Movie>(std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>> &, Scaleform::GFx::Movie &);
template VATSMenuPrivate::ActionInfo && std::move<VATSMenuPrivate::ActionInfo &>(VATSMenuPrivate::ActionInfo &);
template std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> && std::move<std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> &>(std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> &);
template BSScrapArray<BSTTuple<float, bool>>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>>::BSScrapArray(unsigned int);
template BSTArray<float, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::BSTArray(BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>> const &);
template BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::BSTArray();
template BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::BSTArray(unsigned int);
template BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::BSTArray(unsigned int);
template BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::BSTArray(unsigned int);
template BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<26> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<896> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<168> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<2944> *);
template BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *>::BSTArrayConstIterator(BSTEventSink<ShowingVATSCritAnim> *const *);
template BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *>::BSTArrayConstIterator(BSTEventSink<VATSCommandTargetEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::BSTArrayConstIterator(BSTEventSink<VATSForcedEnemyHealthPercentEvent> *const *);
template BSTArrayConstIterator<BSTTuple<float, bool>>::BSTArrayConstIterator(BSTTuple<float, bool> const *);
template BSTArrayConstIterator<VATSMenuPrivate::ActionInfo>::BSTArrayConstIterator(VATSMenuPrivate::ActionInfo const *);
template BSTArrayConstIterator<VATSMenuPrivate::PotentialVATSTarget>::BSTArrayConstIterator(VATSMenuPrivate::PotentialVATSTarget const *);
template BSTArrayConstIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::BSTArrayConstIterator(BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> const *);
template BSTArrayConstIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> const &);
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::BSTArrayConstIterator(std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>> const *);
template BSTArrayConstIterator<VATSMenuPrivate::PartInfo>::BSTArrayConstIterator(VATSMenuPrivate::PartInfo const *);
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::BSTArrayIterator(BSTEventSink<ShowingVATSCritAnim> **);
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::BSTArrayIterator(BSTEventSink<VATSCommandTargetEvent> **);
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::BSTArrayIterator(BSTEventSink<VATSForcedEnemyHealthPercentEvent> **);
template BSTArrayIterator<BSTTuple<float, bool>>::BSTArrayIterator(BSTTuple<float, bool> *);
template BSTArrayIterator<VATSMenuPrivate::ActionInfo>::BSTArrayIterator(VATSMenuPrivate::ActionInfo *);
template BSTArrayIterator<VATSMenuPrivate::PotentialVATSTarget>::BSTArrayIterator(VATSMenuPrivate::PotentialVATSTarget *);
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::BSTArrayIterator(BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> *);
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::BSTArrayIterator(BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> const &);
template BSTArrayIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::BSTArrayIterator(std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>> *);
template BSTArrayIterator<VATSMenuPrivate::PartInfo>::BSTArrayIterator(VATSMenuPrivate::PartInfo *);
template BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>::BSTEventSink();
template BSTFunction<VATSMenuPrivate::VatsMenuObj>::BSTFunction(VATSMenuPrivate::VatsMenuObj &, void (VATSMenuPrivate::VatsMenuObj::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template BSTSmallArray<float, 16>::BSTSmallArray();
template BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>::BSTSmallArray(BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> const &);
template BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>::BSTSmallArray();
template BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, 16>::BSTSmallArray(unsigned int);
template BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, 16>::BSTSmallArray(unsigned int);
template BSTSmallArray<VATSMenuPrivate::PartInfo, 16>::BSTSmallArray(unsigned int);
template BSTSmallArray<bool, 26>::BSTSmallArray(unsigned int);
template BSTSmallArrayHeapAllocator<26>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<896>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<168>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<2944>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(VATSCommand *);
template BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<float, bool>::BSTTuple();
template BSTTuple<TESObjectREFR *, BGSBodyPart const *>::BSTTuple(TESObjectREFR *const &, BGSBodyPart const *const &);
template BSTTuple<TESObjectREFR *, BGSBodyPart const *>::BSTTuple(BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &);
template BSTValueEventSource<ShowingVATSCritAnim>::BSTValueEventSource(bool const &);
template BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>::BSWeightedRandom();
template Scaleform::RefCountBase<Scaleform::GFx::FunctionHandler, 2>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::RefCountBaseStatImpl();
template TMenuFactory<VATSMenu, VATSMenuPrivate::VATSMenuName>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, 1>::_Unique_ptr_base(VATSMenuPrivate::VatsMenuObj::FXPartInfo *);
template std::_Unique_ptr_base<HUDActionPointData, std::default_delete<HUDActionPointData>, 1>::_Unique_ptr_base(HUDActionPointData *);
template std::_Unique_ptr_base<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>, 1>::_Unique_ptr_base(VATSMenuPrivate::VatsMenuObj *);
template std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>::default_delete();
template std::default_delete<HUDActionPointData>::default_delete();
template std::default_delete<VATSMenuPrivate::VatsMenuObj>::default_delete();
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>::unique_ptr(VATSMenuPrivate::VatsMenuObj::FXPartInfo *);
template std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::unique_ptr(HUDActionPointData *);
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::unique_ptr(VATSMenuPrivate::VatsMenuObj *);
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::unique_ptr();
template BSTArray<float, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::~BSTArray();
template BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::~BSTArray();
template BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::~BSTArray();
template BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<float, bool>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<VATSMenuPrivate::ActionInfo>::~BSTArrayConstIterator();
template BSTArrayConstIterator<VATSMenuPrivate::PotentialVATSTarget>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<VATSMenuPrivate::PartInfo>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<float, bool>>::~BSTArrayIterator();
template BSTArrayIterator<VATSMenuPrivate::ActionInfo>::~BSTArrayIterator();
template BSTArrayIterator<VATSMenuPrivate::PotentialVATSTarget>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::~BSTArrayIterator();
template BSTArrayIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::~BSTArrayIterator();
template BSTArrayIterator<VATSMenuPrivate::PartInfo>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>::~BSTEventSink();
template BSTFunction<VATSMenuPrivate::VatsMenuObj>::~BSTFunction();
template BSTSmallArray<float, 16>::~BSTSmallArray();
template BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>::~BSTSmallArray();
template BSTValueEventSource<ShowingVATSCritAnim>::~BSTValueEventSource();
template BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>::~BSWeightedRandom();
template Scaleform::RefCountBase<Scaleform::GFx::FunctionHandler, 2>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::~RefCountBaseStatImpl();
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>::~unique_ptr();
template std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::~unique_ptr();
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::~unique_ptr();
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> const & BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::operator=(BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> const &);
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator=(VATSCommand *);
template BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount> const &);
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>> & std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::operator=(std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>> &&);
template bool BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>::operator==(VatsEffectTarget const *) const;
template bool BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowingVATSCritAnim> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<VATSCommandTargetEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<float, bool>>::operator!=(BSTArrayConstIterator<BSTTuple<float, bool>> const &) const;
template bool BSTArrayConstIterator<VATSMenuPrivate::ActionInfo>::operator!=(BSTArrayConstIterator<VATSMenuPrivate::ActionInfo> const &) const;
template bool BSTArrayConstIterator<VATSMenuPrivate::PotentialVATSTarget>::operator!=(BSTArrayConstIterator<VATSMenuPrivate::PotentialVATSTarget> const &) const;
template bool BSTArrayConstIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::operator!=(BSTArrayConstIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::operator!=(BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>> const &) const;
template bool BSTArrayConstIterator<VATSMenuPrivate::PartInfo>::operator!=(BSTArrayConstIterator<VATSMenuPrivate::PartInfo> const &) const;
template bool BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>::operator!=(VatsEffectTarget const *) const;
template unsigned int & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template BSTTuple<float, bool> & BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<TESObjectREFR *, BGSBodyPart const *> const & BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template VATSMenuPrivate::ActionInfo & BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::operator[](unsigned int);
template VATSMenuPrivate::ActionInfo const & BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::operator[](unsigned int) const;
template VATSMenuPrivate::PotentialVATSTarget & BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::operator[](unsigned int);
template VATSMenuPrivate::TargetHeading & BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>::operator[](unsigned int);
template VATSMenuPrivate::TargetHeading const & BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> & BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::operator[](unsigned int);
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>> & BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::operator[](unsigned int);
template VATSMenuPrivate::PartInfo & BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::operator[](unsigned int);
template VATSMenuPrivate::PartInfo const & BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::operator[](unsigned int) const;
template bool & BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::operator[](unsigned int);
template HUDActionPointData * std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::operator->() const;
template VATSMenuPrivate::VatsMenuObj * std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::operator->() const;
template VATSMenuPrivate::ActionInfo const & BSTArrayConstIterator<VATSMenuPrivate::ActionInfo>::operator*() const;
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>> const & BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::operator*() const;
template BSTEventSink<ShowingVATSCritAnim> *& BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::operator*() const;
template BSTEventSink<VATSCommandTargetEvent> *& BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::operator*() const;
template BSTEventSink<VATSForcedEnemyHealthPercentEvent> *& BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::operator*() const;
template BSTTuple<float, bool> & BSTArrayIterator<BSTTuple<float, bool>>::operator*() const;
template VATSMenuPrivate::ActionInfo & BSTArrayIterator<VATSMenuPrivate::ActionInfo>::operator*() const;
template VATSMenuPrivate::PotentialVATSTarget & BSTArrayIterator<VATSMenuPrivate::PotentialVATSTarget>::operator*() const;
template BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> & BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::operator*() const;
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>> & BSTArrayIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::operator*() const;
template VATSMenuPrivate::PartInfo & BSTArrayIterator<VATSMenuPrivate::PartInfo>::operator*() const;
template VATSCommand & BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template Projectile & NiPointer<Projectile>::operator*() const;
template VATSMenuPrivate::VatsMenuObj::FXPartInfo & std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>::operator*() const;
template HUDActionPointData & std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::operator*() const;
template VATSMenuPrivate::VatsMenuObj & std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::operator*() const;
template BSTArrayConstIterator<VATSMenuPrivate::ActionInfo> & BSTArrayConstIterator<VATSMenuPrivate::ActionInfo>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>> & BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::operator++();
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *> & BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *>::operator++();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *> & BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> & BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *>::operator++();
template BSTArrayIterator<BSTTuple<float, bool>> & BSTArrayIterator<BSTTuple<float, bool>>::operator++();
template BSTArrayIterator<VATSMenuPrivate::ActionInfo> & BSTArrayIterator<VATSMenuPrivate::ActionInfo>::operator++();
template BSTArrayIterator<VATSMenuPrivate::PotentialVATSTarget> & BSTArrayIterator<VATSMenuPrivate::PotentialVATSTarget>::operator++();
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> & BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>::operator++();
template BSTArrayIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>> & BSTArrayIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>::operator++();
template BSTArrayIterator<VATSMenuPrivate::PartInfo> & BSTArrayIterator<VATSMenuPrivate::PartInfo>::operator++();
template bool ArrayEqualFunctor<TESObjectREFR *, NiPointer<TESObjectREFR>>::operator()(TESObjectREFR *const &, NiPointer<TESObjectREFR> const &) const;
template bool ArrayEqualFunctor<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSTTuple<TESObjectREFR *, BGSBodyPart const *>>::operator()(BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &, BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &) const;
template bool ArrayEqualFunctor<NiPointer<TESObjectREFR>, NiPointer<TESObjectREFR>>::operator()(NiPointer<TESObjectREFR> const &, NiPointer<TESObjectREFR> const &) const;
template void std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>::operator()(VATSMenuPrivate::VatsMenuObj::FXPartInfo *) const;
template void std::default_delete<HUDActionPointData>::operator()(HUDActionPointData *) const;
template void std::default_delete<VATSMenuPrivate::VatsMenuObj>::operator()(VATSMenuPrivate::VatsMenuObj *) const;
template VATSCommand * BSTSmartPointerIntrusiveRefCount<VATSCommand>::Acquire(VATSCommand *);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<64>>::Add(float const &);
template unsigned int BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::Add(BSTTuple<TESObjectREFR *, BGSBodyPart const *> const &);
template unsigned int BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::Add(VATSMenuPrivate::ActionInfo &&);
template unsigned int BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::Add(VATSMenuPrivate::ActionInfo const &);
template unsigned int BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::Add(BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> const &);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::AddUninitialized();
template unsigned int BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::AddUninitialized();
template unsigned int BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::AddUninitialized();
template bool BSWeightedRandom<BGSBodyPartDefs::LIMB_ENUM, 26>::AddWeightedResult(BGSBodyPartDefs::LIMB_ENUM, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<26>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<896>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<168>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<2944>::Allocate(unsigned int, unsigned int);
template struct Emit<void (*)(int &, int, int), &BSWrap>;
template void BSTValueEventSource<ShowingVATSCritAnim>::BroadcastEvent();
template void BSTFunction<VATSMenuPrivate::VatsMenuObj>::CallFlashFunction(Scaleform::GFx::FunctionHandler::Params const &);
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::Clear(bool);
template void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::Clear(bool);
template void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::Clear(bool);
template void BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::Clear(bool);
template void BSTValueEventSource<ShowingVATSCritAnim>::ClearValue();
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::ConstructDefaultItems(unsigned int, unsigned int);
template IMenu * TMenuFactory<VATSMenu, VATSMenuPrivate::VATSMenuName>::CreateMenu(UIMessage const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<26>::Deallocate();
template void BSTSmallArrayHeapAllocator<896>::Deallocate();
template void BSTSmallArrayHeapAllocator<168>::Deallocate();
template void BSTSmallArrayHeapAllocator<2944>::Deallocate();
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::GetIndex(BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>);
template BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> & BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::GetLast();
template std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>> & BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::GetLast();
template bool BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<TESObjectREFR *, BGSBodyPart const *>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::InitialReserve(unsigned int);
template bool BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::InitialReserve(unsigned int);
template bool BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::InitialReserve(unsigned int);
template bool BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ShowingVATSCritAnim>::Notify(ShowingVATSCritAnim const &);
template void BSTEventSource<VATSCommandTargetEvent>::Notify(VATSCommandTargetEvent const &);
template void BSTEventSource<VATSForcedEnemyHealthPercentEvent>::Notify(VATSForcedEnemyHealthPercentEvent const &);
template BSEventNotifyControl BSTValueEventSource<ShowingVATSCritAnim>::ProcessEvent(BSTValueRequestEvent<ShowingVATSCritAnim> const &, BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template unsigned int BSTSmallArrayHeapAllocator<26>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<896>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<168>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<2944>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<26>::QBuffer();
template void * BSTSmallArrayHeapAllocator<896>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<896>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<168>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<168>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<2944>::QBuffer();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<26>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<896>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<168>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<2944>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::RemoveAt(BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>);
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::RemoveFast(BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>>);
template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::RemoveLast();
template bool BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template bool BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::SetSize(unsigned int);
template void BSTValueEventSource<ShowingVATSCritAnim>::SetValue(bool const &);
template bool BSTValueEventSource<ShowingVATSCritAnim>::SetValueIfDifferent(bool const &);
template void BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<VATSMenuPrivate::TargetHeading, 8>::Swap(VATSMenuPrivate::TargetHeading *, VATSMenuPrivate::TargetHeading *);
template void BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> *);
template void std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>::_Delete();
template void std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::_Delete();
template void std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::_Delete();
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *> BSTArray<BSTEventSink<ShowingVATSCritAnim> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *> BSTArray<BSTEventSink<VATSCommandTargetEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<float, bool>> BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<VATSMenuPrivate::ActionInfo> BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::begin();
template BSTArrayConstIterator<VATSMenuPrivate::ActionInfo> BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::begin() const;
template BSTArrayIterator<VATSMenuPrivate::PotentialVATSTarget> BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::begin();
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>> BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::begin();
template BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>> BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::begin() const;
template BSTArrayIterator<VATSMenuPrivate::PartInfo> BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::begin();
template BSTArrayIterator<BSTEventSink<ShowingVATSCritAnim> *> BSTArray<BSTEventSink<ShowingVATSCritAnim> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<VATSCommandTargetEvent> *> BSTArray<BSTEventSink<VATSCommandTargetEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *> BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<float, bool>> BSTArray<BSTTuple<float, bool>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<VATSMenuPrivate::ActionInfo> BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::end();
template BSTArrayConstIterator<VATSMenuPrivate::ActionInfo> BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::end() const;
template BSTArrayIterator<VATSMenuPrivate::PotentialVATSTarget> BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>> BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944>>::end();
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>> BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::end();
template BSTArrayConstIterator<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>> BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>, BSTSmallArrayHeapAllocator<128>>::end() const;
template BSTArrayIterator<VATSMenuPrivate::PartInfo> BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::end();
template VATSMenuPrivate::VatsMenuObj * std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::get() const;
template std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> & std::_Unique_ptr_base<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, 1>::get_deleter();
template std::default_delete<HUDActionPointData> & std::_Unique_ptr_base<HUDActionPointData, std::default_delete<HUDActionPointData>, 1>::get_deleter();
template std::default_delete<VATSMenuPrivate::VatsMenuObj> & std::_Unique_ptr_base<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>, 1>::get_deleter();
template HUDActionPointData * std::pointer_traits<HUDActionPointData *>::pointer_to(HUDActionPointData &);
template VATSMenuPrivate::VatsMenuObj * std::pointer_traits<VATSMenuPrivate::VatsMenuObj *>::pointer_to(VATSMenuPrivate::VatsMenuObj &);
template HUDActionPointData * std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::release();
template VATSMenuPrivate::VatsMenuObj * std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::release();
template void std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>::reset(VATSMenuPrivate::VatsMenuObj *);

#ifdef BETAVERSION
template unsigned int BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::Add<ActionPoints::Action, float, NiPointer<TESObjectREFR>>(ActionPoints::Action, float, NiPointer<TESObjectREFR>);
template VATSMenuPrivate::VatsMenuObj::FXPartInfo & mustDerefHelper::mustDerefT<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>>(std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>> const &, char const *);
template HUDActionPointData & mustDerefHelper::mustDerefT<std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>>(std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>> const &, char const *);
template VATSMenuPrivate::VatsMenuObj & mustDerefHelper::mustDerefT<std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>>>(std::unique_ptr<VATSMenuPrivate::VatsMenuObj, std::default_delete<VATSMenuPrivate::VatsMenuObj>> const &, char const *);
template VATSMenuPrivate::VatsMenuObj::FXPartInfo & mustDerefHelper::mustDerefT<VATSMenuPrivate::VatsMenuObj::FXPartInfo>(VATSMenuPrivate::VatsMenuObj::FXPartInfo *, char const *);
template HUDActionPointData & mustDerefHelper::mustDerefT<HUDActionPointData>(HUDActionPointData *, char const *);
template VATSMenuPrivate::VatsMenuObj & mustDerefHelper::mustDerefT<VATSMenuPrivate::VatsMenuObj>(VATSMenuPrivate::VatsMenuObj *, char const *);
template BSTArray<int, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::BSTArray();
template BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>>::BSTArrayConstIterator(BSTSmallArray<unsigned int, 2> const *);
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::BSTArrayIterator(BSTSmallArray<unsigned int, 2> *);
template BSTSmallArray<int, 16>::BSTSmallArray();
template BSTSmallArray<BSTSmallArray<unsigned int, 2>, 16>::BSTSmallArray();
template BSTArray<int, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::~BSTArray();
template BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>>::operator!=(BSTArrayConstIterator<BSTSmallArray<unsigned int, 2>> const &) const;
template int & BSTArray<int, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int);
template BSTSmallArray<unsigned int, 2> & BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::operator[](unsigned int);
template BSTSmallArray<unsigned int, 2> & BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::operator*() const;
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>> & BSTArrayIterator<BSTSmallArray<unsigned int, 2>>::operator++();
template unsigned int BSTArray<int, BSTSmallArrayHeapAllocator<64>>::Add(int &&);
template unsigned int BSTArray<int, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template void BSTArray<int, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::Clear(bool);
template void BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<int, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::DestructItems(unsigned int, unsigned int);
template bool const & BSTValueEventSource<ShowingVATSCritAnim>::QValue() const;
template bool BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::SetSize(unsigned int);
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>> BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::begin();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2>> BSTArray<BSTSmallArray<unsigned int, 2>, BSTSmallArrayHeapAllocator<384>>::end();
template VATSMenuPrivate::VatsMenuObj::FXPartInfo * std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo>>::get() const;
template HUDActionPointData * std::unique_ptr<HUDActionPointData, std::default_delete<HUDActionPointData>>::get() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const NiPointer<Actor> & a0, const VATSCamera::StateOutput & a1) { ::new (p) VATSCamera::ActorLookCameraState::Data(a0, a1); }
#pragma inline_depth()
