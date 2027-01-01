#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x140c1db30
// PipboyLogData::PipboyLogData   pipboylogdata.cpp:99
namespace f4m_140c1db40 {
typedef uint64_t code_t(...);


extern uint64_t DAT_143784744;
extern uint64_t PTR_FUN_142d2ab08;
extern uint64_t PTR_FUN_142d2ab30;
uint64_t * PipboyDataGroup_ctor(void);

uint64_t * PipboyLogData_ctor(uint64_t *a1,uint64_t a2,uint64_t a3)
{
  PipboyDataGroup_ctor();
  *(0x14 + a1) = a3;
  *a1 = (uint64_t)(&PTR_FUN_142d2ab08);
  a1[0x13] = (uint64_t)(&PTR_FUN_142d2ab30);
  *(uint64_t *)((int64_t)a1 + 0xb4) = 0;
  a1[0x18] = (uint64_t)(&DAT_143784744);
  *(uint32_t *)((int64_t)a1 + 0xbc) = 0;
  a1[0x1a] = 0;
  return a1;
}
}   // namespace f4m_140c1db40

// @f4 0x140c1e5c0
// PipboyLogData::`scalar deleting destructor'
namespace f4m_140c1e5d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x37];
    void* m98; // +0x98
    uint8_t pada0[0x10];
    unsigned char mb0; // +0xb0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_142d2a260[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_dtor(void*);
void* BSTScatterTableBase_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyLogData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor(&apArg1->mb0, apArg2);
    apArg1->m98 = DAT_142d2a260;
    apArg1->m0 = DAT_142d2a038;
    DeleteCriticalSection(&apArg1->m60);
    BSTEventSource_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c1e5d0
