#include "f4_common.h"
#include <typeinfo>
#include <stdint.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14004d750
// TESForm::InitItemTT<BGSMod::Attachment::Mod,TESForm::DefaultFormIDResolver<BGSMod::Attachment::Mod> >   tesform.h:1165
namespace f4m_14004d750 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
};
}
}

union FUN_14004d750_Slot {
    uint32_t formId;
    BGSMod::Attachment::Mod* mod;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

// Resolves a stored form id into a mod form, remapping the id through the owning file's compile index first.
bool TESForm_InitItemTT(FUN_14004d750_Slot* slot, uint32_t* resolvedId, TESForm* owner)
{
    uint32_t formId = slot->formId;
    *resolvedId = formId;
    if (formId && owner) {
        TESForm::AddCompileIndex(*resolvedId, owner->GetFile(-1));
        BGSMod::Attachment::Mod* mod = dynamic_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(*resolvedId));
        slot->mod = mod;
        return mod ? true : false;
    }
    return true;
}
}   // namespace f4m_14004d750

// @f4 0x14004dfe0
// TESForm::DefaultFormIDResolver<BGSMod::Attachment::Mod>::operator()   tesform.h:1147
namespace f4m_14004dfe0 {
class TESForm { public: virtual void f() {} };
namespace BGSMod { namespace Attachment { class Mod : public TESForm { public: virtual void g() {} }; } }
extern void* TESForm_GetFormByNumericID(uint32_t);
BGSMod::Attachment::Mod* TESForm_DefaultFormIDResolver_op_call(void* a, uint32_t* p)
{
    TESForm* obj = (TESForm*)TESForm_GetFormByNumericID(*p);
    return dynamic_cast<BGSMod::Attachment::Mod*>(obj);
}
}   // namespace f4m_14004dfe0
