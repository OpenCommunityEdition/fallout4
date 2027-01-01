// The inline functions and templates of headers that the original's compiler wrote out for BGSUtilityBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bindings/bgsutilitybindings.local.h"
#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#endif

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[78]>(char const (&)[78], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::NativeFunction1(char const *, char const *, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::NativeFunction1(char const *, char const *, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, int, int, int>::NativeFunction2(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, void *, int, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::NativeFunction3(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &>::NativeFunction5(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, BSFixedString const &, unsigned int>::NativeLatentFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, void, float>::NativeLatentFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction3<BSScript::StaticFunctionTag, BSScript::Variable, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::NativeLatentFunction3(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, int, int, int>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, bool>::~NativeFunction2();
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::~NativeFunction3();
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::~NativeFunction3();
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &>::~NativeFunction5();
template BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, BSFixedString const &, unsigned int>::~NativeLatentFunction1();
template BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, void, float>::~NativeLatentFunction1();
template BSScript::NativeLatentFunction3<BSScript::StaticFunctionTag, BSScript::Variable, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::~NativeLatentFunction3();
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, int, int, int>::StubHandler<int, int, int, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, int, int, int>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, void *, int, int), int, int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::StubHandler<BSFixedString, unsigned int, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::StubHandler<BSFixedString, float, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::DummyStruct>::CallStub(BSScript::Variable &, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &>::StubHandler<void, BSFixedString const &, BSFixedString const &, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &), BSFixedString const &, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &>::StubHandler<void, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, 1, BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &), BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::StubHandler<void, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, 1, BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, bool>::StubHandler<void, BSFixedString const &, bool, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, bool), BSFixedString const &, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::StubHandler<bool, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, 1, BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::StubHandler<bool, unsigned int, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, int, int, int>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, bool>::HasStub() const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::HasStub() const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::HasStub() const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;

#ifdef BETAVERSION
template BSTSingletonImplicit<GameScript::CellFootprintCapture>::BSTSingletonImplicit();
template BSTSingletonImplicit<GameScript::FrameRateCapture>::BSTSingletonImplicit();
template BSTSingletonImplicit<GameScript::CellFootprintCapture>::~BSTSingletonImplicit();
template BSTSingletonImplicit<GameScript::FrameRateCapture>::~BSTSingletonImplicit();
#endif
