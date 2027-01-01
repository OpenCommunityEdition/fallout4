#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgslistform.h"

namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSListFormBindings.cpp"
namespace GameScript { namespace { unsigned int mem_FormList_GetSize(BSScript::IVirtualMachine *, unsigned int, BGSListForm *); }}

namespace GameScript {

void BindListFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSListForm::uiTypeID, "FormList");
}

}  // namespace GameScript

namespace GameScript { namespace {

int mem_FormList_Find(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSListForm *apSelf, TESForm *arg1) {
    if (arg1)
        return apSelf->GetItemIndex(arg1);
    LogFormError(apSelf, "Cannot find a None form", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return -1;
}

}}  // namespace GameScript

namespace GameScript {

void BindListFormToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 59);

    BIND_INLINE_MEM_1(BGSListForm, FormList, AddForm, void, TESForm *, apSelf->AddScriptAddedForm(arg1));
    BIND_MEM(1, BGSListForm, FormList, Find, int, TESForm *);
    BIND_INLINE_MEM_1(BGSListForm, FormList, GetAt, TESForm *, unsigned int, return apSelf->GetItemAtIndex(arg1));
    BIND_MEM(0, BGSListForm, FormList, GetSize, unsigned int);
    BIND_INLINE_MEM_1(BGSListForm, FormList, HasForm, bool, TESForm *, return apSelf->ContainsItem(arg1));
    BIND_INLINE_MEM_1(BGSListForm, FormList, RemoveAddedForm, void, TESForm *, apSelf->RemoveScriptAddedForm(arg1));
    BIND_INLINE_MEM_0(BGSListForm, FormList, Revert, void, apSelf->RemoveAllScriptAddedForms());
}

}  // namespace GameScript
