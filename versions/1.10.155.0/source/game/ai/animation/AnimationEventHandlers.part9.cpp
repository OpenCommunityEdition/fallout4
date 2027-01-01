#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <stdlib.h>
#include "Actor.h"
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140f6ff90
// GetEquipIndexFromPayload   animationeventhandlers.cpp:1251
namespace f4m_140f6ffa0 {
struct Object_140f6ffa0;
struct Object2_140f6ffa0;
struct Object3_140f6ffa0;

struct Object_140f6ffa0
{
    int m0; 
};

struct Object2_140f6ffa0
{
    int m0; 
};

struct Object3_140f6ffa0
{
    virtual void* unk0(int);
    int m8; 
};

struct StackObj20_140f6ffa0
{
    uint8_t pad0[0x8];
    Object3_140f6ffa0* m8; 
};


extern "C" void* BGSObjectInstance_ctor(void*, int, int);
extern "C" void* Actor_GetWeaponEquipIndex(void*, void*, void*);
extern "C" void* BSFixedString_QString(void*);
extern "C" int BSFixedString_QLength(void*, void*, void*);
extern "C" int (*imp_atoi)(void*);

void* GetEquipIndexFromPayload_f(Object2_140f6ffa0* apArg1, void* apArg2, void* apArg3)
{
    int tmp;
    StackObj20_140f6ffa0 tmp2;
    int tmp3;
    tmp = 0;
    int result = BSFixedString_QLength(apArg3, apArg2, apArg3);
    void* value6;
    int value7;
    if (result == 0)
    {
        BGSObjectInstance_ctor(&tmp2, 0, 0);
        value7 = 1;
        value6 = Actor_GetWeaponEquipIndex(apArg2, &tmp3, &tmp2);
    }
    else
    {
        void* result4 = BSFixedString_QString(apArg3);
        int result5 = imp_atoi(result4);
        tmp = result5;
        value6 = &tmp;
        value7 = 0;
    }
    apArg1->m0 = *(int*)value6;
    if ((value7 & 1) != 0 && tmp2.m8 != 0)
    {
        Object3_140f6ffa0* ref = tmp2.m8;
        if (_InterlockedDecrement((long*)&ref->m8) == 0)
        {
            ref->unk0(1);
        }
    }
    return apArg1;
}
}   // namespace f4m_140f6ffa0

// @f4 0x140f70040
// GetMeleeEquipIndexFromPayload   animationeventhandlers.cpp:1260
namespace f4m_140f70050 {
extern "C" __declspec(dllimport) int atoi(const char* str);

extern "C" int BGSEquipIndex_INVALID;

struct RefCounted_140f70050
{
    virtual void unk00(int flags) = 0;    
    long refCount;                          
};

struct Temporary_140f70050
{
    int unk00;                              
    int unk04;                              
    RefCounted_140f70050* object;           
};

struct Result_140f70050
{
    int value;                              
};

extern "C" int BSFixedString_QLength(const char* text);
extern "C" const char* BSFixedString_QString(const char* text);
extern "C" int* Actor_GetCurrentMeleeAttackEquipIndex(void* context, int* out);
extern "C" void BGSObjectInstance_ctor(Temporary_140f70050* object, int first, int second);
extern "C" int* Actor_GetWeaponEquipIndex(void* context, int* out, Temporary_140f70050* object);

Result_140f70050* GetMeleeEquipIndexFromPayload_f(Result_140f70050* result, void* context, const char* text)
{
    int flag = 0;
    int numeric = flag;
    int lookupOut;
    int parseOut;
    Temporary_140f70050 temp;
    int fallback;
    int* valuePtr;

    if (BSFixedString_QLength(text) == 0)
        valuePtr = Actor_GetCurrentMeleeAttackEquipIndex(context, &lookupOut);
    else {
        numeric = atoi(BSFixedString_QString(text));
        valuePtr = &numeric;
    }

    int current = *valuePtr;
    if (current != BGSEquipIndex_INVALID) {
        fallback = current;
        valuePtr = &fallback;
    } else {
        BGSObjectInstance_ctor(&temp, 0, 0);
        flag = 1;
        valuePtr = Actor_GetWeaponEquipIndex(context, &parseOut, &temp);
    }

    result->value = *valuePtr;

    if ((flag & 1) != 0 && temp.object != 0) {
        RefCounted_140f70050* object = temp.object;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }

    return result;
}
}   // namespace f4m_140f70050
