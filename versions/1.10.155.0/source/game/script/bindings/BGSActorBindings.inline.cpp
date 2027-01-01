// The inline functions and templates of headers that the original's compiler wrote out for BGSActorBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) DelayFunctor; }
namespace GameScript { class __declspec(dllexport) DelayFunctorFactory; }
class __declspec(dllexport) Actor;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/interface/menus/bartermenu.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgsactorbindings.local.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.h"
#include "shared/ai/package.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_SpellItem)(const SpellItem *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<SpellItem>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESFaction)(const TESFaction *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESFaction>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESPackage)(const TESPackage *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESPackage>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectWEAP)(const TESObjectWEAP *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectWEAP>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectARMO)(const TESObjectARMO *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectARMO>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESNPC)(const TESNPC *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESNPC>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESRace)(const TESRace *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESRace>;
void (*pBSScript_Internal_BindCObject_SpellItem)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const SpellItem *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<SpellItem>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESFaction)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESFaction *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESFaction>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
void (*pBSScript_Internal_BindCObject_TESPackage)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESPackage *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESPackage>;
void (*pBSScript_Internal_BindCObject_TESObjectWEAP)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectWEAP *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectWEAP>;
void (*pBSScript_Internal_BindCObject_TESObjectARMO)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectARMO *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectARMO>;
void (*pBSScript_Internal_BindCObject_TESNPC)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESNPC *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESNPC>;
void (*pBSScript_Internal_BindCObject_TESRace)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESRace *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESRace>;
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::AttachAshPileFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::MoveToPackLocFunctor *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::ResurrectFunctor *);
template void BSScript::IVirtualMachine::PostErrorToLogger<char[256]>(char const (&)[256], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[24]>(char const (&)[24], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[25]>(char const (&)[25], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[26]>(char const (&)[26], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[27]>(char const (&)[27], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[28]>(char const (&)[28], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[29]>(char const (&)[29], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[30]>(char const (&)[30], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[33]>(char const (&)[33], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[35]>(char const (&)[35], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[36]>(char const (&)[36], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[37]>(char const (&)[37], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[38]>(char const (&)[38], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[39]>(char const (&)[39], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[41]>(char const (&)[41], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[42]>(char const (&)[42], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[43]>(char const (&)[43], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[44]>(char const (&)[44], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[45]>(char const (&)[45], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[47]>(char const (&)[47], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[48]>(char const (&)[48], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[51]>(char const (&)[51], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[53]>(char const (&)[53], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[54]>(char const (&)[54], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[61]>(char const (&)[61], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char[1024]>(char const (&)[1024], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[74]>(char const (&)[74], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const *>(char const *const &, unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::ArrayWrapper<Actor *>::ReplaceArray<BSScrapArrayAllocator>(BSTArray<Actor *, BSScrapArrayAllocator> const &, BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<Actor *>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<Actor *>::ArrayWrapper(BSScript::ArrayWrapper<Actor *> const &);
template BSScrapArray<BGSEquipSlot const *>::BSScrapArray();
template BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BGSEquipSlot const *>::BSTArrayConstIterator(BGSEquipSlot const *const *);
template BSTArrayIterator<BGSEquipSlot const *>::BSTArrayIterator(BGSEquipSlot const **);
template GameScript::ConcreteDelayFunctorFactory<GameScript::AttachAshPileFunctor, 13>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToPackLocFunctor, 10>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ResurrectFunctor, 20>::ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<Actor, int>::NativeFunction0(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, float>::NativeFunction0(char const *, char const *, float (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, Actor *>::NativeFunction0(char const *, char const *, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, TESFaction *>::NativeFunction0(char const *, char const *, TESFaction * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, TESNPC *>::NativeFunction0(char const *, char const *, TESNPC * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, TESObjectARMO *>::NativeFunction0(char const *, char const *, TESObjectARMO * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, TESObjectREFR *>::NativeFunction0(char const *, char const *, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, TESPackage *>::NativeFunction0(char const *, char const *, TESPackage * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, TESRace *>::NativeFunction0(char const *, char const *, TESRace * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor *>>::NativeFunction0(char const *, char const *, BSScript::ArrayWrapper<Actor *> (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<Actor, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, int, unsigned int>::NativeFunction1(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, int, Actor *>::NativeFunction1(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, int, TESFaction *>::NativeFunction1(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, unsigned int, Actor *>::NativeFunction1(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, unsigned int, TESObjectREFR *>::NativeFunction1(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, SpellItem *, unsigned int>::NativeFunction1(char const *, char const *, SpellItem * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, TESObjectWEAP *, unsigned int>::NativeFunction1(char const *, char const *, TESObjectWEAP * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, BSFixedString const &>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, unsigned int>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, Actor *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, BGSKeyword *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSKeyword *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, BGSPerk *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, BGSTextureSet *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSTextureSet *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, BGSVoiceType *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSVoiceType *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, TESCombatStyle *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESCombatStyle *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, TESFaction *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, TESForm *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, TESObjectREFR *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, TESRace *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESRace *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, BSFixedString const &>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, Actor *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, BGSKeyword *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSKeyword *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, BGSPerk *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, EffectSetting *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, EffectSetting *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, SpellItem *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, TESFaction *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, TESForm *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, TESIdleForm *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESIdleForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, TESObjectREFR *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, bool, bool>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, SpellItem &, TESObjectREFR *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem &, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, BSFixedString const &, float>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, float, float>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, float, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, Actor *, int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, Actor *, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, BGSOutfit *, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSOutfit *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, BGSPerk *, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, SpellItem *, unsigned int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, TESFaction *, int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, TESForm *, int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, TESObjectREFR *, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, void, bool, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, bool, BGSAction *, TESObjectREFR *>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSAction *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, bool, BGSAssociationType *, Actor *>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSAssociationType *, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, bool, SpellItem *, bool>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, bool, TESIdleForm *, TESObjectREFR *>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESIdleForm *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<Actor, bool, TESObjectREFR *, float>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<Actor, void, BGSHeadPart *, bool, bool>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSHeadPart *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<Actor, void, TESForm *, bool, bool>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<Actor, void, bool, bool, bool>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction4<Actor, void, BSFixedString const &, bool, bool, bool>::NativeFunction4(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &, bool, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction0<Actor, void>::NativeLatentFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR *, float>::NativeLatentFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::ArrayWrapper<Actor *>::~ArrayWrapper();
template BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSEquipSlot const *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSEquipSlot const *>::~BSTArrayIterator();
template GameScript::ConcreteDelayFunctorFactory<GameScript::AttachAshPileFunctor, 13>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToPackLocFunctor, 10>::~ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ResurrectFunctor, 20>::~ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<Actor, int>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, float>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, Actor *>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, TESFaction *>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, TESNPC *>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, TESObjectARMO *>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, TESObjectREFR *>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, TESPackage *>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, TESRace *>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor *>>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, void>::~NativeFunction0();
template BSScript::NativeFunction0<Actor, bool>::~NativeFunction0();
template BSScript::NativeFunction1<Actor, int, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, int, Actor *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, int, TESFaction *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, unsigned int, Actor *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, unsigned int, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, SpellItem *, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, TESObjectWEAP *, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, Actor *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, BGSKeyword *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, BGSPerk *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, BGSTextureSet *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, BGSVoiceType *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, TESCombatStyle *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, TESFaction *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, TESForm *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, TESRace *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, void, bool>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, Actor *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, BGSKeyword *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, BGSPerk *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, EffectSetting *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, SpellItem *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, TESFaction *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, TESForm *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, TESIdleForm *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction1<Actor, bool, bool>::~NativeFunction1();
template BSScript::NativeFunction2<Actor, void, SpellItem &, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, BSFixedString const &, float>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, float, float>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, float, bool>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, Actor *, int>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, Actor *, bool>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, BGSOutfit *, bool>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, BGSPerk *, bool>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, SpellItem *, unsigned int>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, TESFaction *, int>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, TESForm *, int>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, TESObjectREFR *, bool>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, void, bool, bool>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, bool, BGSAction *, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, bool, BGSAssociationType *, Actor *>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, bool, SpellItem *, bool>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, bool, TESIdleForm *, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeFunction2<Actor, bool, TESObjectREFR *, float>::~NativeFunction2();
template BSScript::NativeFunction3<Actor, void, BGSHeadPart *, bool, bool>::~NativeFunction3();
template BSScript::NativeFunction3<Actor, void, TESForm *, bool, bool>::~NativeFunction3();
template BSScript::NativeFunction3<Actor, void, bool, bool, bool>::~NativeFunction3();
template BSScript::NativeFunction4<Actor, void, BSFixedString const &, bool, bool, bool>::~NativeFunction4();
template BSScript::NativeLatentFunction0<Actor, void>::~NativeLatentFunction0();
template BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR *, float>::~NativeLatentFunction2();
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTArrayConstIterator<BGSEquipSlot const *>::operator!=(BSTArrayConstIterator<BGSEquipSlot const *> const &) const;
template BGSEquipSlot const *& BSTArrayIterator<BGSEquipSlot const *>::operator*() const;
template BSTArrayIterator<BGSEquipSlot const *> & BSTArrayIterator<BGSEquipSlot const *>::operator++();
template bool BSScript::NativeFunction0<Actor, int>::StubHandler<int, 0, BSScript::NativeFunction0<Actor, int>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, int, unsigned int>::StubHandler<int, unsigned int, 0, BSScript::NativeFunction1<Actor, int, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, int, Actor *>::StubHandler<int, Actor *, 0, BSScript::NativeFunction1<Actor, int, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), Actor *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, int, TESFaction *>::StubHandler<int, TESFaction *, 0, BSScript::NativeFunction1<Actor, int, TESFaction *>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *), TESFaction *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<Actor, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, unsigned int, Actor *>::StubHandler<unsigned int, Actor *, 0, BSScript::NativeFunction1<Actor, unsigned int, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), Actor *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, unsigned int, TESObjectREFR *>::StubHandler<unsigned int, TESObjectREFR *, 0, BSScript::NativeFunction1<Actor, unsigned int, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, float>::StubHandler<float, 0, BSScript::NativeFunction0<Actor, float>::DummyStruct>::CallStub(BSScript::Variable &, float (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, Actor *>::StubHandler<Actor *, 0, BSScript::NativeFunction0<Actor, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, SpellItem *, unsigned int>::StubHandler<SpellItem *, unsigned int, 0, BSScript::NativeFunction1<Actor, SpellItem *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, SpellItem * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, TESFaction *>::StubHandler<TESFaction *, 0, BSScript::NativeFunction0<Actor, TESFaction *>::DummyStruct>::CallStub(BSScript::Variable &, TESFaction * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, TESNPC *>::StubHandler<TESNPC *, 0, BSScript::NativeFunction0<Actor, TESNPC *>::DummyStruct>::CallStub(BSScript::Variable &, TESNPC * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, TESObjectARMO *>::StubHandler<TESObjectARMO *, 0, BSScript::NativeFunction0<Actor, TESObjectARMO *>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectARMO * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, TESObjectREFR *>::StubHandler<TESObjectREFR *, 0, BSScript::NativeFunction0<Actor, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, TESObjectWEAP *, unsigned int>::StubHandler<TESObjectWEAP *, unsigned int, 0, BSScript::NativeFunction1<Actor, TESObjectWEAP *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectWEAP * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, TESPackage *>::StubHandler<TESPackage *, 0, BSScript::NativeFunction0<Actor, TESPackage *>::DummyStruct>::CallStub(BSScript::Variable &, TESPackage * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, TESRace *>::StubHandler<TESRace *, 0, BSScript::NativeFunction0<Actor, TESRace *>::DummyStruct>::CallStub(BSScript::Variable &, TESRace * (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor *>>::StubHandler<BSScript::ArrayWrapper<Actor *>, 0, BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor *>>::DummyStruct>::CallStub(BSScript::Variable &, BSScript::ArrayWrapper<Actor *> (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, void>::StubHandler<void, 0, BSScript::NativeFunction0<Actor, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, SpellItem &, TESObjectREFR *>::StubHandler<void, SpellItem &, TESObjectREFR *, 0, BSScript::NativeFunction2<Actor, void, SpellItem &, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem &, TESObjectREFR *), SpellItem &, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, BSFixedString const &>::StubHandler<void, BSFixedString const &, 0, BSScript::NativeFunction1<Actor, void, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, BSFixedString const &, float>::StubHandler<void, BSFixedString const &, float, 0, BSScript::NativeFunction2<Actor, void, BSFixedString const &, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &, float), BSFixedString const &, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction4<Actor, void, BSFixedString const &, bool, bool, bool>::StubHandler<void, BSFixedString const &, bool, bool, bool, 0, BSScript::NativeFunction4<Actor, void, BSFixedString const &, bool, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &, bool, bool, bool), BSFixedString const &, bool, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, unsigned int>::StubHandler<void, unsigned int, 0, BSScript::NativeFunction1<Actor, void, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, float, float>::StubHandler<void, float, float, 0, BSScript::NativeFunction2<Actor, void, float, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, float), float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, float, bool>::StubHandler<void, float, bool, 0, BSScript::NativeFunction2<Actor, void, float, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, bool), float, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, Actor *>::StubHandler<void, Actor *, 0, BSScript::NativeFunction1<Actor, void, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), Actor *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, Actor *, int>::StubHandler<void, Actor *, int, 0, BSScript::NativeFunction2<Actor, void, Actor *, int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *, int), Actor *, int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, Actor *, bool>::StubHandler<void, Actor *, bool, 0, BSScript::NativeFunction2<Actor, void, Actor *, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *, bool), Actor *, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<Actor, void, BGSHeadPart *, bool, bool>::StubHandler<void, BGSHeadPart *, bool, bool, 0, BSScript::NativeFunction3<Actor, void, BGSHeadPart *, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSHeadPart *, bool, bool), BGSHeadPart *, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, BGSKeyword *>::StubHandler<void, BGSKeyword *, 0, BSScript::NativeFunction1<Actor, void, BGSKeyword *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSKeyword *), BGSKeyword *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, BGSOutfit *, bool>::StubHandler<void, BGSOutfit *, bool, 0, BSScript::NativeFunction2<Actor, void, BGSOutfit *, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSOutfit *, bool), BGSOutfit *, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, BGSPerk *>::StubHandler<void, BGSPerk *, 0, BSScript::NativeFunction1<Actor, void, BGSPerk *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *), BGSPerk *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, BGSPerk *, bool>::StubHandler<void, BGSPerk *, bool, 0, BSScript::NativeFunction2<Actor, void, BGSPerk *, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *, bool), BGSPerk *, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, BGSTextureSet *>::StubHandler<void, BGSTextureSet *, 0, BSScript::NativeFunction1<Actor, void, BGSTextureSet *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSTextureSet *), BGSTextureSet *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, BGSVoiceType *>::StubHandler<void, BGSVoiceType *, 0, BSScript::NativeFunction1<Actor, void, BGSVoiceType *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSVoiceType *), BGSVoiceType *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, SpellItem *, unsigned int>::StubHandler<void, SpellItem *, unsigned int, 0, BSScript::NativeFunction2<Actor, void, SpellItem *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *, unsigned int), SpellItem *, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, TESCombatStyle *>::StubHandler<void, TESCombatStyle *, 0, BSScript::NativeFunction1<Actor, void, TESCombatStyle *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESCombatStyle *), TESCombatStyle *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, TESFaction *>::StubHandler<void, TESFaction *, 0, BSScript::NativeFunction1<Actor, void, TESFaction *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *), TESFaction *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, TESFaction *, int>::StubHandler<void, TESFaction *, int, 0, BSScript::NativeFunction2<Actor, void, TESFaction *, int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *, int), TESFaction *, int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, TESForm *>::StubHandler<void, TESForm *, 0, BSScript::NativeFunction1<Actor, void, TESForm *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *), TESForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, TESForm *, int>::StubHandler<void, TESForm *, int, 0, BSScript::NativeFunction2<Actor, void, TESForm *, int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *, int), TESForm *, int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<Actor, void, TESForm *, bool, bool>::StubHandler<void, TESForm *, bool, bool, 0, BSScript::NativeFunction3<Actor, void, TESForm *, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *, bool, bool), TESForm *, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, 0, BSScript::NativeFunction1<Actor, void, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, TESObjectREFR *, bool>::StubHandler<void, TESObjectREFR *, bool, 0, BSScript::NativeFunction2<Actor, void, TESObjectREFR *, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *, bool), TESObjectREFR *, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, TESRace *>::StubHandler<void, TESRace *, 0, BSScript::NativeFunction1<Actor, void, TESRace *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESRace *), TESRace *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<Actor, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, void, bool, bool>::StubHandler<void, bool, bool, 0, BSScript::NativeFunction2<Actor, void, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool, bool), bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<Actor, void, bool, bool, bool>::StubHandler<void, bool, bool, bool, 0, BSScript::NativeFunction3<Actor, void, bool, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool, bool, bool), bool, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<Actor, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<Actor, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, BSFixedString const &>::StubHandler<bool, BSFixedString const &, 0, BSScript::NativeFunction1<Actor, bool, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, Actor *>::StubHandler<bool, Actor *, 0, BSScript::NativeFunction1<Actor, bool, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *), Actor *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, bool, BGSAction *, TESObjectREFR *>::StubHandler<bool, BGSAction *, TESObjectREFR *, 0, BSScript::NativeFunction2<Actor, bool, BGSAction *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSAction *, TESObjectREFR *), BGSAction *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, bool, BGSAssociationType *, Actor *>::StubHandler<bool, BGSAssociationType *, Actor *, 0, BSScript::NativeFunction2<Actor, bool, BGSAssociationType *, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSAssociationType *, Actor *), BGSAssociationType *, Actor *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, BGSKeyword *>::StubHandler<bool, BGSKeyword *, 0, BSScript::NativeFunction1<Actor, bool, BGSKeyword *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSKeyword *), BGSKeyword *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, BGSPerk *>::StubHandler<bool, BGSPerk *, 0, BSScript::NativeFunction1<Actor, bool, BGSPerk *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *), BGSPerk *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, EffectSetting *>::StubHandler<bool, EffectSetting *, 0, BSScript::NativeFunction1<Actor, bool, EffectSetting *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, EffectSetting *), EffectSetting *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, SpellItem *>::StubHandler<bool, SpellItem *, 0, BSScript::NativeFunction1<Actor, bool, SpellItem *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *), SpellItem *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, bool, SpellItem *, bool>::StubHandler<bool, SpellItem *, bool, 0, BSScript::NativeFunction2<Actor, bool, SpellItem *, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *, bool), SpellItem *, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, TESFaction *>::StubHandler<bool, TESFaction *, 0, BSScript::NativeFunction1<Actor, bool, TESFaction *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *), TESFaction *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, TESForm *>::StubHandler<bool, TESForm *, 0, BSScript::NativeFunction1<Actor, bool, TESForm *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *), TESForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, TESIdleForm *>::StubHandler<bool, TESIdleForm *, 0, BSScript::NativeFunction1<Actor, bool, TESIdleForm *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESIdleForm *), TESIdleForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, bool, TESIdleForm *, TESObjectREFR *>::StubHandler<bool, TESIdleForm *, TESObjectREFR *, 0, BSScript::NativeFunction2<Actor, bool, TESIdleForm *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESIdleForm *, TESObjectREFR *), TESIdleForm *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, TESObjectREFR *>::StubHandler<bool, TESObjectREFR *, 0, BSScript::NativeFunction1<Actor, bool, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<Actor, bool, TESObjectREFR *, float>::StubHandler<bool, TESObjectREFR *, float, 0, BSScript::NativeFunction2<Actor, bool, TESObjectREFR *, float>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *, float), TESObjectREFR *, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, bool, bool>::StubHandler<bool, bool, 0, BSScript::NativeFunction1<Actor, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template void BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::Clear(bool);
template BSScript::Variable BSScript::TypeTraits<SpellItem *>::CreateVarFromValue(SpellItem *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESFaction *>::CreateVarFromValue(TESFaction *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESNPC *>::CreateVarFromValue(TESNPC *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESObjectARMO *>::CreateVarFromValue(TESObjectARMO *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESObjectWEAP *>::CreateVarFromValue(TESObjectWEAP *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESPackage *>::CreateVarFromValue(TESPackage *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESRace *>::CreateVarFromValue(TESRace *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<BSScript::ArrayWrapper<Actor *>>::CreateVarFromValue(BSScript::ArrayWrapper<Actor *>, BSScript::IVirtualMachine &);
template void BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>::Destroy(GameScript::PathingCallbackMgr *);
template void BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template SpellItem & BSScript::TypeTraits<SpellItem &>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template struct Emit<const BSFixedString & (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<const BSFixedString &>::ExtractFromVariable>;
template struct Emit<unsigned int (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<unsigned int>::ExtractFromVariable>;
template Actor * BSScript::TypeTraits<Actor *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSAction * BSScript::TypeTraits<BGSAction *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSAssociationType * BSScript::TypeTraits<BGSAssociationType *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSHeadPart * BSScript::TypeTraits<BGSHeadPart *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSKeyword * BSScript::TypeTraits<BGSKeyword *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSOutfit * BSScript::TypeTraits<BGSOutfit *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSPerk * BSScript::TypeTraits<BGSPerk *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSTextureSet * BSScript::TypeTraits<BGSTextureSet *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSVoiceType * BSScript::TypeTraits<BGSVoiceType *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template EffectSetting * BSScript::TypeTraits<EffectSetting *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template SpellItem * BSScript::TypeTraits<SpellItem *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESCombatStyle * BSScript::TypeTraits<TESCombatStyle *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESFaction * BSScript::TypeTraits<TESFaction *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESForm * BSScript::TypeTraits<TESForm *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESIdleForm * BSScript::TypeTraits<TESIdleForm *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESObjectREFR * BSScript::TypeTraits<TESObjectREFR *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESRace * BSScript::TypeTraits<TESRace *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template SpellItem & BSScript::TypeTraits<SpellItem &>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template struct Emit<const BSFixedString & (*)(const BSScript::StackFrame &, unsigned int, unsigned int, BSScript::IVirtualMachine &), &BSScript::TypeTraits<const BSFixedString &>::GetFromStackFrame>;
template struct Emit<int (*)(const BSScript::StackFrame &, unsigned int, unsigned int, BSScript::IVirtualMachine &), &BSScript::TypeTraits<int>::GetFromStackFrame>;
template struct Emit<unsigned int (*)(const BSScript::StackFrame &, unsigned int, unsigned int, BSScript::IVirtualMachine &), &BSScript::TypeTraits<unsigned int>::GetFromStackFrame>;
template Actor * BSScript::TypeTraits<Actor *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSAction * BSScript::TypeTraits<BGSAction *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSAssociationType * BSScript::TypeTraits<BGSAssociationType *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSHeadPart * BSScript::TypeTraits<BGSHeadPart *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSKeyword * BSScript::TypeTraits<BGSKeyword *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSOutfit * BSScript::TypeTraits<BGSOutfit *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSPerk * BSScript::TypeTraits<BGSPerk *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSTextureSet * BSScript::TypeTraits<BGSTextureSet *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSVoiceType * BSScript::TypeTraits<BGSVoiceType *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template EffectSetting * BSScript::TypeTraits<EffectSetting *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template SpellItem * BSScript::TypeTraits<SpellItem *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template TESCombatStyle * BSScript::TypeTraits<TESCombatStyle *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template TESFaction * BSScript::TypeTraits<TESFaction *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template TESForm * BSScript::TypeTraits<TESForm *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template TESIdleForm * BSScript::TypeTraits<TESIdleForm *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template TESObjectREFR * BSScript::TypeTraits<TESObjectREFR *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template TESRace * BSScript::TypeTraits<TESRace *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template struct Emit<bool (*)(const BSScript::StackFrame &, unsigned int, unsigned int, BSScript::IVirtualMachine &), &BSScript::TypeTraits<bool>::GetFromStackFrame>;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::AttachAshPileFunctor, 13>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::MoveToPackLocFunctor, 10>::GetFunctorType() const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::ResurrectFunctor, 20>::GetFunctorType() const;
template bool BSScript::NativeFunction0<Actor, int>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, float>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, Actor *>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, TESFaction *>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, TESNPC *>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, TESObjectARMO *>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, TESPackage *>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, TESRace *>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor *>>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, void>::HasStub() const;
template bool BSScript::NativeFunction0<Actor, bool>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, int, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, int, Actor *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, int, TESFaction *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, unsigned int, Actor *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, unsigned int, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, SpellItem *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, TESObjectWEAP *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, Actor *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, BGSKeyword *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, BGSPerk *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, BGSTextureSet *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, BGSVoiceType *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, TESCombatStyle *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, TESFaction *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, TESForm *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, TESRace *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, bool>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, Actor *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, BGSKeyword *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, BGSPerk *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, EffectSetting *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, SpellItem *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, TESFaction *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, TESForm *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, TESIdleForm *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, SpellItem &, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, BSFixedString const &, float>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, float, float>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, float, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, Actor *, int>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, Actor *, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, BGSOutfit *, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, BGSPerk *, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, SpellItem *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, TESFaction *, int>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, TESForm *, int>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, TESObjectREFR *, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, void, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, bool, BGSAction *, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, bool, BGSAssociationType *, Actor *>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, bool, SpellItem *, bool>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, bool, TESIdleForm *, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<Actor, bool, TESObjectREFR *, float>::HasStub() const;
template bool BSScript::NativeFunction3<Actor, void, BGSHeadPart *, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction3<Actor, void, TESForm *, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction3<Actor, void, bool, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction4<Actor, void, BSFixedString const &, bool, bool, bool>::HasStub() const;
template bool BSScript::SelfTraits<Actor>::IsValid(Actor *&);
template void BSTSingletonSDM<GameScript::PathingCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>>>::KillSDM();
template bool BSScript::NativeFunction0<Actor, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, TESFaction *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, TESNPC *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, TESObjectARMO *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, TESPackage *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, TESRace *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor *>>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<Actor, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, int, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, int, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, int, TESFaction *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, unsigned int, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, unsigned int, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, SpellItem *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, TESObjectWEAP *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, BGSKeyword *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, BGSPerk *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, BGSTextureSet *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, BGSVoiceType *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, TESCombatStyle *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, TESFaction *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, TESForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, TESRace *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, BGSKeyword *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, BGSPerk *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, EffectSetting *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, SpellItem *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, TESFaction *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, TESForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, TESIdleForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<Actor, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, SpellItem &, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, BSFixedString const &, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, float, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, Actor *, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, Actor *, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, BGSOutfit *, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, BGSPerk *, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, SpellItem *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, TESFaction *, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, TESForm *, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, TESObjectREFR *, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, void, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, bool, BGSAction *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, bool, BGSAssociationType *, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, bool, SpellItem *, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, bool, TESIdleForm *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<Actor, bool, TESObjectREFR *, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<Actor, void, BGSHeadPart *, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<Actor, void, TESForm *, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<Actor, void, bool, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction4<Actor, void, BSFixedString const &, bool, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::ArrayWrapper<Actor *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<SpellItem &>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSAction *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSAssociationType *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSHeadPart *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSKeyword *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSOutfit *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSPerk *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSTextureSet *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSVoiceType *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<SpellItem *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESCombatStyle *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESFaction *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESIdleForm *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESNPC *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESObjectARMO *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESObjectWEAP *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESPackage *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESRace *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<SpellItem const *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESFaction const *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESNPC const *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESObjectARMO const *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESObjectWEAP const *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESRace const *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BSScript::ArrayWrapper<Actor *>>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::ArrayWrapper<Actor *>::QVariable() const;
template bool BSScript::TypeTraits<SpellItem &>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<Actor *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSAction *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSAssociationType *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSHeadPart *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSKeyword *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSOutfit *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSPerk *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSTextureSet *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSVoiceType *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<EffectSetting *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<SpellItem *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESCombatStyle *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESFaction *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESForm *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESIdleForm *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESObjectREFR *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESRace *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template Actor * BSScript::SelfTraits<Actor>::TypeToPointer(Actor *&);
template BSTArrayIterator<BGSEquipSlot const *> BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSEquipSlot const *> BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSScript::NativeFunction1<Actor, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<Actor, void, float, float, float>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction4<Actor, void, float, float, float, float>::NativeFunction4(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<Actor, void, float>::~NativeFunction1();
template BSScript::NativeFunction3<Actor, void, float, float, float>::~NativeFunction3();
template BSScript::NativeFunction4<Actor, void, float, float, float, float>::~NativeFunction4();
template bool BSScript::NativeFunction1<Actor, void, float>::StubHandler<void, float, 0, BSScript::NativeFunction1<Actor, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<Actor, void, float, float, float>::StubHandler<void, float, float, float, 0, BSScript::NativeFunction3<Actor, void, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, float, float), float, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction4<Actor, void, float, float, float, float>::StubHandler<void, float, float, float, float, 0, BSScript::NativeFunction4<Actor, void, float, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, Actor *, float, float, float, float), float, float, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<Actor, void, float>::HasStub() const;
template bool BSScript::NativeFunction3<Actor, void, float, float, float>::HasStub() const;
template bool BSScript::NativeFunction4<Actor, void, float, float, float, float>::HasStub() const;
template bool BSScript::NativeFunction1<Actor, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<Actor, void, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction4<Actor, void, float, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
#endif
