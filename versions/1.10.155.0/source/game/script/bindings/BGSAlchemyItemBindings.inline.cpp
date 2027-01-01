// The inline functions and templates of headers that the original's compiler wrote out for BGSAlchemyItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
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
#include "shared/magic/alchemyitem.h"

template BSScript::NativeFunction0<AlchemyItem, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, AlchemyItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<AlchemyItem, bool>::~NativeFunction0();
template bool BSScript::NativeFunction0<AlchemyItem, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<AlchemyItem, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, AlchemyItem *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template AlchemyItem * BSScript::TypeTraits<AlchemyItem *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<AlchemyItem, bool>::HasStub() const;
template bool BSScript::SelfTraits<AlchemyItem>::IsValid(AlchemyItem *&);
template bool BSScript::NativeFunction0<AlchemyItem, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<AlchemyItem *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template AlchemyItem * BSScript::SelfTraits<AlchemyItem>::TypeToPointer(AlchemyItem *&);
