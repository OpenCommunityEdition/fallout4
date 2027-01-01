#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <type_traits>
#include "BSFaceGenAnimationData.h"
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <float.h>
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "BaseFormComponent.h"

// @f4 0x142aa8c20
// `dynamic initializer for 'bAllowShadowcasterNPCLights''   aiprocess_middlehigh.cpp:199
namespace f4m_142aa8c30 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting bAllowShadowcasterNPCLights_f;   // INIPrefSetting "bAllowShadowcasterNPCLights:Display"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void destroy_bAllowShadowcasterNPCLights();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bAllowShadowcasterNPCLights:Display": registers it with the INIPrefSettingCollection.
// src: STRING "bAllowShadowcasterNPCLights:Display" (the key of the setting at bAllowShadowcasterNPCLights_f)
void InitINIPrefSetting_bAllowShadowcasterNPCLights_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bAllowShadowcasterNPCLights_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bAllowShadowcasterNPCLights);
}
}   // namespace f4m_142aa8c30

// @f4 0x142bdfb80
// `dynamic atexit destructor for 'bAllowShadowcasterNPCLights''
namespace f4m_142bdfb90 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection;
extern void* bAllowShadowcasterNPCLights_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAllowShadowcasterNPCLights:Display" (the key of the setting at bAllowShadowcasterNPCLights_f)
void DestroyINIPrefSetting_bAllowShadowcasterNPCLights_Display()
{
	bAllowShadowcasterNPCLights_f = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bAllowShadowcasterNPCLights_f));
	Setting_dtor(&bAllowShadowcasterNPCLights_f);
}
}   // namespace f4m_142bdfb90
