// The inline functions and templates of headers that the original's compiler wrote out for HUDMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace ExitPowerArmor { struct __declspec(dllexport) Event; }
namespace PreloadPowerArmor { struct __declspec(dllexport) Event; }
struct __declspec(dllexport) HUDModeEvent;
struct __declspec(dllexport) HUDReinitializedEvent;
struct __declspec(dllexport) PowerArmorLightData;
struct __declspec(dllexport) RequestHUDModesEvent;
class __declspec(dllexport) NiColor;
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) TESWeather;

#include <memory>
#include <xmemory0>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudactionpointmeter.h"
#include "game/interface/hud/hudactiveeffectsdisplay.h"
#include "game/interface/hud/hudammocounter.h"
#include "game/interface/hud/hudcompass.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudcriticalmeter.h"
#include "game/interface/hud/hudcrosshair.h"
#include "game/interface/hud/hudenemyhealthmeter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudexperiencemeter.h"
#include "game/interface/hud/hudfatiguewarning.h"
#include "game/interface/hud/hudfloatingquestmarkers.h"
#include "game/interface/hud/hudmessages.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudperkvaultboy.h"
#include "game/interface/hud/hudplayerhealthmeter.h"
#include "game/interface/hud/hudquestnotifications.h"
#include "game/interface/hud/hudquickcontainer.h"
#include "game/interface/hud/hudradiationmeter.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/interface/hud/hudrollover.h"
#include "game/interface/hud/hudsubtitletext.h"
#include "game/interface/hud/hudtutorialtext.h"
#include "game/interface/hudscreenmodel.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/hudflashobjects.h"
#include "game/interface/menus/hudmenu.h"
#include "game/interface/menus/hudmenu.local.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesweather.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "game/interface/uimessagedata.h"
#endif

