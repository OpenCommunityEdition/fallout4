#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <utility>

// @f4 0x142870e80
// ImageSpaceEffectSunbeams::~ImageSpaceEffectSunbeams   imagespaceeffectsunbeams.cpp:25
namespace f4m_142870e90 {
struct Object;
struct Type1_30;
class Type2_8;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
};

struct Type1_30
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_1430989b8[];
void ImageSpaceEffect_dtor(Object*);

void ImageSpaceEffectSunbeams_dtor(Object* apThis)
{
	apThis->pVtable = DAT_1430989b8;
	Type2_8* v0 = apThis->p30->p8;
	if (v0)
	{
	v0->V0(1);
	if (1 >= apThis->u3a)
	{
	apThis->u3a = 2;
	}
	else
	{
	if (apThis->p30->p8)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p8 = 0;
	}
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace f4m_142870e90

// @f4 0x142871270
// ImageSpaceEffectSunbeams::UpdateParams   imagespaceeffectsunbeams.cpp:70
namespace f4m_142871280 {
class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

class ImageSpaceTexture {
public:
    void SetClampMode(int aeMode);
    int GetStencilBuffer() const;
};

template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
};

class ImageSpaceEffectSunbeams : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

extern void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture* self, int aiMode);
extern void ImageSpaceShaderParam_SetPixelConstant(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern int ImageSpaceTexture_GetRenderTarget(const ImageSpaceTexture* self);

struct CameraState {
    char unk000[0x170];
    float fNear;
    float fFar;
};
struct Target {
    unsigned width, height;
    char properties[24];
};
struct NiPoint2 {
    float x, y;
};
struct NiColor {
    float r, g, b;
};

extern CameraState* BSShaderManager_spCamera;
extern const Target BSGraphics_gRenderTargetManager[];
extern const float DAT_143850cb8, DAT_143850cbc;
extern float ImageSpaceEffectSunbeams_fIntensity;
extern NiPoint2 ImageSpaceEffectSunbeams_SunPos;
extern NiColor ImageSpaceEffectSunbeams_GlareColor;

// src: PC_PDB_2019 0x142871280
bool ImageSpaceEffectSunbeams::UpdateParams(ImageSpaceEffectParam*)
{
    ImageSpaceTexture_SetFilterMode(pTextures.m_pBase[1], 1);
    float fNear = BSShaderManager_spCamera->fNear;
    float fFar = BSShaderManager_spCamera->fFar;
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[1]);
    ImageSpaceShaderParam_SetPixelConstant(pparam, 1, -100000000.0f, fNear, fFar - fNear, fFar * fNear);
    int target = ImageSpaceTexture_GetRenderTarget(pTextures.m_pBase[0]);
    float fWidth = static_cast<float>(static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].width * DAT_143850cb8));
    float fHeight = static_cast<float>(static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].height * DAT_143850cbc));
    NiPoint2 kInvSize = { 1.0f / fWidth, 1.0f / fHeight };
    ImageSpaceShaderParam_SetPixelConstant(pparam, 0, kInvSize.x, kInvSize.y, fWidth, fHeight);
    ImageSpaceShaderParam_SetPixelConstant(pparam, 2, ImageSpaceEffectSunbeams_SunPos.x, ImageSpaceEffectSunbeams_SunPos.y, ImageSpaceEffectSunbeams_fIntensity, 0.0f);
    ImageSpaceShaderParam_SetPixelConstant(pparam, 3, ImageSpaceEffectSunbeams_GlareColor.r, ImageSpaceEffectSunbeams_GlareColor.g, ImageSpaceEffectSunbeams_GlareColor.b, 0.0f);
    ImageSpaceTexture_SetFilterMode(pTextures.m_pBase[3], 1);
    return true;
}
}   // namespace f4m_142871280
