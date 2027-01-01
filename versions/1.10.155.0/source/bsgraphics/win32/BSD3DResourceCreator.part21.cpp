#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7200
// `dynamic initializer for 'iMaxNumberOfCopiesPerFrame''   bsd3dresourcecreator.cpp:26
namespace f4m_142af7210 {
// src: placeholder name init_iMaxNumberOfCopiesPerFrame (dynamic initializer for 'iMaxNumberOfCopiesPerFrame', PC_PDB_2019 0x142af7210)

extern SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame_f;
extern void destroy_iMaxNumberOfCopiesPerFrame();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iMaxNumberOfCopiesPerFrame_f);
    }
};

int init_iMaxNumberOfCopiesPerFrame()
{
    reinterpret_cast<SettingInit &>(iMaxNumberOfCopiesPerFrame_f).SettingInit::SettingInit();
    return atexit(destroy_iMaxNumberOfCopiesPerFrame);
}
}   // namespace f4m_142af7210

// @f4 0x142af7270
// `anonymous namespace'::`dynamic initializer for 'pDeviceProxy''   bsd3dresourcecreator.cpp:67
namespace f4m_142af7280 {
void destroy_pDeviceProxy();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_pDeviceProxy()
{
    atexit_f(destroy_pDeviceProxy);
}
}   // namespace f4m_142af7280
