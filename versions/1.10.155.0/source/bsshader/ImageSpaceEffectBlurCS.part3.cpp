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
