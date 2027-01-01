#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x141256560
// VATSCameraState::Begin   vatscamerastate.cpp:41
namespace f4m_141256570 {
struct CameraContext;
struct CameraTransition {
    char fields[0x20];
};

struct VatsCameraState {
    char base[0x28];
    CameraTransition transition;
    float blend[4];
    float speed;
};

extern CameraContext* pPlayer;
extern void PlayerCharacter_Show1stPerson(CameraContext*, bool);
extern void CameraCollisionRig_Init(CameraTransition*);

void VATSCameraState_Begin(VatsCameraState* state)
{
    PlayerCharacter_Show1stPerson(pPlayer, false);
    CameraCollisionRig_Init(&state->transition);
    for (unsigned i = 0; i < 4; ++i)
        state->blend[i] = 0.0f;
    state->speed = 1.0f;
}
}   // namespace f4m_141256570
