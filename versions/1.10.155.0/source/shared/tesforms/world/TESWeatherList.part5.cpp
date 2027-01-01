#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x14048fae0
// TESForm::InitItemTT<TESWeather,TESForm::DefaultFormIDResolver<TESWeather> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWeather_DEFINED")
namespace f4m_14048faf0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWeather_DEFINED
#define F4_FORM_REFERENCE_TESWeather_DEFINED
class TESWeather : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESWeather>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESWeather*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14048faf0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWeather_DEFINED")

// @f4 0x14048fb80
// TESForm::DefaultFormIDResolver<TESWeather>::operator()   tesform.h:1147
namespace f4m_14048fb90 {
// src: RTTI
class TESWeather : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESWeather.
TESWeather* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14048fb90
