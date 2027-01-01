#include "f4_common.h"
#include <math.h>

// @f4 0x14083a840
// DialogueCameraState::HandleEvent   dialoguecamerastate.cpp:1200
namespace f4m_14083a850 {
extern unsigned char QForward_2_destroy_ForwardStr[];
extern unsigned char QTogglePOV_2_destroy_TogglePOVStr[];
extern unsigned char DAT_14374d298[];
extern unsigned char DAT_1459da218[];
extern unsigned char DAT_145a59160[];
extern unsigned char DAT_145a59164[];
extern unsigned char DAT_145a591d0[];
extern unsigned char DAT_145a591d8[];
extern unsigned char DAT_145a59220[];
extern unsigned char DAT_145a59228[];
extern void* pPlayer;
extern unsigned char DAT_145b5b6d4[];
extern unsigned char NiPoint2_ZERO[];
void DialogueCameraState_UpdatePlayerInput(__int64);
__int64 UserEvents_QBack(__int64);
__int64 UserEvents_QStrafeLeft(__int64);
__int64 UserEvents_QStrafeRight(__int64);
void PlayerCharacter_StopDialogueCamera(void*, bool, bool);
void ThirdPersonState_HandleEvent(__int64, __int64);
void BSFixedString_ctor(__int64, const char*);

void DialogueCameraState_HandleEvent(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    __int64 v1009;
    __int64 v1023;
    __int64 v1037;
    __int64 v1038;
    __int64 v1043;
    __int64 v1052;
    float v1053;
    __int64 v1054;
    bool v1055;
    bool v1056;
    unsigned int v1072;
    unsigned int v1073;
    __int64 v1075;
    __int64 v1089;
    __int64 v1103;
    __int64 v1104;
    __int64 v1109;
    __int64 v1118;
    __int64 v1123;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1139;
    __int64 v1148;
    __int64 v1153;
    __int64 v1162;
    __int64 v1163;
    __int64 v1164;
    __int64 v1169;
    __int64 v1178;
    __int64 v1183;
    __int64 v1192;
    __int64 v1193;
    __int64 v1194;
    __int64 v1199;
    __int64 v1208;
    float v1209;
    float v1210;
    __int64 v1211;
    __int64 v1212;
    __int64 v1213;
    __int64 v1217;
    bool v1218;
    bool v1219;
    __int64 v1233;
    __int64 v1237;
    __int64 v1238;
    unsigned char t2;
    unsigned char t15;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 302) != (unsigned char)0) {
        v1006 = (unsigned int)((int)(*(int*)DAT_145a59228));
        t2 = (unsigned char)((unsigned char)(v1006) & (unsigned char)1);
        if (t2 == (unsigned char)0) {
            v1007 = (unsigned int)(v1006 | (unsigned int)1);
            v1009 = (__int64)((__int64)DAT_145a59220);
            *(int*)DAT_145a59228 = (int)(v1007);
            BSFixedString_ctor((__int64)(v1009), "TogglePOV");
            v1023 = (__int64)((__int64)QTogglePOV_2_destroy_TogglePOVStr);
            atexit((void (*)())v1023);
        }
        v1037 = (__int64)(*(__int64*)((char*)(v1004)));
        v1038 = (__int64)(v1004);
        v1043 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1037) + 16)))((__int64)(v1038));
        v1052 = (__int64)((__int64)(*(__int64*)DAT_145a59220));
        if ((__int64)*(__int64*)((char*)(v1043)) == v1052) {
            v1053 = (float)((float)0);
            if (!(v1053 != (float)*(float*)((char*)(v1004) + 56))) {
                if (!(v1053 > (float)*(float*)((char*)(v1004) + 60))) {
                    v1054 = (__int64)((__int64)(pPlayer));
                    v1055 = false;
                    v1056 = false;
                    *(unsigned char*)DAT_145a59160 = (unsigned char)((unsigned char)1);
                    PlayerCharacter_StopDialogueCamera((void*)(v1054), (bool)(v1055), (bool)(v1056));
                    *(unsigned char*)((char*)(v1005) + 302) = (unsigned char)((unsigned char)0);
                    return;
                }
            }
        }
    }
    if ((unsigned char)*(unsigned char*)((char*)(v1005) + 536) != (unsigned char)0) {
        v1072 = (unsigned int)((int)(*(int*)DAT_145a591d8));
        t15 = (unsigned char)((unsigned char)(v1072) & (unsigned char)1);
        if (t15 == (unsigned char)0) {
            v1073 = (unsigned int)(v1072 | (unsigned int)1);
            v1075 = (__int64)((__int64)DAT_145a591d0);
            *(int*)DAT_145a591d8 = (int)(v1073);
            BSFixedString_ctor((__int64)(v1075), "Forward");
            v1089 = (__int64)((__int64)QForward_2_destroy_ForwardStr);
            atexit((void (*)())v1089);
        }
        v1103 = (__int64)(*(__int64*)((char*)(v1004)));
        v1104 = (__int64)(v1004);
        v1109 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1103) + 16)))((__int64)(v1104));
        v1118 = (__int64)((__int64)(*(__int64*)DAT_145a591d0));
        if ((__int64)*(__int64*)((char*)(v1109)) != v1118) {
            v1123 = (__int64)UserEvents_QBack((__int64)(v1118));
            v1132 = (__int64)(*(__int64*)((char*)(v1004)));
            v1133 = (__int64)(v1004);
            v1134 = (__int64)(v1123);
            v1139 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1132) + 16)))((__int64)(v1133));
            v1148 = (__int64)(*(__int64*)((char*)(v1134)));
            if ((__int64)*(__int64*)((char*)(v1139)) != v1148) {
                v1153 = (__int64)UserEvents_QStrafeLeft((__int64)(v1148));
                v1162 = (__int64)(*(__int64*)((char*)(v1004)));
                v1163 = (__int64)(v1004);
                v1164 = (__int64)(v1153);
                v1169 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1162) + 16)))((__int64)(v1163));
                v1178 = (__int64)(*(__int64*)((char*)(v1164)));
                if ((__int64)*(__int64*)((char*)(v1169)) != v1178) {
                    v1183 = (__int64)UserEvents_QStrafeRight((__int64)(v1178));
                    v1192 = (__int64)(*(__int64*)((char*)(v1004)));
                    v1193 = (__int64)(v1004);
                    v1194 = (__int64)(v1183);
                    v1199 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1192) + 16)))((__int64)(v1193));
                    v1208 = (__int64)(*(__int64*)((char*)(v1194)));
                    if ((__int64)*(__int64*)((char*)(v1199)) != v1208) goto L14083aa0a;
                }
            }
        }
        v1209 = (float)((float)(*(float*)DAT_145b5b6d4));
        *(unsigned char*)DAT_145a59160 = (unsigned char)((unsigned char)1);
        v1210 = (float)(v1209 + (float)(*(float*)DAT_145a59164));
        *(float*)DAT_145a59164 = (float)(v1210);
        if (!(v1210 > (float)(*(float*)DAT_14374d298))) {
            v1211 = (__int64)((__int64)(*(__int64*)DAT_1459da218));
            v1212 = (__int64)((__int64)(*(__int64*)NiPoint2_ZERO));
            *(__int64*)((char*)(v1211) + 68) = (__int64)(v1212);
            v1213 = (__int64)(v1005);
            DialogueCameraState_UpdatePlayerInput((__int64)(v1213));
            return;
        }
        v1217 = (__int64)((__int64)(pPlayer));
        v1218 = false;
        v1219 = false;
        PlayerCharacter_StopDialogueCamera((void*)(v1217), (bool)(v1218), (bool)(v1219));
        v1233 = (__int64)(v1005);
        DialogueCameraState_UpdatePlayerInput((__int64)(v1233));
        return;
    }
    L14083aa0a:;
    v1237 = (__int64)(v1004);
    v1238 = (__int64)(v1005);
    ThirdPersonState_HandleEvent((__int64)(v1238), (__int64)(v1237));
    return;
}
}   // namespace f4m_14083a850

