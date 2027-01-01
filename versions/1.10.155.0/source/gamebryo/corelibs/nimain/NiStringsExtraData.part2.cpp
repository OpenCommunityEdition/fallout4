#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141bd4b00
// NiStringsExtraData::CreateClone   nistringsextradata.cpp:113
namespace f4m_141bd4b10 {
struct NiStringsExtraData;
void NiExtraData_ctor(NiStringsExtraData* data);

struct NiStringsExtraData {
    void** vtable;
    void* unk08;
    void* unk10;
    unsigned int stringCount;
    char** strings;

    NiStringsExtraData* NiStringsExtraData_CreateClone(void* cloneContext);
};

extern __declspec(thread) unsigned int etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142e1aa38;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void NiStringsExtraData_CopyMembers(NiStringsExtraData* original, NiStringsExtraData* clone, void* cloneContext);

struct AllocationScope {
    unsigned int previous;
    AllocationScope() : previous(etMemContextS) { etMemContextS = 0x3c; }
    ~AllocationScope() { etMemContextS = previous; }
};
NiStringsExtraData* NiStringsExtraData::NiStringsExtraData_CreateClone(void* cloneContext)
{
    AllocationScope scope;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    NiStringsExtraData* clone = static_cast<NiStringsExtraData*>(DAT_1438cc980.Allocate(sizeof(NiStringsExtraData), 0, false));
    if (clone) {
        NiExtraData_ctor(clone);
        clone->strings = 0;
        clone->vtable = &DAT_142e1aa38;
        clone->stringCount = 0;
    } else {
        clone = 0;
    }
    NiStringsExtraData_CopyMembers(this, clone, cloneContext);
    return clone;
}
}   // namespace f4m_141bd4b10
