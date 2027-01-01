// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFurnitureBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/objects/tesfurniture.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesform.h"
#endif

template bool BSScript::SelfTraits<TESFurniture>::IsValid(TESFurniture *&);
template TESFurniture * BSScript::SelfTraits<TESFurniture>::TypeToPointer(TESFurniture *&);

#ifdef BETAVERSION
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
#endif
