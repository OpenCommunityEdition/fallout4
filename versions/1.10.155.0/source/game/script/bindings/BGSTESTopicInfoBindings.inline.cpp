// The inline functions and templates of headers that the original's compiler wrote out for BGSTESTopicInfoBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopicinfo.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESQuest)(const TESQuest *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESQuest>;
void (*pBSScript_Internal_BindCObject_TESQuest)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESQuest *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESQuest>;
template bool BSScript::SelfTraits<TESTopicInfo>::IsValid(TESTopicInfo *&);
template TESTopicInfo * BSScript::SelfTraits<TESTopicInfo>::TypeToPointer(TESTopicInfo *&);
