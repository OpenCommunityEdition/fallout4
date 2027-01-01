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
