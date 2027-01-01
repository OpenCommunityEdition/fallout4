// The inline functions and templates of headers that the original's compiler wrote out for BGSScrollItemBindings.cpp, because its code used them.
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
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgsscrollitembindings.local.h"
#include "shared/magic/scrollitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::ScrollCastFunctor *);
template GameScript::ConcreteDelayFunctorFactory<GameScript::ScrollCastFunctor, 22>::ConcreteDelayFunctorFactory();
template BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR *, TESObjectREFR *>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, ScrollItem *, TESObjectREFR *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction2<ScrollItem, void, TESObjectREFR *, TESObjectREFR *>::NativeLatentFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, ScrollItem *, TESObjectREFR *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template GameScript::ConcreteDelayFunctorFactory<GameScript::ScrollCastFunctor, 22>::~ConcreteDelayFunctorFactory();
template BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR *, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeLatentFunction2<ScrollItem, void, TESObjectREFR *, TESObjectREFR *>::~NativeLatentFunction2();
template bool BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR *, TESObjectREFR *>::StubHandler<bool, TESObjectREFR *, TESObjectREFR *, 0, BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, ScrollItem *, TESObjectREFR *, TESObjectREFR *), TESObjectREFR *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template ScrollItem * BSScript::TypeTraits<ScrollItem *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::ScrollCastFunctor, 22>::GetFunctorType() const;
template bool BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR *, TESObjectREFR *>::HasStub() const;
template bool BSScript::SelfTraits<ScrollItem>::IsValid(ScrollItem *&);
template bool BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<ScrollItem *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template ScrollItem * BSScript::SelfTraits<ScrollItem>::TypeToPointer(ScrollItem *&);
