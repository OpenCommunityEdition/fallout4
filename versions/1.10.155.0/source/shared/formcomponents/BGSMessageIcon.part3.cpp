#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140142610
// BGSMessageIcon::CopyComponent   bgsmessageicon.cpp:74
namespace f4m_140142620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern __declspec(thread) int etMemContextS;
extern unsigned char DAT_1436cdee8[];
extern unsigned char DAT_1436ced70[];
void* BSFixedString_op_shift_left(void*, void*);
void* BSFixedString_QString(void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void BGSMessageIcon_CopyComponent(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(RTDynamicCast(apArg2, 0, DAT_1436cdee8, DAT_1436ced70, 0));
    if (result != 0)
    {
        void* result2 = BSFixedString_QString(&result->m10);
        int value3 = etMemContextS;
        etMemContextS = 0x62;
        BSFixedString_op_shift_left(&apArg1->m10, result2);
        etMemContextS = value3;
    }
}
}   // namespace f4m_140142620
