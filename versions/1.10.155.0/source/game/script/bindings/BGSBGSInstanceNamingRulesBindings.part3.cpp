#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1412c7870
// GameScript::`anonymous namespace'::mem_InstanceNamingRules_MergeWith   bgsbgsinstancenamingrulesbindings.cpp:33
namespace f4m_1412c7880 {
// The base error-message constructor and destructor.  src: traced callee
extern "C" void BSScript_ICachedErrorMessage_ctor(void* pError);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* pError);
// The name half of the message block, constructed and destroyed in place.
// src: traced callee
extern "C" void* BSFixedString_ctor(void* pName);

// The concrete "const char*" error message vtable.  src: RTTI
extern "C" char DAT_142d8dce0[];
// "Cannot merge an InstanceNamingRules form with a None object".
// src: string in the executable
extern "C" char DAT_142d8dcf0[];

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The script error interface the message is delivered to.  src: reasoned name
struct TargetVtbl {
    void* unused[0x3c];
    void (*send)(void* self, void* pError, int32_t iId, int32_t iFlags);  // +0x1e0
};

// A cached error message: the vtable plus the text it reports.  src: reasoned name
struct ErrorObject {
    void* m_pVtable;       // +0x00
    const char* m_pText;   // +0x08
};

// The message object together with its compressed name.  src: reasoned name
struct ErrorBlock {
    ErrorObject error;     // +0x00
    char name[8];          // +0x10
};

// Merges another rule set into this one.  src: string ("Cannot merge an
// InstanceNamingRules form with a None object")
extern "C" void BGSInstanceNamingRules_MergeWith(void* pTarget, void* pSource);

// Merges the other rule set, or reports the None argument as an error.
// src: string ("Cannot merge an InstanceNamingRules form with a None object")
void GameScript_mem_InstanceNamingRules_MergeWith(void* self, uint32_t uiId, void* pTarget, void* pSource)
{
    if (pSource != NULL)
    {
        BGSInstanceNamingRules_MergeWith(pTarget, pSource);
    }
    else
    {
        ErrorBlock block;
        BSScript_ICachedErrorMessage_ctor(&block.error);
        block.error.m_pVtable = DAT_142d8dce0;
        block.error.m_pText = DAT_142d8dcf0;
        BSFixedString_ctor(block.name);

        (*(TargetVtbl**)self)->send(self, &block.error, uiId, 2);
        ((BSFixedString*)block.name)->~BSFixedString();
        BSScript_ICachedErrorMessage_dtor(&block.error);
    }
}
}   // namespace f4m_1412c7880
