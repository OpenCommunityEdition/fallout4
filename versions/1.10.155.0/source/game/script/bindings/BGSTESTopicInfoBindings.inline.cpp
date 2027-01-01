// The inline functions and templates of headers that the original's compiler wrote out for BGSTESTopicInfoBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopicinfo.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESQuest)(const TESQuest *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESQuest>;
void (*pBSScript_Internal_BindCObject_TESQuest)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESQuest *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESQuest>;
template BSScript::NativeFunction0<TESTopicInfo, TESQuest *>::NativeFunction0(char const *, char const *, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, TESTopicInfo *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESTopicInfo, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESTopicInfo *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESTopicInfo, TESQuest *>::~NativeFunction0();
template BSScript::NativeFunction0<TESTopicInfo, bool>::~NativeFunction0();
template bool BSScript::NativeFunction0<TESTopicInfo, TESQuest *>::StubHandler<TESQuest *, 0, BSScript::NativeFunction0<TESTopicInfo, TESQuest *>::DummyStruct>::CallStub(BSScript::Variable &, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, TESTopicInfo *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESTopicInfo, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<TESTopicInfo, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESTopicInfo *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESTopicInfo * BSScript::TypeTraits<TESTopicInfo *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESTopicInfo, TESQuest *>::HasStub() const;
template bool BSScript::NativeFunction0<TESTopicInfo, bool>::HasStub() const;
template bool BSScript::SelfTraits<TESTopicInfo>::IsValid(TESTopicInfo *&);
template bool BSScript::NativeFunction0<TESTopicInfo, TESQuest *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESTopicInfo, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESTopicInfo *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESTopicInfo * BSScript::SelfTraits<TESTopicInfo>::TypeToPointer(TESTopicInfo *&);
