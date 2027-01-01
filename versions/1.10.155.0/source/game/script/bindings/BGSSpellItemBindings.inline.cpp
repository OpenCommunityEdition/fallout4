// The inline functions and templates of headers that the original's compiler wrote out for BGSSpellItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgsspellitembindings.local.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::CastFunctor *);
template GameScript::ConcreteDelayFunctorFactory<GameScript::CastFunctor, 21>::ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<SpellItem, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR *, TESObjectREFR *>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR *, Actor *, TESObjectREFR *>::NativeFunction3(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, Actor *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction2<SpellItem, void, TESObjectREFR *, TESObjectREFR *>::NativeLatentFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction3<SpellItem, void, TESObjectREFR *, Actor *, TESObjectREFR *>::NativeLatentFunction3(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, Actor *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template GameScript::ConcreteDelayFunctorFactory<GameScript::CastFunctor, 21>::~ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<SpellItem, bool>::~NativeFunction0();
template BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR *, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR *, Actor *, TESObjectREFR *>::~NativeFunction3();
template BSScript::NativeLatentFunction2<SpellItem, void, TESObjectREFR *, TESObjectREFR *>::~NativeLatentFunction2();
template BSScript::NativeLatentFunction3<SpellItem, void, TESObjectREFR *, Actor *, TESObjectREFR *>::~NativeLatentFunction3();
template bool BSScript::NativeFunction0<SpellItem, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<SpellItem, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR *, TESObjectREFR *>::StubHandler<bool, TESObjectREFR *, TESObjectREFR *, 0, BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, TESObjectREFR *), TESObjectREFR *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR *, Actor *, TESObjectREFR *>::StubHandler<bool, TESObjectREFR *, Actor *, TESObjectREFR *, 0, BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR *, Actor *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, Actor *, TESObjectREFR *), TESObjectREFR *, Actor *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::CastFunctor, 21>::GetFunctorType() const;
template bool BSScript::NativeFunction0<SpellItem, bool>::HasStub() const;
template bool BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR *, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR *, Actor *, TESObjectREFR *>::HasStub() const;
template bool BSScript::SelfTraits<SpellItem>::IsValid(SpellItem *&);
template bool BSScript::NativeFunction0<SpellItem, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR *, Actor *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template SpellItem * BSScript::SelfTraits<SpellItem>::TypeToPointer(SpellItem *&);
