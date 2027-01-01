// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptInventoryObj.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) RefrOrInventoryObj; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
template bool BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Object const *) const;
template void BSScript::TypeTraits<TESForm const *>::BindCObject(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESForm const *, BSScript::IVirtualMachine &);
template void BSScript::TypeTraits<TESObjectREFR const *>::BindCObject(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR const *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESForm const *>::CreateVarFromValue(TESForm const *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESObjectREFR const *>::CreateVarFromValue(TESObjectREFR const *, BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESForm *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESObjectREFR *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESForm const *>::QTypeInfo(BSScript::IVirtualMachine &);
template struct Emit<BSScript::TypeInfo (*)(BSScript::IVirtualMachine &), &BSScript::TypeTraits<GameScript::FormOrInventoryObj>::QTypeInfo>;
template struct Emit<BSScript::TypeInfo (*)(BSScript::IVirtualMachine &), &BSScript::TypeTraits<GameScript::RefrOrInventoryObj>::QTypeInfo>;
