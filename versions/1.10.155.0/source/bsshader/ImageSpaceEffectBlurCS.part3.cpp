#include "f4_common.h"


// @f4 0x1428d3170
// ImageSpaceEffectBlurCS::~ImageSpaceEffectBlurCS   imagespaceeffectblurcs.cpp:51
namespace f4m_1428d3180 {
struct Object;
struct Type1_30;
class Type2_0;
class Type3_8;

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
	Type2_0* p0;
	Type3_8* p8;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_14309dfb8[];
void ImageSpaceEffect_dtor(Object*);

void ImageSpaceEffectBlurCS_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14309dfb8;
	Type2_0* v0 = apThis->p30->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->u3a)
	{
	apThis->u3a = 1;
	}
	else
	{
	if (apThis->p30->p0)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p0 = 0;
	}
	Type3_8* v1 = apThis->p30->p8;
	if (v1)
	{
	v1->V0(1);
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
}   // namespace f4m_1428d3180

// @f4 0x1428d3510
// ImageSpaceEffectBlurCS::UpdateParams   imagespaceeffectblurcs.cpp:130
namespace f4m_1428d3520 {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    void GetDimensions(int& aiWidth, int& aiHeight) const;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);

    uint8_t unk00[0x80];
    int iDispatchX;
    int iDispatchY;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

extern float ImageSpaceEffectBlurCS_fBrightPassThresh;   // blur setting
extern float ImageSpaceEffectBlurCS_fBrightPassOffset;   // blur setting

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectBlurCS {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

// src: PC_PDB_2019 0x1428d3520
bool ImageSpaceEffectBlurCS::UpdateParams(ImageSpaceEffectParam* apParam)
{
    int iwidth;
    int iheight;
    pTextures[2]->GetDimensions(iwidth, iheight);
    const float fWidth = static_cast<float>(iwidth);
    const float fHeight = static_cast<float>(iheight);

    ImageSpaceShaderParam* param = pShaderParams[0];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, ImageSpaceEffectBlurCS_fBrightPassThresh, ImageSpaceEffectBlurCS_fBrightPassOffset, 0.0f, 0.0f);
    const float fInvHeight = 1.0f / fHeight;
    param->SetPixelConstant(2, 0.0f, fInvHeight, 0.0f, 0.0f);
    const float fInvWidth = 1.0f / fWidth;
    param->SetPixelConstant(0, static_cast<float>(iwidth), static_cast<float>(iheight), fInvWidth, fInvHeight);
    param->iDispatchX = iwidth;
    param->iDispatchY = 1;

    param = pShaderParams[1];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, fInvWidth, 0.0f, 0.0f, 0.0f);
    param->SetPixelConstant(0, static_cast<float>(iwidth), static_cast<float>(iheight), fInvWidth, fInvHeight);
    param->iDispatchX = 1;
    param->iDispatchY = iheight;
    return false;
}
}   // namespace f4m_1428d3520
