#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1402ea460
// BGSTypedKeywordValue<9>::Load   bgskeyword.h:261
namespace f4m_1402ea470 {
// BGSTypedKeywordValue_Load: resolves a keyword form ID read from a file (adjusted for the file) and stores
// the keyword's type-9 index in this record. The raw ID doubles as the keyword pointer until it is
// resolved (the original keeps both in one form-or-ID slot).

class BGSKeyword : public TESForm
{
};

class TESFile;

void* TESForm_GetFile(TESFile* a_file, int a_index);
void TESForm_AddCompileIndex(uint32_t* a_formID, void* a_fileInfo);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);
uint16_t BGSKeyword_GetIndexForTypedKeyword(BGSKeyword* a_keyword, uint32_t a_type);

struct KeywordIndexRecord
{
    void BGSTypedKeywordValue_Load(uint32_t a_formID, TESFile* a_file);

    uint16_t index;
};

void KeywordIndexRecord::BGSTypedKeywordValue_Load(uint32_t a_formID, TESFile* a_file)
{
    BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uint64_t>(a_formID));
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uint64_t>(keyword));
    if (formID && a_file) {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(a_file, -1));
        keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(formID));
    }
    if (keyword) {
        index = BGSKeyword_GetIndexForTypedKeyword(keyword, 9);
    }
}
}   // namespace f4m_1402ea470
