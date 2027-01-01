#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

// @f4 0x142890080
// ImageSpaceEffectModMenu::ImageSpaceEffectModMenu   imagespaceeffectmodmenu.cpp:43
namespace f4m_142890090 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* DAT_143099f68[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectModMenu_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = DAT_143099f68;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}
}   // namespace f4m_142890090

// @f4 0x1428900c0
// ImageSpaceEffectModMenu::~ImageSpaceEffectModMenu   imagespaceeffectmodmenu.cpp:49
namespace f4m_1428900d0 {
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
    uint8_t pad3e[0x72];
    Object6* mb0; // +0xb0
    Object5* mb8; // +0xb8
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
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


extern unsigned char DAT_143099f68[];
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectModMenu_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_143099f68;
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
    if (apArg1->m30->m0 != 0)
    {
        if (apArg1->m30->m8 != 0)
        {
            apArg1->m30->m8->vf0(1);
        }
        if (1 >= apArg1->m3a)
        {
            apArg1->m3a = 2;
        }
        else
        {
            if (apArg1->m30->m8 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m8 = 0;
    }
    if (apArg1->mb8 != 0)
    {
        Object5* value7 = apArg1->mb8;
        long count0 = _InterlockedDecrement((long*)&apArg1->mb8->m8);
        if (count0 == 0)
        {
            value7->vf1();
        }
    }
    if (apArg1->mb0 != 0)
    {
        Object6* value9 = apArg1->mb0;
        if (_InterlockedDecrement((long*)&apArg1->mb0->m8) == 0)
        {
            value9->vf1();
        }
    }
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace f4m_1428900d0

// @f4 0x1428901c0
// ImageSpaceEffectModMenu::Setup   imagespaceeffectmodmenu.cpp:64
namespace f4m_1428901d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool enabled;
    char textureState[0xcf];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTarget;
struct RenderTargets {
    const void* dispatch;
    RenderTarget** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);

void ImageSpaceEffect_SetEffectCount(ImageEffect*, unsigned passCount);
void NiTArray_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);


static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}


struct RenderTarget {
    bool active;
    void* texture;
    int colorTarget, depthTarget, cubeTarget;
    unsigned filter, addressMode;
    bool external;
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980,size,0,false);
    }
    RenderTarget() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void ImageSpaceEffect_SetTexture(ImageEffect*,unsigned,RenderTarget*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(RenderTarget*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(RenderTarget*,int);
void ImageSpaceTexture_SetClampMode(RenderTarget*,unsigned);
void ImageSpaceTexture_SetFilterMode(RenderTarget*,unsigned);
void ImageSpaceEffect_SetEffectInputs(ImageEffect*,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_2(ImageEffect*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_3(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_4(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_5(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffectModMenu_Setup(ImageEffect* effect, ImageManager* manager) {
    ImageSpaceEffect_SetEffectCount(effect, 2);
    NiTArray_SetSize(&effect->targets, 6);
    {
        ImageSpaceEffect_SetTexture(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureRenderTarget(target, 15);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 27);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 37);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target, 52);
        ImageSpaceTexture_SetClampMode(target, 0);
        ImageSpaceTexture_SetFilterMode(target, 1);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[163]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffectInputs_2(effect, 0, 1, 2, 3, 4, 0, 0, 0, 0);
        ImageSpaceEffect_SetEffect(effect, 0, *shader, pass, 5);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[164]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffectInputs_3(effect, 1, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0);
        ImageSpaceEffect_SetEffect(effect, 1, *shader, pass, 0);
    }
}
}   // namespace f4m_1428901d0

// @f4 0x1428906a0
// ImageSpaceEffectModMenu::UpdateParams   imagespaceeffectmodmenu.cpp:108
namespace f4m_1428906b0 {
struct Color {
  float r, g, b;
  Color(float r, float g, float b) : r(r), g(g), b(b) {}
};
struct Target {
  unsigned width, height;
  char properties[24];
};
struct Texture;
struct Shader;
struct ImageSpaceEffectModMenu {
  char setup[48];
  Shader **shaders;
  char parameters[16];
  Texture **textures;
};

extern int BSImagespaceShader_kAlphaBlendWriteMode;
extern const Target BSGraphics_gRenderTargetManager[];
extern const float DAT_143850cb8, DAT_143850cbc;
extern bool ImageSpaceEffectModMenu_UsePowerArmorColor, ImageSpaceEffectModMenu_bHighlightAll, ImageSpaceEffectModMenu_LoadingMenu, ImageSpaceEffectModMenu_bPulse,
    ImageSpaceEffectModMenu_bScanlines;
extern float ImageSpaceEffectModMenu_fTime;
extern void ImageSpaceTexture_SetFilterMode(Texture *, unsigned);
extern int ImageSpaceTexture_GetRenderTarget(Texture *);
extern void ImageSpaceShaderParam_SetPixelConstant(Shader *, unsigned, float, float, float, float);

extern float DAT_1438ca358, DAT_1438ca370, DAT_1438ca388;
extern float DAT_1438ca2c8, DAT_1438ca2e0, DAT_1438ca2f8;
extern float DAT_1438ca3a0, DAT_1438ca3b8, DAT_1438ca3d0;
extern float DAT_1438ca310, DAT_1438ca328, DAT_1438ca340;

bool ImageSpaceEffectModMenu_UpdateParams(ImageSpaceEffectModMenu *effect) {
  BSImagespaceShader_kAlphaBlendWriteMode = 2;
  ImageSpaceTexture_SetFilterMode(effect->textures[1], 1);
  Shader *first = effect->shaders[0];
  int target = ImageSpaceTexture_GetRenderTarget(effect->textures[0]);
  bool alternate = ImageSpaceEffectModMenu_UsePowerArmorColor;
  float dx =
      1.0f / static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].width * DAT_143850cb8);
  float dy = 1.0f / static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].height *
                                          DAT_143850cbc);
  const Color &foreground =
      alternate ? Color(powf(DAT_1438ca358, 2.2f), powf(DAT_1438ca370, 2.2f),
                        powf(DAT_1438ca388, 2.2f))
                : Color(powf(DAT_1438ca2c8, 2.2f), powf(DAT_1438ca2e0, 2.2f),
                        powf(DAT_1438ca2f8, 2.2f));
  const Color &background =
      alternate ? Color(powf(DAT_1438ca3a0, 2.2f), powf(DAT_1438ca3b8, 2.2f),
                        powf(DAT_1438ca3d0, 2.2f))
                : Color(powf(DAT_1438ca310, 2.2f), powf(DAT_1438ca328, 2.2f),
                        powf(DAT_1438ca340, 2.2f));
  ImageSpaceShaderParam_SetPixelConstant(first, 0, foreground.r, foreground.g, foreground.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant(first, 1, background.r, background.g, background.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant(first, 2, ImageSpaceEffectModMenu_fTime, ImageSpaceEffectModMenu_bHighlightAll ? 1.0f : 0.0f,
                ImageSpaceEffectModMenu_bPulse ? 0.0f : 1.0f, 0.0f);
  ImageSpaceShaderParam_SetPixelConstant(first, 3, dx, dy, 0.0f, 0.0f);
  Shader *second = effect->shaders[1];
  ImageSpaceShaderParam_SetPixelConstant(second, 0, foreground.r, foreground.g, foreground.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant(second, 1, background.r, background.g, background.b, 1.0f);
  ImageSpaceShaderParam_SetPixelConstant(second, 2, ImageSpaceEffectModMenu_fTime, ImageSpaceEffectModMenu_bHighlightAll ? 1.0f : 0.0f,
                ImageSpaceEffectModMenu_bScanlines ? 0.0f : 1.0f, ImageSpaceEffectModMenu_LoadingMenu ? 1.0f : 0.0f);
  ImageSpaceShaderParam_SetPixelConstant(second, 3, dx, dy, 0.0f, 0.0f);
  return true;
}
}   // namespace f4m_1428906b0

// @f4 0x142890a70
// ImageSpaceEffectModMenu::ReturnTextures   imagespaceeffectmodmenu.cpp:149
namespace f4m_142890a80 {
class ImageSpaceEffectModMenu {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectModMenu::ReturnTextures()
{
}
}   // namespace f4m_142890a80

// @f4 0x142890a80
// <lambda_4b4ee6bf7320a043c24bd278589c66c1>::<lambda_4b4ee6bf7320a043c24bd278589c66c1>   bsqueuedresourcecollection.h:216
namespace f4m_142890a90 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_4b4ee6bf_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142890a90

// @f4 0x142890a90
// <lambda_4b4ee6bf7320a043c24bd278589c66c1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142890aa0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_4b4ee6bf_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142890aa0

// @f4 0x142890b20
// <lambda_2f188e254f4ab6f30589661ec2ba01b3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142890b30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2f188e25_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142890b30

// @f4 0x142890b40
// <lambda_2f188e254f4ab6f30589661ec2ba01b3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142890b50 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_2f188e25(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142890b50

// @f4 0x142890b70
// ImageSpaceEffectModMenu::`scalar deleting destructor'
namespace f4m_142890b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectModMenu_dtor(void*, int);

void* ImageSpaceEffectModMenu_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectModMenu_dtor(apArg1, apArg2);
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
}   // namespace f4m_142890b80
