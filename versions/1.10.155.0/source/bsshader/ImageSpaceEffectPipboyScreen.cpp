#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142895e60
// ImageSpaceEffectPipboyScreen::ImageSpaceEffectPipboyScreen   imagespaceeffectpipboyscreen.cpp:37
namespace f4m_142895e70 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* DAT_14309a278[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectPipboyScreen_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = DAT_14309a278;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}
}   // namespace f4m_142895e70

// @f4 0x142895ea0
// ImageSpaceEffectPipboyScreen::~ImageSpaceEffectPipboyScreen   imagespaceeffectpipboyscreen.cpp:43
namespace f4m_142895eb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
    uint8_t pad38[0x2];
    unsigned short m3a; // +0x3a
    unsigned short m3c; // +0x3c
    uint8_t pad3e[0xa];
    Object4* m48; // +0x48
    uint8_t pad50[0x60];
    Object6* mb0; // +0xb0
    Object5* mb8; // +0xb8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_14309a278[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectPipboyScreen_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14309a278;
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    void* value7 = apArg1->m48->m10;
    if (apArg1->m48->m10 != 0)
    {
        void* value3 = apArg1->m48->m10;
        ImageSpaceTexture_dtor(apArg1->m48->m10);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
        value7 = value3;
    }
    void* value12 = apArg1->m48->m18;
    if (apArg1->m48->m18 != 0)
    {
        void* value8 = apArg1->m48->m18;
        ImageSpaceTexture_dtor(apArg1->m48->m18);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value8, 0);
        value12 = value8;
    }
    if (apArg1->mb8 != 0)
    {
        Object5* value13 = apArg1->mb8;
        long count0 = _InterlockedDecrement((long*)&apArg1->mb8->m8);
        if (count0 == 0)
        {
            value13->vf1();
        }
    }
    if (apArg1->mb0 != 0)
    {
        Object6* value15 = apArg1->mb0;
        if (_InterlockedDecrement((long*)&apArg1->mb0->m8) == 0)
        {
            value15->vf1();
        }
    }
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace f4m_142895eb0

// @f4 0x142896310
// ImageSpaceEffectPipboyScreen::UpdateParams   imagespaceeffectpipboyscreen.cpp:88
namespace f4m_142896320 {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture;

// ImageSpaceTexture members (bound in the shared symbol map)
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture* texture, int aiMode);
int ImageSpaceTexture_GetRenderTarget(ImageSpaceTexture* texture);

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

// A render target's description in the render-target manager (32 bytes).  Reasoned layout.
struct RenderTargetProperties {
    unsigned int uiWidth;
    unsigned int uiHeight;
    uint8_t unk08[0x20 - 0x08];
};

