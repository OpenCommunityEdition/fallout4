#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1427ac7d0
// BSScript::Internal::ScriptFunction::CreationParameters::CreationParameters   bsscriptinternalscriptfunction.cpp:31
namespace f4m_1427ac7e0 {
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

union QwordDword {
    QwordDword() { q = 0; d = 0; }
    void* q;
    uint32_t d;
};

struct Part_FUN_142793f90 {
    Part_FUN_142793f90();
    void* field00;
    void* field08;
};

struct Part_FUN_14278a040 {
    Part_FUN_14278a040();
    void* field00;
    void* field08;
};

struct Part_FUN_141b10d00 {
    Part_FUN_141b10d00();
    void* field00;
};

extern BSFixedString sUnknownC_f;

class Record_FUN_1427ac7e0 {
public:
    Record_FUN_1427ac7e0();
    CachedString_FUN_141b41ca0 name00;
    CachedString_FUN_141b41ca0 name08;
    CachedString_FUN_141b41ca0 name10;
    QwordDword field18;
    Part_FUN_142793f90 part20;
    uint8_t flag30;
    uint8_t flag31;
    uint8_t flag32;
    uint8_t flag33;
    uint32_t field34;
    void* field38;
    CachedString_FUN_141b41ca0 name40;
    Part_FUN_14278a040 part48;
    BSFixedString text58;
    void* field60;
    void* field68;
    uint32_t field70;
    uint32_t field74;
    Part_FUN_141b10d00 part78;
};

Record_FUN_1427ac7e0::Record_FUN_1427ac7e0()
    : flag30(0), text58(sUnknownC_f), field60(0), field68(0), field70(0)
{
}
}   // namespace f4m_1427ac7e0
