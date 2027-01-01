#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "NiExtraData.h"
#include <new>
#include <typeinfo>
#include <intrin.h>

// @f4 0x1402f58c0
// BGSTypedKeywordValueArray<4>::~BGSTypedKeywordValueArray<4>   bgskeyword.h:377
namespace f4m_1402f58d0 {
struct MemoryManager;

struct HeapArray
{
    void* storage;
    uint32_t capacity;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
}

void BGSTypedKeywordValueArray_dtor(HeapArray* array)
{
    FreeStorage(array->storage);
    array->storage = 0;
    array->capacity = 0;
}
}   // namespace f4m_1402f58d0

// @f4 0x1402f5920
// BGSTypedKeywordValueArray<5>::~BGSTypedKeywordValueArray<5>   bgskeyword.h:377
namespace f4m_1402f5930 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_dtor_2(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f5930

// @f4 0x1402f6120
// BGSTypedKeywordValueArray<4>::Clear   bgskeyword.h:383
namespace f4m_1402f6130 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_Clear(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f6130

// @f4 0x1402f6180
// BGSTypedKeywordValueArray<5>::Clear   bgskeyword.h:383
namespace f4m_1402f6190 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_Clear_2(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f6190

// @f4 0x1402f63a0
// BGSTypedKeywordValueArray<4>::FindKeyword   bgskeyword.h:397
namespace f4m_1402f63b0 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint32_t b);

struct Cls_1402f63b0 {
    uint16_t* data;
    uint32_t unk08;
};

extern "C" uint32_t BGSTypedKeywordValueArray_FindKeyword_2(Cls_1402f63b0* self, void* target)
{
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = 0;
    if (self->unk08 > 0) {
        do {
            uint16_t v = self->data[i];
            void* r = BGSKeyword_GetTypedKeywordByIndex(4, v);
            if (r == target) {
                idx = i;
                i = self->unk08;
            }
            ++i;
        } while (i < self->unk08);
    }
    return idx;
}
}   // namespace f4m_1402f63b0

// @f4 0x1402f6800
// BGSTypedKeywordValueArray<4>::HasKeyword   bgskeyword.h:414
namespace f4m_1402f6810 {
struct TESForm;
TESForm* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

struct FormIDList {
    bool BGSTypedKeywordValueArray_HasKeyword_2(TESForm* form);

    uint16_t* ids;
    uint32_t count;
};

// Whether the form is one of the listed type-4 forms.
bool FormIDList::BGSTypedKeywordValueArray_HasKeyword_2(TESForm* form) {
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(4, ids[i]) == form) {
            index = i;
            i = count;
        }
    }
    return index != 0xffffffff;
}
}   // namespace f4m_1402f6810