// @f4 0x14083aa20
// DialogueCameraState::HandleEvent   dialoguecamerastate.cpp:1226
namespace f4m_14083aa30 {
// src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    void StopDialogueCamera(bool abPlayerInput, bool abForce);
};

// src: PC_PDB_2019 (class name)
// A time stamp of the input system: two 32-bit halves.  Reasoned layout.
struct InputTimeStamp {
    uint32_t uiLow;
    uint32_t uiHigh;
};

class PlayerControls {
public:
    uint8_t unk00[0x44];
    InputTimeStamp kLastInputTime;
};

// src: PC_PDB_2019 (class name and the stick fields)
class ThumbstickEvent {
public:
    uint8_t unk00[0x30];
    int iID;
    uint8_t unk34[0x38 - 0x34];
    float fXValue;
    float fYValue;
    int ePrevDir;
    int eCurrDir;
};

// src: PC_PDB_2019 (class name)
class DialogueCameraState {
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t unk008[0xc0 - 0x08];
    float fRotX;
    float fRotY;
    uint8_t unk0C8[0x218 - 0xc8];
    bool bPlayerControlsReenabled;
};

extern PlayerControls* DAT_1459da218;     // PlayerControls::pinstanceS
extern PlayerCharacter* pPlayer;
extern bool DAT_145a59160;                // bPlayerInputThisFrame
extern float DAT_145a59164;               // fPlayerControlsTimer
extern float DAT_145a59168;               // fBlendOutRotationCurrentTime
extern InputTimeStamp NiPoint2_ZERO;      // current input time
extern float DAT_145b5b6d4;               // frame time
extern const float DEG_TO_RAD_f;         // DEG_TO_RAD
extern float DAT_14374d220;               // thumbstick threshold setting
extern float DAT_14374d298;               // move-stick timer setting
extern float DAT_14374d388;               // blend-out rotation time setting
extern float DAT_14374d268;               // max rotation setting (degrees)
extern float DAT_14374d2b0;               // look-stick timer setting

