// The inline functions and templates of headers that the original's compiler wrote out for TESConditionFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AIWorldLocationContext;
namespace MiscStatManager { struct __declspec(dllexport) FindStatByCRC; }
namespace BSScript { class __declspec(dllexport) TypeInfo; }
namespace BSScript { class __declspec(dllexport) Variable; }
class __declspec(dllexport) IVisitProcedures;
namespace BSScript { class __declspec(dllexport) Object; }
namespace MovementLargeDelta { struct __declspec(dllexport) CurrentState; }
namespace MovementLargeDelta { struct __declspec(dllexport) DesiredState; }
namespace MovementLargeDelta { struct __declspec(dllexport) IdleSelectionData; }
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) Actor;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) SpellItem;
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) DialogueCameraState;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) IAnimationGraphManagerHolder;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) BGSNote;
class __declspec(dllexport) ProcessLists;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) TESFaction;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) TrespassPackage;
class __declspec(dllexport) GuardActorPackageData;
class __declspec(dllexport) TESWeather;
class __declspec(dllexport) VATS;
class __declspec(dllexport) BGSRelationship;
class __declspec(dllexport) ActionInput;
class __declspec(dllexport) BGSAttackData;
class __declspec(dllexport) TESCameraState;
namespace BGSMod { namespace Template { class __declspec(dllexport) Item; } }
class __declspec(dllexport) BGSLocation;
namespace BSScript { class __declspec(dllexport) ObjectTypeInfo; }
class __declspec(dllexport) PipboyManager;
class __declspec(dllexport) PipboyRadioController;
class __declspec(dllexport) BGSVisitProceduresCheckGuardWarnTarget;
class __declspec(dllexport) DetectionLevels;
class __declspec(dllexport) DetectionState;
class __declspec(dllexport) TESCustomPackageData;
class __declspec(dllexport) TESActorBaseData;
class __declspec(dllexport) ActorValue;
#ifdef BETAVERSION
class __declspec(dllexport) TESWaterSystem;
#endif

#include <functional>
#include <xtr1common>
#include "bsmain/setting.h"
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementlargedelta.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/vats.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/guardpackage.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboyradiocontroller.h"
#include "game/script/bgsgamescriptutils.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/ai/tescondition.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/camera/tescamerastate.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/miscstats.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/tesconditionfunctions.local.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesweather.h"
#ifdef BETAVERSION
#include "bsdevices/xprefsettings.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/water/teswater.h"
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

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
template IPackageDataAIWorldLocationHandle * BSBetaDyncast<IPackageDataAIWorldLocationHandle *, IPackageData *>(IPackageData *);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *> const &);
template void BGSInventoryList::ForEach<GetItemCountFunctor>(GetItemCountFunctor &) const;
template void TESObjectREFR::ForEachInventoryItem<GetItemCountFunctor>(GetItemCountFunctor &, bool) const;
template bool IsInArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *> const &);
template bool IsInArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &);
template BSScript::Object *&& std::forward<BSScript::Object *>(BSScript::Object *&);
template BSScrapArray<EquippedItem>::BSScrapArray();
template BSTArray<EquippedItem, BSScrapArrayAllocator>::BSTArray();
template BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<EquippedItem, BSScrapArrayAllocator>::~BSTArray();
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTThreadScrapFunction<BSContainer::ForEachResult (BSScript::Object *)>::~BSTThreadScrapFunction();
template std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSContainer::ForEachResult (BSScript::Object *)>::~function();
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::ObjectTypeInfo const *) const;
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator==(TESCameraState const *) const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::ObjectTypeInfo const *) const;
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<BGSAttackData>, BGSAttackData *>;
template BSScript::ObjectTypeInfo * BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BGSAttackData * NiPointer<BGSAttackData>::operator->() const;
template BSScript::IVirtualMachine & BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template bool ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *>::operator()(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &, TESCameraState *const &) const;
template BSScript::ObjectTypeInfo * BSTSmartPointerIntrusiveRefCount<BSScript::ObjectTypeInfo>::Acquire(BSScript::ObjectTypeInfo *);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template CombatTarget const & BSTArray<CombatTarget, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template struct Emit<SCRIPT_HEADER * (Script::*)(), &Script::GetHeader>;
template TESCameraState * BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<float (Script::*)(), &Script::GetQuestScriptGetSecondsBuffer>;
template bool BSSimpleList<Crime *>::IsEmpty() const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::IsInWater>;
template struct Emit<bool (*)(), &HitData::IsPredictingBaseDamage>;
template struct Emit<float (*)(float), &NiACos>;
template void const * BSTSmallArrayHeapAllocator<104>::QBuffer() const;
template struct Emit<const BGSActionData * (*)(), &TESIdleManager::QCurrentActionData>;
template struct Emit<BGSBodyPartDefs::LIMB_ENUM (HitData::*)() const, &HitData::QDamageLimb>;
template CombatManager & BSTSingletonSDM<CombatManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template PipboyManager & BSTSingletonSDM<PipboyManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatManager & BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::QInstance();
template PipboyManager & BSTSingletonSDMBase<BSTSDMTraits<PipboyManager, BSTSingletonSDMOpStaticBuffer<PipboyManager>>>::QInstance();
template CombatManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::QInstancePtr();
template PipboyManager *& BSTSingletonSDMBase<BSTSDMTraits<PipboyManager, BSTSingletonSDMOpStaticBuffer<PipboyManager>>>::QInstancePtr();
template void BSTSmartPointerIntrusiveRefCount<BSScript::Object>::Release(BSScript::Object *);
template void BSTSmartPointerIntrusiveRefCount<BSScript::ObjectTypeInfo>::Release(BSScript::ObjectTypeInfo *);
template bool std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template struct Emit<float (*)(float), &acos>;
template struct Emit<TESWeather * (Sky::*)() const, &Sky::GetCurrentWeather>;
template struct Emit<float (Sky::*)() const, &Sky::GetCurrentWeatherPct>;
template struct Emit<TESWeather * (Sky::*)() const, &Sky::GetLastWeather>;

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetItemCountFunctor>(GetItemCountFunctor &) const;
template struct Emit<bool (TESActorBaseData::*)() const, &TESActorBaseData::QUnique>;
#endif
