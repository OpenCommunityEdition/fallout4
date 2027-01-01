#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>

// @f4 0x1413d4dd0
// GameScript::`anonymous namespace'::st_Math_acos   bgsmathbindings.cpp:24
namespace f4m_1413d4de0 {
extern unsigned char DAT_142c48f30[16];
extern float DAT_142c48d60;
extern unsigned char DAT_142d8dce0[16];
extern unsigned char DAT_142da0300[32];
extern float RAD_TO_DEG;

void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

struct CachedError {
    void* mVtable;
    void* mMsg;
};

struct FixedString {
    void* m0;
    void* m8;
};

float GameScript_st_Math_acos(void* apVM, unsigned int auiStackID, void* __formal, float arg1)
{
    if (fabsf(arg1) > DAT_142c48d60) {
        CachedError err;
        FixedString str;
        BSScript_ICachedErrorMessage_ctor(&err);
        err.mVtable = DAT_142d8dce0;
        err.mMsg = DAT_142da0300;
        BSFixedString_ctor(&str);
        void** vtbl = *(void***)apVM;
        ((void(__fastcall*)(void*, CachedError*, unsigned int, int))vtbl[60])(apVM, &err, auiStackID, 2);
        BSFixedString_dtor(&str);
        BSScript_ICachedErrorMessage_dtor(&err);
        return 0.0f;
    }
    return acosf(arg1) * RAD_TO_DEG;
}
}   // namespace f4m_1413d4de0

// @f4 0x1413d4e80
// GameScript::`anonymous namespace'::st_Math_asin   bgsmathbindings.cpp:39
namespace f4m_1413d4e90 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142d8dce0;
extern float RAD_TO_DEG;
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

float GameScript_st_Math_asin(int64_t *a1,uint32_t a2,uint64_t a3,float a4)
{
    float v1;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (fabs(a4) > 1.0f) {
        BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s28.f1 = "Argument for asin out of range. Must be between -1 and 1";
        BSFixedString_ctor(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s28.f0,a2,2);
        BSFixedString_dtor(s18);
        BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s28.f0);
        return 0.0f;
    }
    v1 = (float)asinf(a4);
    return v1 * RAD_TO_DEG;
}
}   // namespace f4m_1413d4e90

// @f4 0x1413d4f50
// GameScript::`anonymous namespace'::st_Math_Ceiling   bgsmathbindings.cpp:66
namespace f4m_1413d4f60 {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

// src: STRING "Ceiling" (native function of the script class Math)
int st_Math_Ceiling(BSScript::IVirtualMachine*, unsigned int, void*, float afValue)
{
    return static_cast<int>(ceilf(afValue));
}

}
}   // namespace f4m_1413d4f60

// @f4 0x1413d4f90
// GameScript::`anonymous namespace'::st_Math_cos   bgsmathbindings.cpp:78
namespace f4m_1413d4fa0 {
extern char DAT_142d8dce0;
extern float DEG_TO_RAD;
extern float DAT_142da069c;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

float GameScript_st_Math_cos(void* vm, uint32_t stackId, void* base, float afValue)
{
    afValue *= DEG_TO_RAD;
    if (fabsf(afValue) >= DAT_142da069c) {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = "Argument for cos out of range";
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 2);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
        return 0.0f;
    }
    return cosf(afValue);
}
}   // namespace f4m_1413d4fa0

// @f4 0x1413d5060
// GameScript::`anonymous namespace'::st_Math_Floor   bgsmathbindings.cpp:106
namespace f4m_1413d5070 {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

// src: STRING "Floor" (native function of the script class Math)
int st_Math_Floor(BSScript::IVirtualMachine*, unsigned int, void*, float afValue)
{
    return static_cast<int>(floorf(afValue));
}

}
}   // namespace f4m_1413d5070

// @f4 0x1413d50a0
// GameScript::`anonymous namespace'::st_Math_pow   bgsmathbindings.cpp:119
namespace f4m_1413d50b0 {
extern float DAT_142c4caf0;
extern unsigned char DAT_142c48f30[];

void BSScript_IVirtualMachine_PostErrorToLogger(void*, void*, int, int);

float GameScript_st_Math_pow(void* apArg1, int apArg2, void* apArg3, float apArg4, float apArg5)
{
    float result = 0.0f;
    float exponent = apArg5;
    float magnitude = apArg4 < 0.0f ? -apArg4 : apArg4;
    if (magnitude < DAT_142c4caf0 && exponent < 0.0f)
    {
        BSScript_IVirtualMachine_PostErrorToLogger(apArg1, "Cannot raise 0 to a negative power", apArg2, 2);
    }
    else
    {
        result = powf(apArg4, exponent);
    }
    return result;
}
}   // namespace f4m_1413d50b0

// @f4 0x1413d5130
// GameScript::`anonymous namespace'::st_Math_sin   bgsmathbindings.cpp:146
namespace f4m_1413d5140 {
extern char DAT_142d8dce0;
extern float DEG_TO_RAD;
extern float DAT_142da069c;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

float GameScript_st_Math_sin(void* vm, uint32_t stackId, void* base, float afValue)
{
    afValue *= DEG_TO_RAD;
    if (fabsf(afValue) >= DAT_142da069c) {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = "Argument for cos out of range";
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 2);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
        return 0.0f;
    }
    return sinf(afValue);
}
}   // namespace f4m_1413d5140

// @f4 0x1413d51e0
// GameScript::`anonymous namespace'::st_Math_tan   bgsmathbindings.cpp:162
namespace f4m_1413d51f0 {
extern char DAT_142d8dce0;
extern float DEG_TO_RAD;
extern float DAT_142da069c;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

float GameScript_st_Math_tan(void* vm, uint32_t stackId, void* base, float afValue)
{
    afValue *= DEG_TO_RAD;
    if (fabsf(afValue) >= DAT_142da069c) {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = "Argument for cos out of range";
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 2);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
        return 0.0f;
    }
    return tanf(afValue);
}
}   // namespace f4m_1413d51f0

// @f4 0x1413d5db0
// `GameScript::BindMathToScript'::`2'::st_Math_abs::Math_abs   bgsmathbindings.cpp:179
namespace f4m_1413d5dc0 {
float f_2_st_Math_abs_Math_abs(void*, void*, void*, float value)
{
    return fabsf(value);
}
}   // namespace f4m_1413d5dc0

// @f4 0x1413d5dd0
// `GameScript::BindMathToScript'::`3'::st_Math_sqrt::Math_sqrt   bgsmathbindings.cpp:190
namespace f4m_1413d5de0 {
float f_3_st_Math_sqrt_Math_sqrt(void*, void*, void*, float value)
{
    return sqrtf(value);
}
}   // namespace f4m_1413d5de0