extern RenderTargetProperties BSGraphics_gRenderTargetManager[];      // BSGraphics::RenderTargetManager render targets
extern float DAT_143850cb8;                         // dynamic resolution width scale
extern float DAT_143850cbc;                         // dynamic resolution height scale
extern float ImageSpaceEffectPipboyScreen_fBurstAmount;
extern float ImageSpaceEffectPipboyScreen_fVHoldAmount;
extern float ImageSpaceEffectPipboyScreen_fFlickerAmount;
extern bool ImageSpaceEffectPipboyScreen_bPowerArmorPipboy;
extern float ImageSpaceEffectPipboyScreen_fVScanState;
extern float ImageSpaceEffectPipboyScreen_fBrightness;
extern float ImageSpaceEffectPipboyScreen_fScanlineFrequency;
extern float DAT_1438ca440;
extern float DAT_1438ca458;
extern float DAT_1438ca470;
extern float DAT_1438ca488;
extern float DAT_1438ca4a0;
extern float DAT_1438ca4b8;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectPipboyScreen {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

// src: PC_PDB_2019 0x142896320
bool ImageSpaceEffectPipboyScreen::UpdateParams(ImageSpaceEffectParam* apParam)
{
    ImageSpaceTexture_SetFilterMode(pTextures[1], 1);
    ImageSpaceShaderParam* param = pShaderParams[0];
    param->SetPixelConstant(1, ImageSpaceEffectPipboyScreen_fBurstAmount, ImageSpaceEffectPipboyScreen_fVScanState, ImageSpaceEffectPipboyScreen_fVHoldAmount, ImageSpaceEffectPipboyScreen_fBrightness);
    param->SetPixelConstant(2, ImageSpaceEffectPipboyScreen_fFlickerAmount, ImageSpaceEffectPipboyScreen_fScanlineFrequency, 0.0f, 0.0f);
    const int iTarget = ImageSpaceTexture_GetRenderTarget(pTextures[0]);
    param->SetPixelConstant(0,
                            1.0f / static_cast<float>(static_cast<unsigned int>(static_cast<float>(BSGraphics_gRenderTargetManager[iTarget].uiWidth) * DAT_143850cb8)),
                            1.0f / static_cast<float>(static_cast<unsigned int>(static_cast<float>(BSGraphics_gRenderTargetManager[iTarget].uiHeight) * DAT_143850cbc)),
                            0.0f, 0.0f);
    if (ImageSpaceEffectPipboyScreen_bPowerArmorPipboy) {
        param->SetPixelConstant(3, DAT_1438ca488, DAT_1438ca4a0, DAT_1438ca4b8, 0.0f);
    } else {
        param->SetPixelConstant(3, DAT_1438ca440, DAT_1438ca458, DAT_1438ca470, 0.0f);
    }
    return true;
}
}   // namespace f4m_142896320

// @f4 0x1428964a0
// ImageSpaceEffectPipboyScreen::ReturnTextures   imagespaceeffectpipboyscreen.cpp:117
namespace f4m_1428964b0 {
class ImageSpaceEffectPipboyScreen {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectPipboyScreen::ReturnTextures()
{
}
}   // namespace f4m_1428964b0

// @f4 0x1428964b0
// <lambda_ed3ccf7f0a2b49bb5fb1af8e889a6331>::<lambda_ed3ccf7f0a2b49bb5fb1af8e889a6331>   bsqueuedresourcecollection.h:216
namespace f4m_1428964c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_ed3ccf7f_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428964c0

// @f4 0x1428964c0
// <lambda_ed3ccf7f0a2b49bb5fb1af8e889a6331>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428964d0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ed3ccf7f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428964d0

// @f4 0x142896550
// <lambda_bf49088c211a92840b101a579558fcbc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142896560 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bf49088c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142896560

// @f4 0x142896570
// <lambda_bf49088c211a92840b101a579558fcbc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142896580 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_bf49088c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142896580

// @f4 0x1428965a0
// ImageSpaceEffectPipboyScreen::`scalar deleting destructor'
namespace f4m_1428965b0 {
struct ImageSpaceEffectPipboyScreen;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void ImageSpaceEffectPipboyScreen_dtor(ImageSpaceEffectPipboyScreen* effect);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ImageSpaceEffectPipboyScreen* ImageSpaceEffectPipboyScreen_scalar_deleting_destructor(ImageSpaceEffectPipboyScreen* effect, uint32_t deletionFlags)
{
    ImageSpaceEffectPipboyScreen_dtor(effect);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, effect, false);
    }
    return effect;
}
}   // namespace f4m_1428965b0

// @f4 0x142896600
// ImageSpaceTexture::`scalar deleting destructor'
namespace f4m_142896610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceTexture_dtor(void*, int);

void* ImageSpaceTexture_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceTexture_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142896610

// @f4 0x142c0b390
// `dynamic atexit destructor for 'fPAEffectColorR''
namespace f4m_142c0b3a0 {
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
extern void* fPAEffectColorR_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPAEffectColorR:Pipboy" (the key of the setting at fPAEffectColorR_f)
void DestroyINISetting_fPAEffectColorR_Pipboy()
{
	fPAEffectColorR_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fPAEffectColorR_f));
	Setting_dtor(&fPAEffectColorR_f);
}
}   // namespace f4m_142c0b3a0
