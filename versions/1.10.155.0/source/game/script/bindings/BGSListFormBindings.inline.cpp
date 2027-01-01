// The inline functions and templates of headers that the original's compiler wrote out for BGSListFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgslistform.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
template bool BSScript::SelfTraits<BGSListForm>::IsValid(BGSListForm *&);
template BGSListForm * BSScript::SelfTraits<BGSListForm>::TypeToPointer(BGSListForm *&);
