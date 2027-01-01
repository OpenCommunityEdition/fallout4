// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSLocAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/world/bgslocation.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSLocation)(const BGSLocation *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSLocation>;
void (*pBSScript_Internal_BindCObject_BGSLocation)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSLocation *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSLocation>;
template bool BSScript::SelfTraits<BGSLocAlias>::IsValid(BGSLocAlias *&);
template BGSLocAlias * BSScript::SelfTraits<BGSLocAlias>::TypeToPointer(BGSLocAlias *&);
