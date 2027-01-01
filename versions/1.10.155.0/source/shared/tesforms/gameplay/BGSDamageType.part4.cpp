#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1402d1720
// TESForm::InitItemTT<MagicItem,TESForm::DefaultFormIDResolver<MagicItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")
namespace f4m_1402d1730 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_MagicItem_DEFINED
#define F4_FORM_REFERENCE_MagicItem_DEFINED
class MagicItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<MagicItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<MagicItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402d1730
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")

// @f4 0x1402d1890
// TESForm::DefaultFormIDResolver<MagicItem>::operator()   tesform.h:1147
namespace f4m_1402d18a0 {
// src: RTTI
class MagicItem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a MagicItem.
MagicItem* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1402d18a0
