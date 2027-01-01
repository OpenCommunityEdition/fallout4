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

// @f4 0x1402f6ab0
// BGSTypedKeywordValue<4>::Load   bgskeyword.h:261
namespace f4m_1402f6ac0 {
class TESForm {
public:
    virtual void Unknown();
};

class BGSKeyword : public TESForm {
public:
    virtual void Unknown();
};

// The keyword slot table a form id is resolved through.
struct KeywordSlotArray {
    void** slots;
    uint32_t count;
};

void* TESForm_GetFile(KeywordSlotArray* array, int32_t index);
void TESForm_AddCompileIndex(uint32_t* id, void* entry);
void* TESForm_GetFormByNumericID(uint32_t formID);
uint16_t BGSKeyword_GetIndexForTypedKeyword(void* keyword, uint32_t mode);

// Resolves a form id to its keyword and stores the keyword's index in the slot array.  src: reasoned name
void LoadKeywordSlot(uint16_t* out, uint32_t formID, KeywordSlotArray* array)
{
    TESForm* form = (TESForm*)(uintptr_t)formID;      // the id is carried in the reference until it resolves
    uint32_t id = (uint32_t)(uintptr_t)form;
    if (id && array) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(array, -1));
        form = dynamic_cast<BGSKeyword*>((TESForm*)TESForm_GetFormByNumericID(id));
    }
    if (form)
        *out = BGSKeyword_GetIndexForTypedKeyword(form, 4);
}
}   // namespace f4m_1402f6ac0

// @f4 0x1402f6b30
// BGSTypedKeywordValue<5>::Load   bgskeyword.h:261
namespace f4m_1402f6b40 {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cdf48[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESForm_GetFile(__int64, int);
void TESForm_AddCompileIndex(__int64, __int64);
__int64 BGSKeyword_GetIndexForTypedKeyword(__int64, int);
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);

__int64 BGSTypedKeywordValue_Load_4(__int64 a0, int a1, __int64 a2)
{
    __int64 v1002;
    __int64 v1003;
    int v_lh1;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    unsigned int v1034;
    __int64 v1039;
    __int64 v1048;
    __int64 v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1064;
    __int64 v1065;
    v1002 = (unsigned int)((unsigned int)(a1));
    v1003 = (__int64)((__int64)(a0));
    v_lh1 = (int)((unsigned int)(v1002));
    if ((unsigned int)(a1) != (unsigned int)0) {
        if ((__int64)(a2) != (__int64)0) {
            v1004 = (unsigned int)((int)(-1));
            v1005 = (__int64)((__int64)(a2));
            v1010 = (__int64)TESForm_GetFile((__int64)(v1005), (int)((int)(v1004)));
            v1019 = (__int64)((__int64)&v_lh1);
            v1020 = (__int64)(v1010);
            TESForm_AddCompileIndex((__int64)(v1019), (__int64)(v1020));
            v1034 = (unsigned int)(v_lh1);
            v1039 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1034)));
            v1048 = (__int64)((__int64)DAT_1436cdf48);
            v1049 = (__int64)((__int64)DAT_1436cb140);
            v1050 = (unsigned int)((unsigned int)0);
            v1051 = (__int64)(v1039);
            v1002 = (__int64)RTDynamicCast((__int64)(v1051), (int)((int)(v1050)), (__int64)(v1049), (__int64)(v1048), (int)((int)0));
        }
    }
    if (v1002 != (__int64)0) {
        v1064 = (unsigned int)((int)5);
        v1065 = (__int64)(v1002);
        v1002 = (__int64)BGSKeyword_GetIndexForTypedKeyword((__int64)(v1065), (int)((int)(v1064)));
        *(unsigned short*)((char*)(v1003)) = (unsigned short)((unsigned short)(v1002));
    }
    return (__int64)(v1002);
}
}   // namespace f4m_1402f6b40
