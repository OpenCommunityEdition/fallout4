// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFactionBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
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
#include "game/ai/aiprocess.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgstesfactionbindings.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesfaction.h"

template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SendPlayerToJailFunctor *);
template GameScript::ConcreteDelayFunctorFactory<GameScript::SendPlayerToJailFunctor, 18>::ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<TESFaction, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESFaction, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESFaction, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESFaction, unsigned int, Actor *>::NativeFunction1(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESFaction, void, unsigned int>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESFaction, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESFaction, bool, TESFaction *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESFaction, void, int, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, int, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESFaction, void, bool, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESFaction, bool, bool, bool>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<TESFaction, void, TESFaction *, bool, bool>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, TESFaction *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction2<TESFaction, void, bool, bool>::NativeLatentFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template GameScript::ConcreteDelayFunctorFactory<GameScript::SendPlayerToJailFunctor, 18>::~ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<TESFaction, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<TESFaction, void>::~NativeFunction0();
template BSScript::NativeFunction0<TESFaction, bool>::~NativeFunction0();
template BSScript::NativeFunction1<TESFaction, unsigned int, Actor *>::~NativeFunction1();
template BSScript::NativeFunction1<TESFaction, void, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<TESFaction, void, bool>::~NativeFunction1();
template BSScript::NativeFunction1<TESFaction, bool, TESFaction *>::~NativeFunction1();
template BSScript::NativeFunction2<TESFaction, void, int, bool>::~NativeFunction2();
template BSScript::NativeFunction2<TESFaction, void, bool, bool>::~NativeFunction2();
template BSScript::NativeFunction2<TESFaction, bool, bool, bool>::~NativeFunction2();
template BSScript::NativeFunction3<TESFaction, void, TESFaction *, bool, bool>::~NativeFunction3();
template BSScript::NativeLatentFunction2<TESFaction, void, bool, bool>::~NativeLatentFunction2();
template bool BSScript::NativeFunction0<TESFaction, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<TESFaction, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESFaction, unsigned int, Actor *>::StubHandler<unsigned int, Actor *, 0, BSScript::NativeFunction1<TESFaction, unsigned int, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, Actor *), Actor *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESFaction, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESFaction, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESFaction, void, int, bool>::StubHandler<void, int, bool, 0, BSScript::NativeFunction2<TESFaction, void, int, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, int, bool), int, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESFaction, void, unsigned int>::StubHandler<void, unsigned int, 0, BSScript::NativeFunction1<TESFaction, void, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<TESFaction, void, TESFaction *, bool, bool>::StubHandler<void, TESFaction *, bool, bool, 0, BSScript::NativeFunction3<TESFaction, void, TESFaction *, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, TESFaction *, bool, bool), TESFaction *, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESFaction, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<TESFaction, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESFaction, void, bool, bool>::StubHandler<void, bool, bool, 0, BSScript::NativeFunction2<TESFaction, void, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool, bool), bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESFaction, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<TESFaction, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESFaction, bool, TESFaction *>::StubHandler<bool, TESFaction *, 0, BSScript::NativeFunction1<TESFaction, bool, TESFaction *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, TESFaction *), TESFaction *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESFaction, bool, bool, bool>::StubHandler<bool, bool, bool, 0, BSScript::NativeFunction2<TESFaction, bool, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool, bool), bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::SendPlayerToJailFunctor, 18>::GetFunctorType() const;
template bool BSScript::NativeFunction0<TESFaction, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<TESFaction, void>::HasStub() const;
template bool BSScript::NativeFunction0<TESFaction, bool>::HasStub() const;
template bool BSScript::NativeFunction1<TESFaction, unsigned int, Actor *>::HasStub() const;
template bool BSScript::NativeFunction1<TESFaction, void, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<TESFaction, void, bool>::HasStub() const;
template bool BSScript::NativeFunction1<TESFaction, bool, TESFaction *>::HasStub() const;
template bool BSScript::NativeFunction2<TESFaction, void, int, bool>::HasStub() const;
template bool BSScript::NativeFunction2<TESFaction, void, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction2<TESFaction, bool, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction3<TESFaction, void, TESFaction *, bool, bool>::HasStub() const;
template bool BSScript::SelfTraits<TESFaction>::IsValid(TESFaction *&);
template bool BSScript::NativeFunction0<TESFaction, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESFaction, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESFaction, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESFaction, unsigned int, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESFaction, void, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESFaction, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESFaction, bool, TESFaction *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESFaction, void, int, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESFaction, void, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESFaction, bool, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<TESFaction, void, TESFaction *, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template TESFaction * BSScript::SelfTraits<TESFaction>::TypeToPointer(TESFaction *&);
