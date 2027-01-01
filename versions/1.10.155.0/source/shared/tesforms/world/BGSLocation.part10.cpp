#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include <atomic>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x140385fb0
// TESForm::InitItemTT<TESNPC,TESForm::DefaultFormIDResolver<TESNPC> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")
namespace f4m_140385fc0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESNPC_DEFINED
#define F4_FORM_REFERENCE_TESNPC_DEFINED
class TESNPC : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<TESNPC>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESNPC*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140385fc0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESNPC_DEFINED")

// @f4 0x140388920
// TESForm::DefaultFormIDResolver<TESNPC>::operator()   tesform.h:1147
namespace f4m_140388930 {
// src: RTTI
class TESNPC : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESNPC.
TESNPC* TESForm_DefaultFormIDResolver_op_call_2(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESNPC*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140388930
