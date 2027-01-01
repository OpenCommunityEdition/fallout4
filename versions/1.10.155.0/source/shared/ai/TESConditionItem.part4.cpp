#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14072bb50
// FUNCTION_DATA::~FUNCTION_DATA   tesconditionitem.cpp:143
namespace f4m_14072bb60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* ptr, int flags) throw();

struct BSFixedString
{
    ~BSFixedString() throw();
};

struct TESParameters
{
    static unsigned int GetParamCount(const struct FUNCTION_DATA& data) throw();
    static bool GetParamIsString(const struct FUNCTION_DATA& data, unsigned int index) throw();
};

struct FUNCTION_DATA
{
    uint16_t iFunction;
    char pad02[6];
    void* pParam[2];

    ~FUNCTION_DATA() throw();
};

// src: PC_PDB_2019 0x14072bb60
FUNCTION_DATA::~FUNCTION_DATA() throw()
{
    unsigned int count = TESParameters::GetParamCount(*this);
    if (count > 2)
        count = 2;
    unsigned int index = 0;
    if (count != 0) {
        void** param = pParam;
        do {
            if (*param && TESParameters::GetParamIsString(*this, index)) {
                BSFixedString* value = (BSFixedString*)*param;
                if (value) {
                    value->~BSFixedString();
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, value, 0);
                }
                *param = nullptr;
            }
            ++index;
            ++param;
        } while (index < count);
    }
}
}   // namespace f4m_14072bb60

// @f4 0x14072bd50
// TESConditionItem::~TESConditionItem   tesconditionitem.cpp:212
namespace f4m_14072bd60 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUNCTION_DATA_dtor(void*);

void TESConditionItem_dtor(Object* apArg1)
{
    FUNCTION_DATA_dtor(&apArg1->m18);
}
}   // namespace f4m_14072bd60

// @f4 0x14072c430
// TESConditionItem::GetComparisonValue   tesconditionitem.cpp:378
namespace f4m_14072c440 {
// src: PC_PDB_2019 0x14072c440
struct CONDITION_ITEM_DATA { float comparisonValue; uint8_t pad04[0x2C]; };
class TESConditionItem { public: TESConditionItem* pNext; CONDITION_ITEM_DATA Data; float GetComparisonValue() const; };

float TESConditionItem::GetComparisonValue() const {
    int f = *(signed char*)((char*)this + 0x30);
    unsigned int x = (unsigned int)f >> 2;
    if ((unsigned char)x & 1) {
        const float* value = *(const float**)&Data;
        if (value) return value[12];
        return 0.0f;
    }
    return Data.comparisonValue;
}
}   // namespace f4m_14072c440
