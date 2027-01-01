#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140179830
// <lambda_5cd39af8b6137a47ab2fbe9913c3fbe6>::operator()   aiprocess.h:1380
namespace f4m_140179840 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5cd39af8_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140179840

// @f4 0x140179860
// <lambda_404f0cfdc6cc3046b5083ee0d8322055>::operator()   aiprocess.h:1395
namespace f4m_140179870 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_404f0cfd_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140179870

// @f4 0x140179bf0
// <lambda_1de65e9d479baa7fb22e197211bbedaf>::operator()   aiprocess.h:1441
namespace f4m_140179c00 {
class TESForm;
class FormEntryArray;

struct FormEntry140179c00 {
    TESForm* form;
};

struct FormTypeCollector140179c00 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add_2(FormEntryArray* output, const FormEntry140179c00* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140179c00(FormTypeCollector140179c00* collector, const FormEntry140179c00& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add_2(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140179c00

// @f4 0x140179c30
// <lambda_ae8c45bdbc3875876d87bb4a990c280b>::operator()   aiprocess.h:1453
namespace f4m_140179c40 {
void BSTArray_Add_3(void* apArg1);

int lambda_ae8c45bd_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140179c40

// @f4 0x140179c70
// <lambda_05e086ff93cb6cd4110b2101a3935dce>::operator()   aiprocess.h:1441
namespace f4m_140179c80 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_3(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_05e086ff_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_3(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140179c80

// @f4 0x1429ad6b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ad6c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ad6c0

// @f4 0x142b588f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b58900
