#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1407ee290
// BGSStoryEventMember::BGSStoryEventMember   bgsstoryeventmember.cpp:18
namespace f4m_1407ee2a0 {
struct SourceBuffer;

// A handle to an attached source, initialised empty.
struct SourceAttachment
{
    void* data;
    int32_t state;

    SourceAttachment() : data(0), state(0) {}
};

void BSStringT_Set(SourceAttachment* attachment, SourceBuffer* source, int32_t flags);

// A tagged entry holding an id, a signed 16-bit code read from two bytes, and an attached source.
struct CodedEntry
{
    int32_t id;
    int32_t code;
    SourceAttachment attachment;

    CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
    CodedEntry* BGSStoryEventMember_ctor(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
};

CodedEntry::CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes)
    : id(entryId)
{
    code = (codeBytes[1] << 8) + codeBytes[0];
    BSStringT_Set(&attachment, source, 0);
}

CodedEntry* CodedEntry::BGSStoryEventMember_ctor(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes)
{
    this->CodedEntry::CodedEntry(entryId, source, codeBytes);
    return this;
}
}   // namespace f4m_1407ee2a0

// @f4 0x1407ee2e0
// BGSStoryEventMember::QName   bgsstoryeventmember.cpp:30
namespace f4m_1407ee2f0 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x8, or "".
struct FUN_1407ee2f0_Object
{
    const char* BGSStoryEventMember_QName() const;

    uint8_t     unk00[0x8];
    const char* name; // 0x8
};

const char* FUN_1407ee2f0_Object::BGSStoryEventMember_QName() const
{
    return name ? name : DAT_142c4bb83;
}
}   // namespace f4m_1407ee2f0

// @f4 0x1407ee300
// BGSStoryEventMember::ConvertStringIDToUniqueID   bgsstoryeventmember.h:47
namespace f4m_1407ee310 {
struct Object;

struct Object
{
	signed char u0;
	signed char u1;
};



unsigned int BGSStoryEventMember_ConvertStringIDToUniqueID(Object* apThis)
{

	return (apThis->u1 << 8) + apThis->u0;
}
}   // namespace f4m_1407ee310
