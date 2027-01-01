#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1424e6db0
// MovementAgent::RegisterSaveType   movementagent.cpp:109
namespace f4m_1424e6dc0 {
extern int32_t DAT_146593fe4;
extern uint32_t DAT_1465945f8;
extern uint8_t DAT_1438a3fec[];
extern char DAT_146593fd8[];
extern void* DAT_146593fdc;
extern void* __restrict DAT_146593fe8;
extern void* __restrict DAT_1465945f0;
void* BSTScatterTableBase_SetAtImpl(void*, void*, void*) throw();
void* atexit_f(void (*)(), void*);
void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes();

void MovementAgent_RegisterSaveType(char apArg1, void* apArg2)
{
    if ((DAT_1465945f8 & 0x1) == 0)
    {
        DAT_146593fdc = 0;
        DAT_146593fe4 = 0;
        DAT_1465945f8 = DAT_1465945f8 | 1u;
        DAT_146593fe8 = DAT_1438a3fec;
        DAT_1465945f0 = 0;
        atexit_f(QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes, apArg2);
    }
    BSTScatterTableBase_SetAtImpl(DAT_146593fd8, &apArg1, apArg2);
}
}   // namespace f4m_1424e6dc0

// @f4 0x1424e6e20
// MovementAgent::GetTypeFromSaveType   movementagent.cpp:123
namespace f4m_1424e6e30 {
// src: PC_PDB_2019 0x1424e6e30
// MovementAgent::GetTypeFromSaveType

typedef class { public: void* pData; } BSFixedString;
typedef class {
public:
    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType);
} MovementAgent;

extern "C" {
extern unsigned int DAT_1465945f8;
extern unsigned __int64 DAT_146593fdc;
extern unsigned int DAT_146593fe4;
extern unsigned __int64 DAT_1465945f0;
extern void* DAT_146593fe8;
extern unsigned char DAT_1438a3fec;
extern void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes_2(void);
extern unsigned char DAT_146593fd8;
extern bool BSTScatterTableBase_GetAtImpl(void* self, unsigned char const& key, BSFixedString& out);
}

bool MovementAgent::GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType)
{
    if ((DAT_1465945f8 & 1) == 0) {
        DAT_146593fdc = 0;
        DAT_146593fe4 = 0;
        DAT_1465945f0 = 0;
        DAT_1465945f8 |= 1;
        DAT_146593fe8 = (void*)&DAT_1438a3fec;
        atexit(&QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes_2);
    }
    return BSTScatterTableBase_GetAtImpl((void*)&DAT_146593fd8, aucSaveType, arsAgentType);
}
}   // namespace f4m_1424e6e30

// @f4 0x1424e6e90
// `anonymous namespace'::QRegisteredAgentTypesMap   movementagent.cpp:98
namespace f4m_1424e6ea0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// QRegisteredAgentTypesMap_f: returns the static table, built on first use (its destructor registered to run at exit). The table is
// a private stand-in; fields that are only set are named by offset.

extern uint32_t DAT_1438a3fec;   // what the table's pointer starts at

struct StaticTable
{
    StaticTable() : unknown00c(0), unknown010(0), unknown014(0), unknown018(&DAT_1438a3fec), unknown620(0) {}
    ~StaticTable();

    uint8_t unknown000[0xc];
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t* unknown018;
    uint8_t unknown020[0x600];
    void* unknown620;
};

extern uint32_t DAT_1465945f8;         // guard bit of the table
extern StaticTable kRegisteredTypes_f;      // the table
void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes();                   // its destructor, run at exit
int atexit_f(void (*function)()); // atexit

StaticTable* QRegisteredAgentTypesMap_f()
{
    if ((DAT_1465945f8 & 1) == 0)
    {
        DAT_1465945f8 |= 1;
        new (&kRegisteredTypes_f) StaticTable;
        atexit_f(QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes);
    }
    return &kRegisteredTypes_f;
}
}   // namespace f4m_1424e6ea0

// @f4 0x142c02280
// ``anonymous namespace'::QRegisteredAgentTypesMap'::`2'::`dynamic atexit destructor for 'kRegisteredTypes''
namespace f4m_142c02290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146593fd8;
void BSTScatterTableBase_dtor(void *object);

void QRegisteredAgentTypesMap_2_destroy_kRegisteredTypes() { BSTScatterTableBase_dtor(&DAT_146593fd8); }
}   // namespace f4m_142c02290
