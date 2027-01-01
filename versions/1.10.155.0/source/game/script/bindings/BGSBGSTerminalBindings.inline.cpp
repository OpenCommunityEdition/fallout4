// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSTerminalBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgsterminal.h"

template BSScript::NativeFunction0<BGSTerminal, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSTerminal *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSTerminal, void>::~NativeFunction0();
template bool BSScript::NativeFunction0<BGSTerminal, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSTerminal, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSTerminal *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSTerminal * BSScript::TypeTraits<BGSTerminal *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSTerminal, void>::HasStub() const;
template bool BSScript::SelfTraits<BGSTerminal>::IsValid(BGSTerminal *&);
template bool BSScript::NativeFunction0<BGSTerminal, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSTerminal *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSTerminal * BSScript::SelfTraits<BGSTerminal>::TypeToPointer(BGSTerminal *&);
