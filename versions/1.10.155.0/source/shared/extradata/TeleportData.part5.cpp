#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "BSTArray.h"

// @f4 0x1400e0b60
// TESForm::InitItemTT<TESObjectCELL,TESForm::DefaultFormIDResolver<TESObjectCELL> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")
namespace f4m_1400e0b60 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectCELL_DEFINED
#define F4_FORM_REFERENCE_TESObjectCELL_DEFINED
class TESObjectCELL : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESObjectCELL>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectCELL*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400e0b60
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")

// @f4 0x1400e0bf0
// TESForm::DefaultFormIDResolver<TESObjectCELL>::operator()   tesform.h:1147
namespace f4m_1400e0bf0 {
class TESObjectCELL : public TESForm {
public:
    virtual ~TESObjectCELL() {}
};

struct FormRequest {
    int formID;
};

TESForm* TESForm_GetFormByNumericID(int formID);

// TESForm_DefaultFormIDResolver_op_call: resolve a form by id and cast it to a cell.
TESObjectCELL* TESForm_DefaultFormIDResolver_op_call(void* unused, FormRequest* request) {
    TESForm* form = TESForm_GetFormByNumericID(request->formID);
    return dynamic_cast<TESObjectCELL*>(form);
}
}   // namespace f4m_1400e0bf0
