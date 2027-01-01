#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140f1e750
// TESActionData::CreateCopy   tesactiondata.cpp:58
namespace f4m_140f1e760 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString&);
    const char* text;
};
class ActionInput {
public:
    virtual ~ActionInput();
protected:
    void CopyTo(ActionInput&) const;
public:
    void* source;
    void* target;
    void* action;
    uint64_t priority;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString animationEvent;
    BSFixedString targetAnimationEvent;
    int result;
    TESIdleForm* animationSequence;
    TESIdleForm* targetAnimationSequence;
    uint32_t sequenceIndex;
    void CopyTo(ActionOutput* output) const {
        output->animationEvent = animationEvent;
        output->result = result;
        uint32_t index = sequenceIndex;
        TESIdleForm* sequence = animationSequence;
        output->animationSequence = sequence;
        output->sequenceIndex = index;
    }
};
class BGSActionData : public ActionInput, public ActionOutput {
protected:
    BGSActionData();
public:
    virtual BGSActionData* CreateCopy() const;
    uint32_t flags;
};
class TESActionData : public BGSActionData {
public:
    virtual BGSActionData* CreateCopy() const;
};
// src: PC_PDB_2019 0x140f1e760
BGSActionData* TESActionData::CreateCopy() const {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(TESActionData), 0, false);
    TESActionData* copy = memory ? new (memory) TESActionData : 0;
    ActionInput::CopyTo(*copy);
    ActionOutput::CopyTo(copy);
    return copy;
}
}   // namespace f4m_140f1e760
