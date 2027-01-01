#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141dd5d70
// bhkBipedOrientationController::~bhkBipedOrientationController   bhkbipedorientationcontroller.cpp:19
namespace f4m_141dd5d80 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_1465434b0;
extern void* DAT_142e45458[];
void bhkICharOrientationController_dtor();

void bhkBipedOrientationController_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e45458;
	DAT_1465434b0 = 0;
	bhkICharOrientationController_dtor();
}
}   // namespace f4m_141dd5d80

// @f4 0x141dd5e20
// bhkBipedOrientationController::UpdateSupportQueryLocationsImpl   bhkbipedorientationcontroller.cpp:141
namespace f4m_141dd5e30 {
class bhkBipedOrientationController;

// src: RTTI (slot 2 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_UpdateSupportQueryLocationsImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5e30

// @f4 0x141dd5e30
// bhkBipedOrientationController::AddToClosestSupportImpl   bhkbipedorientationcontroller.cpp:147
namespace f4m_141dd5e40 {
class bhkBipedOrientationController;

// src: RTTI (slot 3 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_AddToClosestSupportImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5e40

// @f4 0x141dd5e40
// bhkBipedOrientationController::AdjustCastBasedOnSupportImpl   bhkbipedorientationcontroller.cpp:157
namespace f4m_141dd5e50 {
// Always returns -1.
int32_t bhkBipedOrientationController_AdjustCastBasedOnSupportImpl()
{
    return -1;
}
}   // namespace f4m_141dd5e50

// @f4 0x141dd5f20
// bhkBipedOrientationController::ApplyRotationForBumpedCharacterImpl   bhkbipedorientationcontroller.cpp:168
namespace f4m_141dd5f30 {
class bhkBipedOrientationController;

// src: RTTI (slot 6 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_ApplyRotationForBumpedCharacterImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd5f30

// @f4 0x141dd5f30
// bhkBipedOrientationController::IsContactPointTooHighImpl   bhkbipedorientationcontroller.cpp:181
namespace f4m_141dd5f40 {
class bhkBipedOrientationController;

bool bhkBipedOrientationController_IsContactPointTooHighImpl(const bhkBipedOrientationController*)
{
    return true;
}
}   // namespace f4m_141dd5f40

// @f4 0x141dd60e0
// bhkBipedOrientationController::ResetSupportImpl   bhkbipedorientationcontroller.cpp:135
namespace f4m_141dd60f0 {
class bhkBipedOrientationController;

// src: RTTI (slot 9 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_ResetSupportImpl(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd60f0

// @f4 0x141dd60f0
// bhkBipedOrientationController::IsReleasableImpl   bhkbipedorientationcontroller.cpp:130
namespace f4m_141dd6100 {
class bhkBipedOrientationController;

bool bhkBipedOrientationController_IsReleasableImpl(const bhkBipedOrientationController*)
{
    return false;
}
}   // namespace f4m_141dd6100

// @f4 0x141dd61b0
// bhkBipedOrientationController::`scalar deleting destructor'
namespace f4m_141dd61c0 {
extern void* DAT_1465434b0;
extern const void* const DAT_142e45458[];
void bhkICharOrientationController_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI bhkBipedOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkBipedOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e45458;
    DAT_1465434b0 = nullptr;
    bhkICharOrientationController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141dd61c0
