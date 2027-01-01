// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSceneBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesquest.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESQuest)(const TESQuest *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESQuest>;
void (*pBSScript_Internal_BindCObject_TESQuest)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESQuest *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESQuest>;
template BSScript::NativeFunction0<BGSScene, TESQuest *>::NativeFunction0(char const *, char const *, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSScene, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSScene, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSScene, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSScene, bool, unsigned int>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSScene, TESQuest *>::~NativeFunction0();
template BSScript::NativeFunction0<BGSScene, void>::~NativeFunction0();
template BSScript::NativeFunction0<BGSScene, bool>::~NativeFunction0();
template BSScript::NativeFunction1<BGSScene, void, bool>::~NativeFunction1();
template BSScript::NativeFunction1<BGSScene, bool, unsigned int>::~NativeFunction1();
template bool BSScript::NativeFunction0<BGSScene, TESQuest *>::StubHandler<TESQuest *, 0, BSScript::NativeFunction0<BGSScene, TESQuest *>::DummyStruct>::CallStub(BSScript::Variable &, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSScene, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSScene, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSScene, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<BGSScene, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSScene, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<BGSScene, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSScene, bool, unsigned int>::StubHandler<bool, unsigned int, 0, BSScript::NativeFunction1<BGSScene, bool, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSScene *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSScene * BSScript::TypeTraits<BGSScene *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSScene, TESQuest *>::HasStub() const;
template bool BSScript::NativeFunction0<BGSScene, void>::HasStub() const;
template bool BSScript::NativeFunction0<BGSScene, bool>::HasStub() const;
template bool BSScript::NativeFunction1<BGSScene, void, bool>::HasStub() const;
template bool BSScript::NativeFunction1<BGSScene, bool, unsigned int>::HasStub() const;
template bool BSScript::SelfTraits<BGSScene>::IsValid(BGSScene *&);
template bool BSScript::NativeFunction0<BGSScene, TESQuest *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSScene, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSScene, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSScene, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSScene, bool, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSScene *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSScene * BSScript::SelfTraits<BGSScene>::TypeToPointer(BGSScene *&);
