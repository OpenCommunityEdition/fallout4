#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x141e168b0
// bhkQuadOrientationController::SetSizeImpl   bhkquadorientationcontroller.cpp:633
namespace f4m_141e168c0 {
class bhkQuadOrientationController;

// src: RTTI (slot 1 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_SetSizeImpl(bhkQuadOrientationController* object)
{
}
}   // namespace f4m_141e168c0

// @f4 0x141e16b50
// bhkQuadOrientationController::AdjustMovingBumpedObjectImpl   bhkquadorientationcontroller.cpp:642
namespace f4m_141e16b60 {
class bhkQuadOrientationController;

// src: RTTI (slot 5 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_AdjustMovingBumpedObjectImpl(bhkQuadOrientationController* object)
{
}
}   // namespace f4m_141e16b60

// @f4 0x141e17020
// bhkQuadOrientationController::IsReleasableImpl   bhkquadorientationcontroller.cpp:626
namespace f4m_141e17030 {
class bhkQuadOrientationController;

bool bhkQuadOrientationController_IsReleasableImpl(const bhkQuadOrientationController*)
{
    return true;
}
}   // namespace f4m_141e17030

// @f4 0x141e17e20
// bhkQuadOrientationController::operator delete   bhkquadorientationcontroller.h:26
namespace f4m_141e17e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkQuadOrientationController_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141e17e30

// @f4 0x141e17e60
// bhkQuadOrientationController::`scalar deleting destructor'
namespace f4m_141e17e70 {
extern const void* const DAT_142e9a8c8[];
void bhkICharOrientationController_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI bhkQuadOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkQuadOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e9a8c8;
    bhkICharOrientationController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141e17e70

// @f4 0x142b14a90
// `anonymous namespace'::`dynamic initializer for 'bUseCastFromOffset''   bhkquadorientationcontroller.cpp:39
namespace f4m_142b14aa0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438637d8;   // INISetting "bUseCastFromOffset:Havok"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseCastFromOffset();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCastFromOffset:Havok": registers it with the INISettingCollection.
// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at DAT_1438637d8)
void InitINISetting_bUseCastFromOffset_Havok()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438637d8);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseCastFromOffset);
}
}   // namespace f4m_142b14aa0

// @f4 0x142c00a50
// `anonymous namespace'::`dynamic atexit destructor for 'bUseCastFromOffset''
namespace f4m_142c00a60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438637d8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at DAT_1438637d8)
void DestroyINISetting_bUseCastFromOffset_Havok()
{
	DAT_1438637d8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438637d8));
	Setting_dtor(&DAT_1438637d8);
}
}   // namespace f4m_142c00a60
