#include "f4_common.h"


// @f4 0x1409b9dc0
// CombatTunnelPathController::ProcessEvent   combattunnelpath.cpp:178
namespace f4m_1409b9dd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual int s2(__int64);
    ~vc0() throw() {}
};

extern float DAT_142c4b1f4;
extern float DAT_143724860;
extern float AITimer_fTimer;
void BSTSmartPointer_op_assign(void*, void*);
unsigned int CombatPathMovementMessageEvent_GetClassType();

void CombatTunnelPathController_ProcessEvent(__int64 a0, __int64 a1)
{
    __int64 self = a0;
    BSTSmartPointer_op_assign((void*)(self + 0x20), (void*)(a1 + 8));
    __int64 spPath = *(__int64*)(self + 0x20);
    unsigned int index = 0;
    unsigned char found = 0;
    if (*(unsigned int*)(spPath + 0xa0) > index) {
        for (;;) {
            if (found) goto L_77;
            __int64 array = *(__int64*)(spPath + 0x90);
            uint64_t offset = (uint64_t)index * 9;
            __int64 elem = *(__int64*)(array + offset * 8 + 0x30);
            if (elem != 0) {
                int r = ((vc0*)elem)->s2(spPath);
                unsigned int c = CombatPathMovementMessageEvent_GetClassType();
                if (r == c) {
                    found = 1;
                    goto advance;
                }
            }
            found = 0;
        advance:
            spPath = *(__int64*)(self + 0x20);
            index++;
            if (index < *(unsigned int*)(spPath + 0xa0)) continue;
            break;
        }
    }
    if (!found) goto L_a7;
L_77:
    {
        float f = DAT_142c4b1f4;
        if (f < *(float*)(self + 0x3c)) goto end;
        if (f < *(float*)(self + 0x34)) goto end;
        float v1 = DAT_143724860;
        float v0 = AITimer_fTimer;
        *(float*)(self + 0x38) = v0;
        *(float*)(self + 0x3c) = v1;
        goto end;
    }
L_a7:
    *(int*)(self + 0x38) = -8388609;
    *(int*)(self + 0x3c) = -8388609;
end:
    ;
}
}   // namespace f4m_1409b9dd0

// @f4 0x1409bbb80
// AITimer::IsForced   aitimer.h:49
namespace f4m_1409bbb90 {
// src: reasoned name. The fields this function touches.
struct Record_1409bbb90 {
    char unk0[0x4];
    float value;  // 4
};

extern float DAT_142c4b1f4;  // the lower bound

// src: reasoned name. Whether the value lies between DAT_142c4b1f4 and 0.
bool AITimer_IsForced(const Record_1409bbb90* record)
{
    float value = record->value;
    if (value > DAT_142c4b1f4 && value < 0.0f) {
        return true;
    }
    return false;
}
}   // namespace f4m_1409bbb90
