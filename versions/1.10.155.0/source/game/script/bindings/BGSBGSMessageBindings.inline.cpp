// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSMessageBindings.cpp, because its code used them.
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
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

template BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSMessage, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSMessage *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSFixedString const &>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction6<BGSMessage, void, BSFixedString const &, float, float, int, BSFixedString const &, int>::NativeFunction6(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSMessage *, BSFixedString const &, float, float, int, BSFixedString const &, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::NativeFunction9(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSMessage *, float, float, float, float, float, float, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction9<BGSMessage, int, float, float, float, float, float, float, float, float, float>::NativeLatentFunction9(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSMessage *, float, float, float, float, float, float, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::~NativeFunction0();
template BSScript::NativeFunction0<BGSMessage, void>::~NativeFunction0();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction6<BGSMessage, void, BSFixedString const &, float, float, int, BSFixedString const &, int>::~NativeFunction6();
template BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::~NativeFunction9();
template BSScript::NativeLatentFunction9<BGSMessage, int, float, float, float, float, float, float, float, float, float>::~NativeLatentFunction9();
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::StubHandler<void, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSMessage, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSMessage, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSMessage *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSFixedString const &>::StubHandler<void, BSFixedString const &, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction6<BGSMessage, void, BSFixedString const &, float, float, int, BSFixedString const &, int>::StubHandler<void, BSFixedString const &, float, float, int, BSFixedString const &, int, 0, BSScript::NativeFunction6<BGSMessage, void, BSFixedString const &, float, float, int, BSFixedString const &, int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSMessage *, BSFixedString const &, float, float, int, BSFixedString const &, int), BSFixedString const &, float, float, int, BSFixedString const &, int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::StubHandler<bool, float, float, float, float, float, float, float, float, float, 0, BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSMessage *, float, float, float, float, float, float, float, float, float), float, float, float, float, float, float, float, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSMessage * BSScript::TypeTraits<BGSMessage *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::HasStub() const;
template bool BSScript::NativeFunction0<BGSMessage, void>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction6<BGSMessage, void, BSFixedString const &, float, float, int, BSFixedString const &, int>::HasStub() const;
template bool BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::HasStub() const;
template bool BSScript::SelfTraits<BGSMessage>::IsValid(BGSMessage *&);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSMessage, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSMessage *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSMessage * BSScript::SelfTraits<BGSMessage>::TypeToPointer(BGSMessage *&);
