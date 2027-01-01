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

// @f4 0x141256520
// VATSCameraState::~VATSCameraState   vatscamerastate.cpp:36
namespace f4m_141256530 {
void CameraCollisionRig_dtor(void* member);
extern char DAT_142d85088[];
extern char DAT_142c5fba8[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d85088, destroys the member at offset 0x28
// with CameraCollisionRig_dtor, then restores the base vtable DAT_142c5fba8).
void VATSCameraState_dtor(void** object)
{
    object[0] = DAT_142d85088;
    CameraCollisionRig_dtor(reinterpret_cast<char*>(object) + 0x28);
    object[0] = DAT_142c5fba8;
}
}   // namespace f4m_141256530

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

// @f4 0x1412565a0
// VATSCameraState::End   vatscamerastate.cpp:50
namespace f4m_1412565b0 {
struct Member28
{
	char data[0x20];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	unsigned __int64 u48;
};
void CameraCollisionRig_Destroy(void* apThis);

void VATSCameraState_End(Object* apThis)
{
	CameraCollisionRig_Destroy(&apThis->k28);
	apThis->u48 = 0;
}
}   // namespace f4m_1412565b0

// @f4 0x1412571a0
// VATSCameraState::GetTranslation   vatscamerastate.cpp:209
namespace f4m_1412571b0 {
// src: REASONED copies the observed fields in order.
void CopyDword3CTo0And40To4And44To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[15];
    dest[1] = src[16];
    dest[2] = src[17];
}
}   // namespace f4m_1412571b0

// @f4 0x1412571c0
// VATSCameraState::SetCameraRotation   vatscamerastate.cpp:218
namespace f4m_1412571d0 {
struct FUN_1412571d0_Param
{
    uint64_t unk00[6];
};

void VATSCameraState_SetCameraRotation(FUN_1412571d0_Param* self, float val1, float val2, float val3)
{
    float* out = (float*)&self->unk00[6];
    out[0] = val1;
    out[1] = val2;
    out[2] = val3;
}
}   // namespace f4m_1412571d0

// @f4 0x1412571e0
// VATSCameraState::SetCameraTranslation   vatscamerastate.cpp:225
namespace f4m_1412571f0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
}
}   // namespace f4m_1412571f0

// @f4 0x141257590
// VATSCameraState::`scalar deleting destructor'
namespace f4m_1412575a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142d85088[];
void CameraCollisionRig_dtor(void* apThis);
extern void* DAT_142c5fba8[];

Object* VATSCameraState_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d85088;
	CameraCollisionRig_dtor(&apThis->k28);
	apThis->pVtable = DAT_142c5fba8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412575a0
