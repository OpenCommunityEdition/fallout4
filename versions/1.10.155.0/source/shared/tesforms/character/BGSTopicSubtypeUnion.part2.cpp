#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1405a1010
// BGSTopicSubtypeUnion::Load   bgstopicsubtypeunion.cpp:134
namespace f4m_1405a1020 {
struct LoadBuffer;

struct SerializedReference
{
    uint8_t kind;
    uint32_t id;
};

struct FormReference
{
    uint32_t kind;
    uint32_t id;

    void BGSTopicSubtypeUnion_Load(LoadBuffer* buffer);
};

void TESFile_GetChunkData(LoadBuffer* buffer, void* destination, uint32_t size);
void TESForm_AddCompileIndex(uint32_t* id, LoadBuffer* buffer);
uint32_t TESTopic_GetDialogueSubtypeFrom4CC(uint32_t id);

void FormReference::BGSTopicSubtypeUnion_Load(LoadBuffer* buffer)
{
    SerializedReference record = {};
    TESFile_GetChunkData(buffer, &record, sizeof(record));
    kind = record.kind;
    if (kind == 0)
    {
        id = record.id;
        if (id)
        {
            TESForm_AddCompileIndex(&id, buffer);
        }
    }
    else
    {
        id = TESTopic_GetDialogueSubtypeFrom4CC(record.id);
        if (id == 0x7d)
        {
            id = 0;
        }
    }
}
}   // namespace f4m_1405a1020

// @f4 0x1405a10f0
// BGSTopicSubtypeUnion::Compare   bgstopicsubtypeunion.cpp:114
namespace f4m_1405a1100 {
struct Referenced;

struct Handle {
    uint32_t kind;
    uint32_t id;
};

Referenced* TESForm_GetFormByNumericID(uint32_t id);

bool BGSTopicSubtypeUnion_Compare(const Handle* a, const Handle* b)
{
    uint32_t kind = a->kind;
    bool result = kind != b->kind;
    if (!result) {
        if (kind == 0) {
            Referenced* first = TESForm_GetFormByNumericID(a->id);
            Referenced* second = b->kind == 0 ? TESForm_GetFormByNumericID(b->id) : 0;
            result = first != second;
        } else {
            result = a->id != b->id;
        }
    }
    return result;
}
}   // namespace f4m_1405a1100
