#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140844f80
// `anonymous namespace'::GetPlayerAimVec   aimmodelplayercomponent.cpp:53
namespace f4m_140844f90 {
struct __declspec(align(16)) NiPoint3A {
    __m128 v;
};

struct __declspec(align(16)) NiMatrix3 {
    NiPoint3A entry[3];
};

struct __declspec(align(16)) NiNode {
    void** m_vtable;
    long m_uiRefCount;
    uint8_t m_pad0[0x74];
    NiPoint3A m_rot;
};

struct NiPointerNode {
    NiNode* m_pObject;
    NiPointerNode() : m_pObject(0) {}
    ~NiPointerNode() {
        NiNode* p = m_pObject;
        if (p != 0) {
            long count = _InterlockedDecrement(&p->m_uiRefCount);
            if (count == 0) {
                typedef void (__stdcall *DeleteThisFn)(NiNode*);
                ((DeleteThisFn*)p->m_vtable)[1](p);
            }
        }
    }
};

extern void* DAT_1458ceb28;
extern void* pPlayer;

struct PlayerCharacter141244a60;

extern "C" bool TESCamera_GetCameraRoot(void* camera, NiPointerNode& root);
extern "C" float Actor_GetLooking(PlayerCharacter141244a60* player);
extern "C" void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* mat, float x, float y, float z);

void GetPlayerAimVec_f(NiPoint3A& arAimVec)
{
    NiPointerNode spcamRoot;
    TESCamera_GetCameraRoot(DAT_1458ceb28, spcamRoot);
    if (spcamRoot.m_pObject != 0) {
        arAimVec.v = spcamRoot.m_pObject->m_rot.v;
    } else {
        PlayerCharacter141244a60* player = (PlayerCharacter141244a60*)pPlayer;
        NiMatrix3 aimRot;
        NiMatrix3_FromEulerAnglesZXY(&aimRot,
                      ((float (__stdcall*)(void*))(*(void***)player)[0xc7])(player),
                      Actor_GetLooking(player),
                      0.0f);
        arAimVec.v = aimRot.entry[1].v;
    }
}
}   // namespace f4m_140844f90

// @f4 0x142bc4bc0
// `dynamic atexit destructor for 'fAimModelPlayerSnapCapsuleRadius''
namespace f4m_142bc4bd0 {
// src: PC_PDB_2019 0x142a70bc0: fAimModelPlayerSnapCapsuleRadius. One definition, two functions: its dynamic initializer 0x142a70bc0 and its atexit
// destructor 0x142bc4bd0.
SettingT<INISettingCollection> fAimModelPlayerSnapCapsuleRadius("fAimModelPlayerSnapCapsuleRadius:Combat", 85.0f);
}   // namespace f4m_142bc4bd0

// @f4 0x142bc4c00
// `dynamic atexit destructor for 'fAimModelPlayerSnapHeightPercent''
namespace f4m_142bc4c10 {
// src: PC_PDB_2019 0x142a70c30: fAimModelPlayerSnapHeightPercent. One definition, two functions: its dynamic initializer 0x142a70c30 and its atexit
// destructor 0x142bc4c10.
SettingT<INISettingCollection> fAimModelPlayerSnapHeightPercent("fAimModelPlayerSnapHeightPercent:Combat", 0.7f);
}   // namespace f4m_142bc4c10

// @f4 0x142bc4c40
// `dynamic atexit destructor for 'fAimModelPlayerSnapMaxDist''
namespace f4m_142bc4c50 {
// src: PC_PDB_2019 0x142a70ca0: fAimModelPlayerSnapMaxDist. One definition, two functions: its dynamic initializer 0x142a70ca0 and its atexit
// destructor 0x142bc4c50.
SettingT<INISettingCollection> fAimModelPlayerSnapMaxDist("fAimModelPlayerSnapMaxDist:Combat", 2000.0f);
}   // namespace f4m_142bc4c50

// @f4 0x142bc4c80
// `dynamic atexit destructor for 'fAimModelPlayerSnapSpeedDeg''
namespace f4m_142bc4c90 {
// src: PC_PDB_2019 0x142a70d10: fAimModelPlayerSnapSpeedDeg. One definition, two functions: its dynamic initializer 0x142a70d10 and its atexit
// destructor 0x142bc4c90.
SettingT<INISettingCollection> fAimModelPlayerSnapSpeedDeg("fAimModelPlayerSnapSpeedDeg:Combat", 80.0f);
}   // namespace f4m_142bc4c90

// @f4 0x142bc4cc0
// `dynamic atexit destructor for 'fAimModelPlayerSnapTimeSec''
namespace f4m_142bc4cd0 {
// src: PC_PDB_2019 0x142a70d80: fAimModelPlayerSnapTimeSec. One definition, two functions: its dynamic initializer 0x142a70d80 and its atexit
// destructor 0x142bc4cd0.
SettingT<INISettingCollection> fAimModelPlayerSnapTimeSec("fAimModelPlayerSnapTimeSec:Combat", 0.4f);
}   // namespace f4m_142bc4cd0
