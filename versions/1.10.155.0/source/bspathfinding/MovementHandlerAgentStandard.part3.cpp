#include "f4_common.h"


// @f4 0x142b3f8f0
// `anonymous namespace'::`dynamic initializer for 'fMaxAngleDeltaToTurnInPlaceS''   movementhandleragentstandard.cpp:60
namespace f4m_142b3f900 {
// dynamic initializer for 'fMaxAngleDeltaToTurnInPlaceS'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection;                // INISettingCollection instance
extern unsigned char DAT_1438ac5e0[];                 // fMaxAngleDeltaToTurnInPlaceS setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection();                    // initialize the INI settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void destroy_fMaxAngleDeltaToTurnInPlaceS();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_fMaxAngleDeltaToTurnInPlaceS()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();

    void* collection = (void*)SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1438ac5e0);

    etMemContextS = savedGuard;

    return atexit_f((__int64)destroy_fMaxAngleDeltaToTurnInPlaceS);
}
}   // namespace f4m_142b3f900

// @f4 0x142b3f960
// `anonymous namespace'::`dynamic initializer for 'fMaxAngleToConsiderFacingAndDirectionAlignedS''   movementhandleragentstandard.cpp:61
namespace f4m_142b3f970 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxAngleToConsiderFacingAndDirectionAlignedS();
extern "C" uint8_t DAT_1438ac5f8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3f970() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438ac5f8);
    etMemContextS = prev;
    atexit_f(destroy_fMaxAngleToConsiderFacingAndDirectionAlignedS);
}
}   // namespace f4m_142b3f970

// @f4 0x142b3f9f0
// `anonymous namespace'::`dynamic initializer for 'fMaxAngleToCrossBlendS''   movementhandleragentstandard.cpp:62
namespace f4m_142b3fa00 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438ac610;

void SettingT_InitCollection();
void DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxAngleToCrossBlendS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438ac610);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding);
}
}   // namespace f4m_142b3fa00