template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<HUDComponentBase *>(HUDComponentBase *);
template void HUDMenu::AddHUDObject<DirectionalHitIndicators>(char const *);
template void HUDMenu::AddHUDObject<ExplosiveIndicators>(char const *);
template void HUDMenu::AddHUDObject<FlashHitIndicator>(char const *);
template void HUDMenu::AddHUDObject<FlashVaultBoyCondition>(char const *);
template void HUDMenu::AddHUDObject<HUDActionPointMeter>(char const *);
template void HUDMenu::AddHUDObject<HUDActiveEffectsDisplay>(char const *);
template void HUDMenu::AddHUDObject<HUDAmmoCounter>(char const *);
template void HUDMenu::AddHUDObject<HUDCompass>(char const *);
template void HUDMenu::AddHUDObject<HUDCriticalMeter>(char const *);
template void HUDMenu::AddHUDObject<HUDCrosshair>(char const *);
template void HUDMenu::AddHUDObject<HUDEnemyHealthMeter>(char const *);
template void HUDMenu::AddHUDObject<HUDExperienceMeter>(char const *);
template void HUDMenu::AddHUDObject<HUDExplosiveAmmoCounter>(char const *);
template void HUDMenu::AddHUDObject<HUDFatigueWarning>(char const *);
template void HUDMenu::AddHUDObject<HUDFlashLightWidget>(char const *);
template void HUDMenu::AddHUDObject<HUDFloatingQuestMarkers>(char const *);
template void HUDMenu::AddHUDObject<HUDLocationText>(char const *);
template void HUDMenu::AddHUDObject<HUDMessages>(char const *);
template void HUDMenu::AddHUDObject<HUDObjectiveUpdates>(char const *);
template void HUDMenu::AddHUDObject<HUDPerkVaultBoy>(char const *);
template void HUDMenu::AddHUDObject<HUDPlayerHealthMeter>(char const *);
template void HUDMenu::AddHUDObject<HUDPowerArmorLowBatterWarningText>(char const *);
template void HUDMenu::AddHUDObject<HUDQuestUpdates>(char const *);
template void HUDMenu::AddHUDObject<HUDQuestVaultBoy>(char const *);
template void HUDMenu::AddHUDObject<HUDQuickContainer>(char const *);
template void HUDMenu::AddHUDObject<HUDRadiationMeter>(char const *);
template void HUDMenu::AddHUDObject<HUDRollover>(char const *);
template void HUDMenu::AddHUDObject<HUDStealthMeter>(char const *);
template void HUDMenu::AddHUDObject<HUDSubtitleText>(char const *);
template void HUDMenu::AddHUDObject<HUDTutorialText>(char const *);
template void BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ExitPowerArmor::Event> *const &>(unsigned int, unsigned int, BSTEventSink<ExitPowerArmor::Event> *const &);
template void BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PreloadPowerArmor::Event> *const &>(unsigned int, unsigned int, BSTEventSink<PreloadPowerArmor::Event> *const &);
template void BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PowerArmorLightData> *const &>(unsigned int, unsigned int, BSTEventSink<PowerArmorLightData> *const &);
template void BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<RequestHUDModesEvent> *const &>(unsigned int, unsigned int, BSTEventSink<RequestHUDModesEvent> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &);
template void BSTArray<HUDModeType, BSTArrayHeapAllocator>::ConstructItems<HUDModeType const &>(unsigned int, unsigned int, HUDModeType const &);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<HUDComponentBase *>(unsigned int, unsigned int, HUDComponentBase *);
template BSTGlobalEvent::EventSource<PowerArmorLightData> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<RequestHUDModesEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<ExitPowerArmor::Event> *, ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event> *, BSTEventSink<ExitPowerArmor::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ExitPowerArmor::Event> *>(BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExitPowerArmor::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event> *, BSTEventSink<ExitPowerArmor::Event> *> const &);
template unsigned int Find<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator, BSTEventSink<ExitPowerArmor::Event> *>(BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExitPowerArmor::Event> *const &);
template unsigned int Find<BSTEventSink<PreloadPowerArmor::Event> *, ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event> *, BSTEventSink<PreloadPowerArmor::Event> *>, BSTArrayHeapAllocator, BSTEventSink<PreloadPowerArmor::Event> *>(BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PreloadPowerArmor::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event> *, BSTEventSink<PreloadPowerArmor::Event> *> const &);
template unsigned int Find<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator, BSTEventSink<PreloadPowerArmor::Event> *>(BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PreloadPowerArmor::Event> *const &);
template unsigned int Find<BSTEventSink<PowerArmorLightData> *, ArrayEqualFunctor<BSTEventSink<PowerArmorLightData> *, BSTEventSink<PowerArmorLightData> *>, BSTArrayHeapAllocator, BSTEventSink<PowerArmorLightData> *>(BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator> const &, BSTEventSink<PowerArmorLightData> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PowerArmorLightData> *, BSTEventSink<PowerArmorLightData> *> const &);
template unsigned int Find<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator, BSTEventSink<PowerArmorLightData> *>(BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator> const &, BSTEventSink<PowerArmorLightData> *const &);
template unsigned int Find<BSTEventSink<RequestHUDModesEvent> *, ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent> *, BSTEventSink<RequestHUDModesEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RequestHUDModesEvent> *>(BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RequestHUDModesEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent> *, BSTEventSink<RequestHUDModesEvent> *> const &);
template unsigned int Find<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator, BSTEventSink<RequestHUDModesEvent> *>(BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RequestHUDModesEvent> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<ExitPowerArmor::Event> *, ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event> *, BSTEventSink<ExitPowerArmor::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ExitPowerArmor::Event> *>(BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExitPowerArmor::Event> *const &, ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event> *, BSTEventSink<ExitPowerArmor::Event> *> const &);
template bool IsInArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator, BSTEventSink<ExitPowerArmor::Event> *>(BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExitPowerArmor::Event> *const &);
template bool IsInArray<BSTEventSink<PreloadPowerArmor::Event> *, ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event> *, BSTEventSink<PreloadPowerArmor::Event> *>, BSTArrayHeapAllocator, BSTEventSink<PreloadPowerArmor::Event> *>(BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PreloadPowerArmor::Event> *const &, ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event> *, BSTEventSink<PreloadPowerArmor::Event> *> const &);
template bool IsInArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator, BSTEventSink<PreloadPowerArmor::Event> *>(BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<PreloadPowerArmor::Event> *const &);
template bool IsInArray<BSTEventSink<PowerArmorLightData> *, ArrayEqualFunctor<BSTEventSink<PowerArmorLightData> *, BSTEventSink<PowerArmorLightData> *>, BSTArrayHeapAllocator, BSTEventSink<PowerArmorLightData> *>(BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator> const &, BSTEventSink<PowerArmorLightData> *const &, ArrayEqualFunctor<BSTEventSink<PowerArmorLightData> *, BSTEventSink<PowerArmorLightData> *> const &);
template bool IsInArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator, BSTEventSink<PowerArmorLightData> *>(BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator> const &, BSTEventSink<PowerArmorLightData> *const &);
template bool IsInArray<BSTEventSink<RequestHUDModesEvent> *, ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent> *, BSTEventSink<RequestHUDModesEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RequestHUDModesEvent> *>(BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RequestHUDModesEvent> *const &, ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent> *, BSTEventSink<RequestHUDModesEvent> *> const &);
template bool IsInArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator, BSTEventSink<RequestHUDModesEvent> *>(BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RequestHUDModesEvent> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &);
template void BSTGlobalEvent::Notify<HUDModeEvent>(HUDModeEvent const &);
template void BSTGlobalEvent::Notify<HUDReinitializedEvent>(HUDReinitializedEvent const &);
template void BSTGlobalEvent::Notify<PowerArmorLightData>(PowerArmorLightData const &);
template void BSTGlobalEvent::Notify<RequestHUDModesEvent>(RequestHUDModesEvent const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<CurrentRadiationSourceCount>>(BSTValueRequestEvent<CurrentRadiationSourceCount> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>(BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>(BSTValueRequestEvent<ExplosiveIndicatorResultEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<PipboyLightEvent>>(BSTValueRequestEvent<PipboyLightEvent> const &);
template void BSTGlobalEvent::RegisterSink<CurrentRadiationSourceCount>(BSTEventSink<CurrentRadiationSourceCount> *);
template void BSTGlobalEvent::RegisterSink<PowerArmorLightData>(BSTEventSink<PowerArmorLightData> *);
template void BSTGlobalEvent::RegisterSink<RequestHUDModesEvent>(BSTEventSink<RequestHUDModesEvent> *);
template void BSTGlobalEvent::RegisterSink<DirectionalHitIndicatorResultEvent>(BSTEventSink<DirectionalHitIndicatorResultEvent> *);
template void BSTGlobalEvent::RegisterSink<ExplosiveIndicatorResultEvent>(BSTEventSink<ExplosiveIndicatorResultEvent> *);
template void BSTGlobalEvent::RegisterSink<PipboyLightEvent>(BSTEventSink<PipboyLightEvent> *);
template unsigned int RemoveAllEqual<HUDModeType, ArrayEqualFunctor<HUDModeType, HUDModeType>, BSTArrayHeapAllocator, HUDModeType>(BSTArray<HUDModeType, BSTArrayHeapAllocator> &, HUDModeType const &, ArrayEqualFunctor<HUDModeType, HUDModeType> const &);
template unsigned int RemoveAllEqual<HUDModeType, BSTArrayHeapAllocator, HUDModeType>(BSTArray<HUDModeType, BSTArrayHeapAllocator> &, HUDModeType const &);
template void BSTGlobalEvent::UnregisterSink<CurrentRadiationSourceCount>(BSTEventSink<CurrentRadiationSourceCount> *);
template void BSTGlobalEvent::UnregisterSink<PowerArmorLightData>(BSTEventSink<PowerArmorLightData> *);
template void BSTGlobalEvent::UnregisterSink<RequestHUDModesEvent>(BSTEventSink<RequestHUDModesEvent> *);
template void BSTGlobalEvent::UnregisterSink<DirectionalHitIndicatorResultEvent>(BSTEventSink<DirectionalHitIndicatorResultEvent> *);
template void BSTGlobalEvent::UnregisterSink<ExplosiveIndicatorResultEvent>(BSTEventSink<ExplosiveIndicatorResultEvent> *);
template void BSTGlobalEvent::UnregisterSink<PipboyLightEvent>(BSTEventSink<PipboyLightEvent> *);
template HUDComponentBase * std::addressof<HUDComponentBase>(HUDComponentBase &);
template std::default_delete<HUDComponentBase> && std::forward<std::default_delete<HUDComponentBase>>(std::default_delete<HUDComponentBase> &);
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> && std::move<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> &>(std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> &);
template BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<ExitPowerArmor::Event> *>::BSTArrayConstIterator(BSTEventSink<ExitPowerArmor::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<PreloadPowerArmor::Event> *>::BSTArrayConstIterator(BSTEventSink<PreloadPowerArmor::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDModeEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDModeEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDReinitializedEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDReinitializedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<PowerArmorLightData> *>::BSTArrayConstIterator(BSTEventSink<PowerArmorLightData> *const *);
template BSTArrayConstIterator<BSTEventSink<RequestHUDModesEvent> *>::BSTArrayConstIterator(BSTEventSink<RequestHUDModesEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const *);
template BSTArrayConstIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>>::BSTArrayConstIterator(std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> const *);
template BSTArrayConstIterator<HUDModeType>::BSTArrayConstIterator(HUDModeType const *);
template BSTArrayConstIterator<HUDModeType>::BSTArrayConstIterator(BSTArrayConstIterator<HUDModeType> const &);
template BSTArrayIterator<BSTEventSink<ExitPowerArmor::Event> *>::BSTArrayIterator(BSTEventSink<ExitPowerArmor::Event> **);
template BSTArrayIterator<BSTEventSink<PreloadPowerArmor::Event> *>::BSTArrayIterator(BSTEventSink<PreloadPowerArmor::Event> **);
template BSTArrayIterator<BSTEventSink<HUDModeEvent> *>::BSTArrayIterator(BSTEventSink<HUDModeEvent> **);
template BSTArrayIterator<BSTEventSink<HUDReinitializedEvent> *>::BSTArrayIterator(BSTEventSink<HUDReinitializedEvent> **);
template BSTArrayIterator<BSTEventSink<PowerArmorLightData> *>::BSTArrayIterator(BSTEventSink<PowerArmorLightData> **);
template BSTArrayIterator<BSTEventSink<RequestHUDModesEvent> *>::BSTArrayIterator(BSTEventSink<RequestHUDModesEvent> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> **);
template BSTArrayIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>>::BSTArrayIterator(std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> *);
template BSTArrayIterator<HUDModeType>::BSTArrayIterator(HUDModeType *);
template BSTArrayIterator<HUDModeType>::BSTArrayIterator(BSTArrayIterator<HUDModeType> const &);
template BSTEventSink<CurrentRadiationSourceCount>::BSTEventSink();
template BSTEventSink<DirectionalHitIndicatorResultEvent>::BSTEventSink();
template BSTEventSink<ExplosiveIndicatorResultEvent>::BSTEventSink();
template BSTEventSink<PipboyLightEvent>::BSTEventSink();
template BSTEventSource<ExitPowerArmor::Event>::BSTEventSource();
template BSTEventSource<PreloadPowerArmor::Event>::BSTEventSource();
template BSTEventSource<PowerArmorLightData>::BSTEventSource();
template BSTEventSource<RequestHUDModesEvent>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PipboyLightEvent>>::BSTEventSource();
template BSTOptional<unsigned int>::BSTOptional(BSTOptional<unsigned int> const &);
template BSTOptional<HUDDirectionalHitIndicatorDataArray>::BSTOptional(BSTOptional<HUDDirectionalHitIndicatorDataArray> const &);
template BSTOptional<HUDExplosiveIndicatorDataArray>::BSTOptional(BSTOptional<HUDExplosiveIndicatorDataArray> const &);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<PowerArmorGeometry, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, 32>::BSTSmallArray();
template BSTValueEventSink<CurrentRadiationSourceCount>::BSTValueEventSink();
template BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTValueEventSink();
template BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTValueEventSink();
template BSTValueEventSink<PipboyLightEvent>::BSTValueEventSink();
template BSTValueRequestEvent<CurrentRadiationSourceCount>::BSTValueRequestEvent(BSTValueEventSink<CurrentRadiationSourceCount> &);
template BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>::BSTValueRequestEvent(BSTValueEventSink<DirectionalHitIndicatorResultEvent> &);
template BSTValueRequestEvent<ExplosiveIndicatorResultEvent>::BSTValueRequestEvent(BSTValueEventSink<ExplosiveIndicatorResultEvent> &);
template BSTValueRequestEvent<PipboyLightEvent>::BSTValueRequestEvent(BSTValueEventSink<PipboyLightEvent> &);
template BSTGlobalEvent::EventSource<PowerArmorLightData>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<RequestHUDModesEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template TMenuFactory<HUDMenu, g_pHUDMenuNameA>::TMenuFactory(void (*)());
template TMenuFactory<PowerArmorHUDMenu, g_pPowerArmorHUDMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<HUDComponentBase, std::default_delete<HUDComponentBase>, 1>::_Unique_ptr_base(HUDComponentBase *);
template std::_Unique_ptr_base<HUDComponentBase, std::default_delete<HUDComponentBase>, 1>::_Unique_ptr_base(HUDComponentBase *, std::default_delete<HUDComponentBase>);
template std::default_delete<HUDComponentBase>::default_delete();
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::unique_ptr(std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> &&);
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::unique_ptr(HUDComponentBase *);
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::unique_ptr();
template BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData const &);
template BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData const &);
template BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData const &);
template BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<PipboyLightEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PipboyLightEvent>::BSTEventValueData const &);
template BSTValueEventSink<PipboyLightEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<ExitPowerArmor::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PreloadPowerArmor::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<HUDModeEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<HUDReinitializedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PowerArmorLightData> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<RequestHUDModesEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<HUDModeType>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ExitPowerArmor::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PreloadPowerArmor::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<HUDModeEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<HUDReinitializedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PowerArmorLightData> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<RequestHUDModesEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>>::~BSTArrayIterator();
template BSTArrayIterator<HUDModeType>::~BSTArrayIterator();
template BSTEventSink<CurrentRadiationSourceCount>::~BSTEventSink();
template BSTEventSink<ExitPowerArmor::Event>::~BSTEventSink();
template BSTEventSink<PreloadPowerArmor::Event>::~BSTEventSink();
template BSTEventSink<PowerArmorLightData>::~BSTEventSink();
template BSTEventSink<RequestHUDModesEvent>::~BSTEventSink();
template BSTEventSink<DirectionalHitIndicatorResultEvent>::~BSTEventSink();
template BSTEventSink<ExplosiveIndicatorResultEvent>::~BSTEventSink();
template BSTEventSink<PipboyLightEvent>::~BSTEventSink();
template BSTEventSource<PowerArmorLightData>::~BSTEventSource();
template BSTEventSource<RequestHUDModesEvent>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PipboyLightEvent>>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<PowerArmorGeometry, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<CurrentRadiationSourceCount>::~BSTValueEventSink();
template BSTValueEventSink<DirectionalHitIndicatorResultEvent>::~BSTValueEventSink();
template BSTValueEventSink<ExplosiveIndicatorResultEvent>::~BSTValueEventSink();
template BSTValueEventSink<PipboyLightEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<PowerArmorLightData>::~EventSource();
template BSTGlobalEvent::EventSource<RequestHUDModesEvent>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>::~EventSource();
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::~unique_ptr();
template BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<PipboyLightEvent>::BSTEventValueData::~BSTEventValueData();
template BSTArrayIterator<HUDModeType> const & BSTArrayIterator<HUDModeType>::operator=(BSTArrayIterator<HUDModeType> const &);
template BSTOptional<unsigned int> & BSTOptional<unsigned int>::operator=(BSTOptional<unsigned int> const &);
template BSTOptional<HUDDirectionalHitIndicatorDataArray> & BSTOptional<HUDDirectionalHitIndicatorDataArray>::operator=(BSTOptional<HUDDirectionalHitIndicatorDataArray> const &);
template BSTOptional<HUDExplosiveIndicatorDataArray> & BSTOptional<HUDExplosiveIndicatorDataArray>::operator=(BSTOptional<HUDExplosiveIndicatorDataArray> const &);
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> & std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::operator=(std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> &&);
template bool BSTArrayConstIterator<BSTEventSink<ExitPowerArmor::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ExitPowerArmor::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PreloadPowerArmor::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PreloadPowerArmor::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDModeEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDModeEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDReinitializedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDReinitializedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PowerArmorLightData> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PowerArmorLightData> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<RequestHUDModesEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<RequestHUDModesEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *> const &) const;
template bool BSTArrayConstIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>>::operator!=(BSTArrayConstIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>> const &) const;
template bool BSTArrayConstIterator<HUDModeType>::operator!=(BSTArrayConstIterator<HUDModeType> const &) const;
template BSTEventSink<ExitPowerArmor::Event> *const & BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PreloadPowerArmor::Event> *const & BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PowerArmorLightData> *const & BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<RequestHUDModesEvent> *const & BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> & BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template HUDComponentBase * std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::operator->() const;
template BSTEventSink<ExitPowerArmor::Event> *& BSTArrayIterator<BSTEventSink<ExitPowerArmor::Event> *>::operator*() const;
template BSTEventSink<PreloadPowerArmor::Event> *& BSTArrayIterator<BSTEventSink<PreloadPowerArmor::Event> *>::operator*() const;
template BSTEventSink<HUDModeEvent> *& BSTArrayIterator<BSTEventSink<HUDModeEvent> *>::operator*() const;
template BSTEventSink<HUDReinitializedEvent> *& BSTArrayIterator<BSTEventSink<HUDReinitializedEvent> *>::operator*() const;
template BSTEventSink<PowerArmorLightData> *& BSTArrayIterator<BSTEventSink<PowerArmorLightData> *>::operator*() const;
template BSTEventSink<RequestHUDModesEvent> *& BSTArrayIterator<BSTEventSink<RequestHUDModesEvent> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::operator*() const;
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> & BSTArrayIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>>::operator*() const;
template HUDModeType & BSTArrayIterator<HUDModeType>::operator*() const;
template HUDComponentBase & std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::operator*() const;
template BSTArrayIterator<BSTEventSink<ExitPowerArmor::Event> *> & BSTArrayIterator<BSTEventSink<ExitPowerArmor::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<PreloadPowerArmor::Event> *> & BSTArrayIterator<BSTEventSink<PreloadPowerArmor::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDModeEvent> *> & BSTArrayIterator<BSTEventSink<HUDModeEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDReinitializedEvent> *> & BSTArrayIterator<BSTEventSink<HUDReinitializedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PowerArmorLightData> *> & BSTArrayIterator<BSTEventSink<PowerArmorLightData> *>::operator++();
template BSTArrayIterator<BSTEventSink<RequestHUDModesEvent> *> & BSTArrayIterator<BSTEventSink<RequestHUDModesEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::operator++();
template BSTArrayIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>> & BSTArrayIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>>::operator++();
template BSTArrayIterator<HUDModeType> & BSTArrayIterator<HUDModeType>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event> *, BSTEventSink<ExitPowerArmor::Event> *>::operator()(BSTEventSink<ExitPowerArmor::Event> *const &, BSTEventSink<ExitPowerArmor::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event> *, BSTEventSink<PreloadPowerArmor::Event> *>::operator()(BSTEventSink<PreloadPowerArmor::Event> *const &, BSTEventSink<PreloadPowerArmor::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PowerArmorLightData> *, BSTEventSink<PowerArmorLightData> *>::operator()(BSTEventSink<PowerArmorLightData> *const &, BSTEventSink<PowerArmorLightData> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent> *, BSTEventSink<RequestHUDModesEvent> *>::operator()(BSTEventSink<RequestHUDModesEvent> *const &, BSTEventSink<RequestHUDModesEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &) const;
template void std::default_delete<HUDComponentBase>::operator()(HUDComponentBase *) const;
template unsigned int BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ExitPowerArmor::Event> *const &);
template unsigned int BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PreloadPowerArmor::Event> *const &);
template unsigned int BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PowerArmorLightData> *const &);
template unsigned int BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<RequestHUDModesEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *const &);
template unsigned int BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::Add(std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> &&);
template unsigned int BSTArray<HUDModeType, BSTArrayHeapAllocator>::Add(HUDModeType const &);
template unsigned int BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();
template void BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData BSTValueEventSink<CurrentRadiationSourceCount>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData BSTValueEventSink<DirectionalHitIndicatorResultEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData BSTValueEventSink<ExplosiveIndicatorResultEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<PipboyLightEvent>::BSTEventValueData BSTValueEventSink<PipboyLightEvent>::CopyEventData(CopyEventDataAction);
template PowerArmorGeometry * BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>::Create();
template IMenu * TMenuFactory<HUDMenu, g_pHUDMenuNameA>::CreateMenu(UIMessage const &);
template IMenu * TMenuFactory<PowerArmorHUDMenu, g_pPowerArmorHUDMenuNameA>::CreateMenu(UIMessage const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>::Destroy(BSTGlobalEvent::EventSource<PowerArmorLightData> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>::Destroy(BSTGlobalEvent::EventSource<RequestHUDModesEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>::Destroy(PowerArmorGeometry *);
template void BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<HUDModeType, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<HUDModeType>);
template std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>> & BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::GetLast();
template void BSTSingletonSDM<PowerArmorGeometry, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>::InitSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PowerArmorGeometry, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>::KillSDM();
template void BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<HUDModeType, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ExitPowerArmor::Event>::Notify(ExitPowerArmor::Event const &);
template void BSTEventSource<PreloadPowerArmor::Event>::Notify(PreloadPowerArmor::Event const &);
template void BSTEventSource<HUDModeEvent>::Notify(HUDModeEvent const &);
template void BSTEventSource<HUDReinitializedEvent>::Notify(HUDReinitializedEvent const &);
template void BSTEventSource<PowerArmorLightData>::Notify(PowerArmorLightData const &);
template void BSTEventSource<RequestHUDModesEvent>::Notify(RequestHUDModesEvent const &);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>::Notify(BSTValueRequestEvent<CurrentRadiationSourceCount> const &);
template void BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::Notify(BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::Notify(BSTValueRequestEvent<ExplosiveIndicatorResultEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<PipboyLightEvent>>::Notify(BSTValueRequestEvent<PipboyLightEvent> const &);
template void BSTValueEventSink<CurrentRadiationSourceCount>::OnEventReceived(BSTOptional<unsigned int> const &);
template void BSTValueEventSink<DirectionalHitIndicatorResultEvent>::OnEventReceived(BSTOptional<HUDDirectionalHitIndicatorDataArray> const &);
template void BSTValueEventSink<ExplosiveIndicatorResultEvent>::OnEventReceived(BSTOptional<HUDExplosiveIndicatorDataArray> const &);
template void BSTValueEventSink<PipboyLightEvent>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<CurrentRadiationSourceCount>::ProcessEvent(CurrentRadiationSourceCount const &, BSTEventSource<CurrentRadiationSourceCount> *);
template BSEventNotifyControl BSTValueEventSink<DirectionalHitIndicatorResultEvent>::ProcessEvent(DirectionalHitIndicatorResultEvent const &, BSTEventSource<DirectionalHitIndicatorResultEvent> *);
template BSEventNotifyControl BSTValueEventSink<ExplosiveIndicatorResultEvent>::ProcessEvent(ExplosiveIndicatorResultEvent const &, BSTEventSource<ExplosiveIndicatorResultEvent> *);
template BSEventNotifyControl BSTValueEventSink<PipboyLightEvent>::ProcessEvent(PipboyLightEvent const &, BSTEventSource<PipboyLightEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<PowerArmorLightData>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<RequestHUDModesEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>::QBuffer();
template bool BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<PipboyLightEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<unsigned int> const & BSTValueEvent<unsigned int>::QEventValue() const;
template BSTOptional<HUDDirectionalHitIndicatorDataArray> const & BSTValueEvent<HUDDirectionalHitIndicatorDataArray>::QEventValue() const;
template BSTOptional<HUDExplosiveIndicatorDataArray> const & BSTValueEvent<HUDExplosiveIndicatorDataArray>::QEventValue() const;
template bool BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<PipboyLightEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>::QInitialized();
template BSTGlobalEvent::EventSource<PowerArmorLightData> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<RequestHUDModesEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template HUDScreenModel & BSTSingletonSDM<HUDScreenModel, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PowerArmorLightData> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>::QInstance();
template BSTGlobalEvent::EventSource<RequestHUDModesEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>::QInstance();
template HUDScreenModel & BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::QInstance();
template BSTGlobalEvent::EventSource<PowerArmorLightData> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<RequestHUDModesEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>::QInstancePtr();
template unsigned int const & BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData::QValue() const;
template HUDDirectionalHitIndicatorDataArray const & BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::QValue() const;
template HUDExplosiveIndicatorDataArray const & BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::QValue() const;
template bool const & BSTValueEventSink<PipboyLightEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<CurrentRadiationSourceCount>::RegisterSink(BSTEventSink<CurrentRadiationSourceCount> *);
template void BSTEventSource<ExitPowerArmor::Event>::RegisterSink(BSTEventSink<ExitPowerArmor::Event> *);
template void BSTEventSource<PreloadPowerArmor::Event>::RegisterSink(BSTEventSink<PreloadPowerArmor::Event> *);
template void BSTEventSource<PowerArmorLightData>::RegisterSink(BSTEventSink<PowerArmorLightData> *);
template void BSTEventSource<RequestHUDModesEvent>::RegisterSink(BSTEventSink<RequestHUDModesEvent> *);
template void BSTEventSource<DirectionalHitIndicatorResultEvent>::RegisterSink(BSTEventSink<DirectionalHitIndicatorResultEvent> *);
template void BSTEventSource<ExplosiveIndicatorResultEvent>::RegisterSink(BSTEventSink<ExplosiveIndicatorResultEvent> *);
template void BSTEventSource<PipboyLightEvent>::RegisterSink(BSTEventSink<PipboyLightEvent> *);
template void BSTArray<HUDModeType, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<HUDModeType> BSTArray<HUDModeType, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<HUDModeType>);
template void BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<CurrentRadiationSourceCount>::UnregisterSink(BSTEventSink<CurrentRadiationSourceCount> *);
template void BSTEventSource<ExitPowerArmor::Event>::UnregisterSink(BSTEventSink<ExitPowerArmor::Event> *);
template void BSTEventSource<PreloadPowerArmor::Event>::UnregisterSink(BSTEventSink<PreloadPowerArmor::Event> *);
template void BSTEventSource<PowerArmorLightData>::UnregisterSink(BSTEventSink<PowerArmorLightData> *);
template void BSTEventSource<RequestHUDModesEvent>::UnregisterSink(BSTEventSink<RequestHUDModesEvent> *);
template void BSTEventSource<DirectionalHitIndicatorResultEvent>::UnregisterSink(BSTEventSink<DirectionalHitIndicatorResultEvent> *);
template void BSTEventSource<ExplosiveIndicatorResultEvent>::UnregisterSink(BSTEventSink<ExplosiveIndicatorResultEvent> *);
template void BSTEventSource<PipboyLightEvent>::UnregisterSink(BSTEventSink<PipboyLightEvent> *);
template void std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::_Delete();
template BSTArrayIterator<BSTEventSink<ExitPowerArmor::Event> *> BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PreloadPowerArmor::Event> *> BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDModeEvent> *> BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDReinitializedEvent> *> BSTArray<BSTEventSink<HUDReinitializedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PowerArmorLightData> *> BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<RequestHUDModesEvent> *> BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>> BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::begin();
template BSTArrayIterator<HUDModeType> BSTArray<HUDModeType, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ExitPowerArmor::Event> *> BSTArray<BSTEventSink<ExitPowerArmor::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PreloadPowerArmor::Event> *> BSTArray<BSTEventSink<PreloadPowerArmor::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDModeEvent> *> BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDReinitializedEvent> *> BSTArray<BSTEventSink<HUDReinitializedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PowerArmorLightData> *> BSTArray<BSTEventSink<PowerArmorLightData> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<RequestHUDModesEvent> *> BSTArray<BSTEventSink<RequestHUDModesEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>> BSTArray<std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>, BSTSmallArrayHeapAllocator<256>>::end();
template BSTArrayIterator<HUDModeType> BSTArray<HUDModeType, BSTArrayHeapAllocator>::end();
template HUDComponentBase * std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::get() const;
template std::default_delete<HUDComponentBase> & std::_Unique_ptr_base<HUDComponentBase, std::default_delete<HUDComponentBase>, 1>::get_deleter();
template HUDComponentBase * std::pointer_traits<HUDComponentBase *>::pointer_to(HUDComponentBase &);
template HUDComponentBase * std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::release();
template void std::unique_ptr<HUDComponentBase, std::default_delete<HUDComponentBase>>::reset(HUDComponentBase *);

#ifdef BETAVERSION
template HUDDataBase const & mustDerefHelper::mustDerefT<HUDDataBase>(HUDDataBase const *, char const *);
#endif
