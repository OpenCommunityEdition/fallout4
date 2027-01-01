#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "TESForm.h"
#include "Setting.h"
#include <emmintrin.h>

// @f4 0x140d1d840
// Calendar::Update   calendar.cpp:178
namespace f4m_140d1d850 {
class BSTEventSource_140d1e620;
class BSTEventSource_140d1e6f0;
class Calendar;
BSTEventSource_140d1e620 * GetEventSource_140d1e620();
BSTEventSource_140d1e6f0 * GetEventSource_140d1e6f0();
class Calendar {
public:
    void Update(float afSeconds);
};

uint16_t Date_GetDaysInMonth(int);

void BSTEventSource_Notify(uint8_t *, uint8_t *);
void BSTEventSource_Notify_2(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140d1d850
void Calendar::Update(float afSeconds)
{
    uint8_t *self = (uint8_t *)this;
    float v1;
    uint16_t v2;
    uint8_t *this_00;
    uint8_t *this_01;
    float v3;
    float v4;
    float v5;
    uint32_t home_10;

    v3 = afSeconds * *(float *)(*(int64_t *)(self + 0x30) + 0x30) * 0.00027777778f + *(float *)(*(int64_t *)(self + 0x20) + 0x30);
    if (v3 > 24.0f) {
        v4 = *(float *)(*(int64_t *)(self + 0x18) + 0x30);
        v5 = *(float *)(*(int64_t *)(self + 0x10) + 0x30);
        v1 = *(float *)(*(int64_t *)(self + 8) + 0x30);
        v2 = Date_GetDaysInMonth((int)(char)(int)v5);
        do {
            v3 = v3 + -24.0f;
            v4 = v4 + 1.0f;
        } while (24.0f < v3);
        if (v4 > (float)v2) {
            v5 = v5 + 1.0f;
            v4 = v4 - (float)v2;
            if (v5 >= 13.0f) {
                v5 = v5 + -12.0f;
                *(float *)(*(int64_t *)(self + 8) + 0x30) = v1 + 1.0f;
            }
            *(float *)(*(int64_t *)(self + 0x10) + 0x30) = v5;
        }
        home_10 = 1;
        *(float *)(*(int64_t *)(self + 0x18) + 0x30) = v4;
        *(int *)(self + 0x38) = *(int *)(self + 0x38) + 1;
        this_00 = ((uint8_t *)(GetEventSource_140d1e620()));
        BSTEventSource_Notify((uint8_t *)this_00,(uint8_t *)&home_10);
        *(float *)(self + 0x3c) = *(float *)(self + 0x3c) + 1.0f;
    }
    *(float *)(*(int64_t *)(self + 0x28) + 0x30) = v3 * 0.041666668f + *(float *)(self + 0x3c);
    *(float *)(*(int64_t *)(self + 0x20) + 0x30) = v3;
    this_01 = ((uint8_t *)(GetEventSource_140d1e6f0()));
    BSTEventSource_Notify_2((uint8_t *)this_01,(uint8_t *)&home_10);
    return;
}
}   // namespace f4m_140d1d850

// @f4 0x140d1e7b0
// `anonymous namespace'::FindTimeSpanForHour   calendar.cpp:440
namespace f4m_140d1e7c0 {
extern __int64 DAT_1436da918;
extern unsigned char DAT_1436da920[];
extern __int64 DAT_1436da950;

int FindTimeSpanForHour_f(float x, __int64 unused, int value)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int result;
    unsigned int index;
    __int64 cursor;
    float f;
    float f2;
    ptr = DAT_1436da950;
    ptr2 = DAT_1436da918;
    result = value | (unsigned int)-1;
    index = 0;
    cursor = (__int64)DAT_1436da920;
    again:
    if (result == -1) {
        if ((int)index >= 0) {
            f = (float)0;
            f2 = (float)0;
            if ((int)index < 7) {
                f = *(float*)((char*)*(__int64*)((char*)cursor - 8) + 8);
                f2 = *(float*)((char*)*(__int64*)cursor + 8);
                goto done;
            }
            if (index == 8) {
                f = *(float*)((char*)ptr2 + 8);
                f2 = *(float*)((char*)ptr + 8);
                goto done;
            }
            if (index != 9) goto done2;
            f = *(float*)((char*)ptr + 8);
            f2 = *(float*)((char*)ptr2 + 8);
            done:
            if (!(f2 <= f)) {
                if (x < f) goto done4;
                if (x < f2) goto done3;
                goto done4;
            }
            done2:
            if (!(x >= f)) {
                if (x >= f2) goto done4;
            }
            done3:
            result = index;
        }
        done4:
        ++index;
        cursor += 24;
        if ((int)index < 7) goto again;
    }
    return result;
}
}   // namespace f4m_140d1e7c0