// Clamps a value into [fMin, fMax].
inline void ClampValue(float& fValue, float fMin, float fMax)
{
    if (fValue > fMax) {
        fValue = fMax;
    } else if (fValue < fMin) {
        fValue = fMin;
    }
}

// src: PC_PDB_2019 0x14083aa30
void DialogueCameraState::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (!apEvent || !bPlayerControlsReenabled) {
        return;
    }
    if (apEvent->iID == 11) {
        const float fThreshold = DAT_14374d220;
        DAT_145a59160 = true;
        DAT_1459da218->kLastInputTime = NiPoint2_ZERO;
        if (fabsf(apEvent->fXValue) > fThreshold || fabsf(apEvent->fYValue) > fThreshold) {
            DAT_145a59164 += DAT_145b5b6d4;
            if (DAT_145a59164 > DAT_14374d298) {
                pPlayer->StopDialogueCamera(false, false);
            }
        }
    } else if (apEvent->iID == 12) {
        DAT_145a59160 = true;
        DAT_145a59168 = DAT_14374d388;
        const float fMaxRotation = DEG_TO_RAD_f * DAT_14374d268;
        if (fabsf(fRotY) > fMaxRotation || fabsf(fRotX) > fMaxRotation) {
            ClampValue(fRotX, -fMaxRotation, fMaxRotation);
            ClampValue(fRotY, -fMaxRotation, fMaxRotation);
            DAT_145a59164 += DAT_145b5b6d4;
            if (DAT_145a59164 > DAT_14374d2b0) {
                pPlayer->StopDialogueCamera(!DAT_145a59160, false);
            }
        }
    }
}
}   // namespace f4m_14083aa30
