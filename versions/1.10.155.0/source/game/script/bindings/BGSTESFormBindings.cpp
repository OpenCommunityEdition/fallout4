#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESFormBindings.cpp"
namespace GameScript { namespace { int mem_Form_GetGoldValue(BSScript::IVirtualMachine *, unsigned int, TESForm *); }}
namespace GameScript { namespace { bool mem_Form_HasKeyword(BSScript::IVirtualMachine *, unsigned int, TESForm *, BGSKeyword *); }}
namespace GameScript { namespace { bool mem_Form_HasKeywordInFormList(BSScript::IVirtualMachine *, unsigned int, TESForm *, BGSListForm *); }}
namespace GameScript { namespace { void mem_Form_StartObjectProfiling(BSScript::IVirtualMachine *, unsigned int, TESForm *); }}
namespace GameScript { namespace { void mem_Form_StopObjectProfiling(BSScript::IVirtualMachine *, unsigned int, TESForm *); }}

namespace GameScript {

void BindTESFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESForm::uiTypeID, "Form");
}

void BindTESFormToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 184);

    BIND_INLINE_MEM_0(TESForm, Form, GetFormID, unsigned int, return apSelf->GetFormID());
    apVM->SetCallableFromTasklets("Form", "GetFormID", true);
    BIND_MEM(0, TESForm, Form, GetGoldValue, int);
    BIND_MEM(1, TESForm, Form, HasKeyword, bool, BGSKeyword *);
    apVM->SetCallableFromTasklets("Form", "HasKeyword", true);
    BIND_MEM(1, TESForm, Form, HasKeywordInFormList, bool, BGSListForm *);
    BIND_INLINE_MEM_0(TESForm, Form, PlayerKnows, bool, return apSelf->GetKnown());
    BIND_MEM(0, TESForm, Form, StartObjectProfiling, void);
    apVM->SetCallableFromTasklets("Form", "StartObjectProfiling", true);
    BIND_MEM(0, TESForm, Form, StopObjectProfiling, void);
    apVM->SetCallableFromTasklets("Form", "StopObjectProfiling", true);
}

}  // namespace GameScript
