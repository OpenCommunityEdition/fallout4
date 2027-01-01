#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1405a0e60
// BGSTopicSubtypeUnion::GetTopicInfo   bgstopicsubtypeunion.cpp:196
namespace f4m_1405a0e70 {
// addr: 0x1405a0e70
// src: Fallout 4 0x1405a0e70

struct TESForm_1405a0e70;
struct TESObjectREFR_1405a0e70;
struct TESTopic_1405a0e70;
struct TESTopicInfo_1405a0e70;
struct BGSDialogueBranch_1405a0e70;
struct BGSKeyword_1405a0e70;
struct BGSStoryTeller_1405a0e70;
struct DialogueItem_1405a0e70;

struct SubtypeData_1405a0e70
{
    int type;
    int pad[9];
};

struct BGSTopicSubtypeUnion_1405a0e70
{
    int eMode;
    union
    {
        int eGeneralTopicSubtype;
        unsigned int uiSpecificTopicID;
    };
};

extern SubtypeData_1405a0e70 DAT_143716438[];
extern BGSStoryTeller_1405a0e70* DAT_1458d0778;

TESForm_1405a0e70* TESForm_GetFormByNumericID(unsigned int id);
TESTopicInfo_1405a0e70* TESTopic_GetMatchingInfo(
    const TESTopic_1405a0e70* topic,
    bool& dispositionFailure,
    TESObjectREFR_1405a0e70* speaker,
    TESObjectREFR_1405a0e70* talkTarget,
    bool flag,
    TESTopic_1405a0e70* p5,
    BSSimpleList<DialogueItem_1405a0e70*>* p6,
    TESTopicInfo_1405a0e70* p7);
TESTopicInfo_1405a0e70* BGSStoryTeller_GetRunningQuestTopicInfo(
    BGSStoryTeller_1405a0e70* storyTeller,
    int type,
    int subtype,
    TESObjectREFR_1405a0e70* speaker,
    TESObjectREFR_1405a0e70* talkTarget,
    TESTopic_1405a0e70* topic,
    BGSDialogueBranch_1405a0e70* branch,
    BGSKeyword_1405a0e70* keyword);

TESTopicInfo_1405a0e70* BGSTopicSubtypeUnion_GetTopicInfo(
    const BGSTopicSubtypeUnion_1405a0e70* self,
    TESObjectREFR_1405a0e70* apSpeaker,
    TESObjectREFR_1405a0e70* apTalkTarget,
    bool& arbDispositionFailureOut)
{
    TESTopicInfo_1405a0e70* result = nullptr;
    arbDispositionFailureOut = false;

    if (self->eMode == 0)
    {
        TESTopic_1405a0e70* topic = (TESTopic_1405a0e70*)TESForm_GetFormByNumericID(self->uiSpecificTopicID);
        if (topic)
        {
            result = TESTopic_GetMatchingInfo(topic, arbDispositionFailureOut, apSpeaker, apTalkTarget, false, nullptr, nullptr, nullptr);
        }
    }
    else
    {
        int subtype = self->eGeneralTopicSubtype;
        int type = (subtype < 0x7d) ? DAT_143716438[subtype].type : 8;
        result = BGSStoryTeller_GetRunningQuestTopicInfo(DAT_1458d0778, type, subtype, apSpeaker, apTalkTarget, nullptr, nullptr, nullptr);
    }

    return result;
}
}   // namespace f4m_1405a0e70

// @f4 0x1405a0f70
// BGSTopicSubtypeUnion::GetDescription   bgstopicsubtypeunion.cpp:170
namespace f4m_1405a0f80 {
class BSString;
int FormatBSString(BSString* out, const char* format, ...);

struct Entry_1405a0f80
{
    const char* name;
    char pad[0x20];
};

struct Named_1405a0f80
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

extern const char DAT_142c57b00[];
extern Entry_1405a0f80 pTopicSubtypeData[];

Named_1405a0f80* TESForm_GetFormByNumericID(uint32_t id);

struct Reference_1405a0f80
{
    int kind;
    int index;

    int BGSTopicSubtypeUnion_GetDescription(BSString* out);
};

int Reference_1405a0f80::BGSTopicSubtypeUnion_GetDescription(BSString* out)
{
    if (kind == 0) {
        Named_1405a0f80* object = TESForm_GetFormByNumericID(index);
        const char* name = object ? object->GetName() : "NONE";
        return FormatBSString(out, DAT_142c57b00, name);
    }
    return FormatBSString(out, "(%s)", pTopicSubtypeData[index].name);
}
}   // namespace f4m_1405a0f80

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

// @f4 0x1405a1090
// BGSTopicSubtypeUnion::Copy   bgstopicsubtypeunion.cpp:104
namespace f4m_1405a10a0 {
struct InputData
{
    uint32_t kind;
    uint32_t value;
};

struct OutputData
{
    uint32_t status;
    uint32_t value;
};

struct LookupResult
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

extern LookupResult* TESForm_GetFormByNumericID(uint32_t value);

void BGSTopicSubtypeUnion_Copy(OutputData* output, const InputData* input)
{
    uint32_t kind = input->kind;
    if (kind == 0)
    {
        LookupResult* found = TESForm_GetFormByNumericID(input->value);
        output->status = 0;
        uint32_t resultValue = 0;
        if (found)
            resultValue = found->unknown014;
        output->value = resultValue;
        return;
    }
    uint32_t resultValue;
    if (kind == 1)
        resultValue = input->value;
    else
        resultValue = 0x7d;
    output->status = 1;
    output->value = resultValue;
}
}   // namespace f4m_1405a10a0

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
