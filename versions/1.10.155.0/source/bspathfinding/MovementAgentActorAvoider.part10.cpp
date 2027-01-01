#include "f4_common.h"


// @f4 0x142b3da70
// `dynamic initializer for 'fAvoidNodeRadiusAddSC''   movementagentactoravoider.cpp:67
namespace f4m_142b3da80 {
// dynamic initializer for 'fAvoidNodeRadiusAddSC'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection;                // INISettingCollection instance
extern unsigned char fAvoidNodeRadiusAddSC_f[];                 // fAvoidNodeRadiusAddSC setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection();                    // initialize the INI settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void destroy_fAvoidNodeRadiusAddSC();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_fAvoidNodeRadiusAddSC()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();

    void* collection = (void*)SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, fAvoidNodeRadiusAddSC_f);

    etMemContextS = savedGuard;

    return atexit_f((__int64)destroy_fAvoidNodeRadiusAddSC);
}
}   // namespace f4m_142b3da80
