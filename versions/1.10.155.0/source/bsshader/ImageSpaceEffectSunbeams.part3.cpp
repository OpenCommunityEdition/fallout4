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
