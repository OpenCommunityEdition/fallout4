// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSMusicTypeBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"

template BSScript::NativeFunction0<BGSMusicType, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSMusicType *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSMusicType, void>::~NativeFunction0();
template bool BSScript::NativeFunction0<BGSMusicType, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSMusicType, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSMusicType *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSMusicType * BSScript::TypeTraits<BGSMusicType *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSMusicType, void>::HasStub() const;
template bool BSScript::SelfTraits<BGSMusicType>::IsValid(BGSMusicType *&);
template bool BSScript::NativeFunction0<BGSMusicType, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSMusicType *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSMusicType * BSScript::SelfTraits<BGSMusicType>::TypeToPointer(BGSMusicType *&);
