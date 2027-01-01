// The inline functions and templates of headers that the original's compiler wrote out for BGSEnchantmentItemBindings.cpp, because its code used them.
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
#include "shared/magic/enchantmentitem.h"

template BSScript::NativeFunction0<EnchantmentItem, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, EnchantmentItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<EnchantmentItem, bool>::~NativeFunction0();
template bool BSScript::NativeFunction0<EnchantmentItem, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<EnchantmentItem, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, EnchantmentItem *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template EnchantmentItem * BSScript::TypeTraits<EnchantmentItem *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<EnchantmentItem, bool>::HasStub() const;
template bool BSScript::SelfTraits<EnchantmentItem>::IsValid(EnchantmentItem *&);
template bool BSScript::NativeFunction0<EnchantmentItem, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<EnchantmentItem *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template EnchantmentItem * BSScript::SelfTraits<EnchantmentItem>::TypeToPointer(EnchantmentItem *&);
