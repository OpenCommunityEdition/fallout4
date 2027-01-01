#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1429ab7b0
// `dynamic initializer for 'bFixAIPackagesOnLoad''   tesaiform.cpp:30
namespace f4m_1429ab7c0 {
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
extern Setting bFixAIPackagesOnLoad_f;   // INISetting "bFixAIPackagesOnLoad:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bFixAIPackagesOnLoad();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFixAIPackagesOnLoad:General": registers it with the INISettingCollection.
// src: STRING "bFixAIPackagesOnLoad:General" (the key of the setting at bFixAIPackagesOnLoad_f)
void InitINISetting_bFixAIPackagesOnLoad_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bFixAIPackagesOnLoad_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bFixAIPackagesOnLoad);
}
}   // namespace f4m_1429ab7c0

// @f4 0x142b57890
// `dynamic atexit destructor for 'bFixAIPackagesOnLoad''
namespace f4m_142b578a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bFixAIPackagesOnLoad:General".
extern SettingT<INISettingCollection> bFixAIPackagesOnLoad_f;

// Exit-time destructor of the INI setting "bFixAIPackagesOnLoad:General".  src: STRING "bFixAIPackagesOnLoad:General" (the setting's key)
void DestroyINISetting_bFixAIPackagesOnLoad_General()
{
    bFixAIPackagesOnLoad_f.~SettingT();
}
}   // namespace f4m_142b578a0
