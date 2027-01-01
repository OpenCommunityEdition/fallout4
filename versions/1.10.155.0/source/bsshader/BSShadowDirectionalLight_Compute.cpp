#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14286db40
// BSShadowDirectionalLight_Compute::ReloadShaders   bsshadowdirectionallight_compute.cpp:169
namespace f4m_14286db50 {
extern void* BSShadowDirectionalLight_Compute_pSDSMCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSShadowDirectionalLight_Compute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSShadowDirectionalLight_Compute_pSDSMCS);
}
}   // namespace f4m_14286db50

// @f4 0x14286db60
// BSShadowDirectionalLight_Compute::Free   bsshadowdirectionallight_compute.cpp:176
namespace f4m_14286db70 {
extern unsigned char BSGraphics_gRenderer[];
extern void* BSShadowDirectionalLight_Compute_pSBPartition;
extern void* BSShadowDirectionalLight_Compute_pSBBound;
extern void* BSShadowDirectionalLight_Compute_pSDSMCS;
void BSGraphics_Renderer_DecRef(void*, void*);
void BSComputeShader_FreeComputeShaders(void*);

int BSShadowDirectionalLight_Compute_Free()
{
    BSComputeShader_FreeComputeShaders(BSShadowDirectionalLight_Compute_pSDSMCS);
    BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, BSShadowDirectionalLight_Compute_pSBPartition);
    BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, BSShadowDirectionalLight_Compute_pSBBound);
    BSShadowDirectionalLight_Compute_pSBPartition = 0;
    BSShadowDirectionalLight_Compute_pSBBound = 0;
    BSShadowDirectionalLight_Compute_pSDSMCS = 0;
    return 0;
}
}   // namespace f4m_14286db70

// @f4 0x142b4d1e0
// BSShadowDirectionalLight_Compute::`dynamic initializer for 'iDirShadowSplits''   bsshadowdirectionallight_compute.cpp:28
namespace f4m_142b4d1f0 {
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
extern Setting BSShadowDirectionalLight_Compute_iDirShadowSplits;   // INIPrefSetting "iDirShadowSplits:Display"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void BSShadowDirectionalLight_Compute_destroy_iDirShadowSplits();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iDirShadowSplits:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iDirShadowSplits:Display" (the key of the setting at BSShadowDirectionalLight_Compute_iDirShadowSplits)
void InitINIPrefSetting_iDirShadowSplits_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSShadowDirectionalLight_Compute_iDirShadowSplits);
    etMemContextS = uiSaved;
    atexit_f(BSShadowDirectionalLight_Compute_destroy_iDirShadowSplits);
}
}   // namespace f4m_142b4d1f0

// @f4 0x142c0a410
// BSShadowDirectionalLight_Compute::`dynamic atexit destructor for 'iDirShadowSplits''
namespace f4m_142c0a420 {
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
extern void* BSShadowDirectionalLight_Compute_iDirShadowSplits;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iDirShadowSplits:Display" (the key of the setting at BSShadowDirectionalLight_Compute_iDirShadowSplits)
void DestroyINIPrefSetting_iDirShadowSplits_Display()
{
	BSShadowDirectionalLight_Compute_iDirShadowSplits = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSShadowDirectionalLight_Compute_iDirShadowSplits));
	Setting_dtor(&BSShadowDirectionalLight_Compute_iDirShadowSplits);
}
}   // namespace f4m_142c0a420
