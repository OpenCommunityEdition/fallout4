#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x1424579b0
// Scaleform::Render::TreeCacheText::UpdateCache   render_treecachetext.cpp:44
namespace f4m_1424579c0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x28];
	unsigned short u48;
};

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};



void Render_TreeCacheText_UpdateCache(Object* apThis, Arg1* apArg1, unsigned short auiArg2)
{
	apThis->u48 = (unsigned short)auiArg2;
	unsigned __int64 v0 = apArg1->u18;
	apThis->u18 = v0;
}
}   // namespace f4m_1424579c0

// @f4 0x142458330
// Scaleform::Render::TreeCacheText::forceUpdateImages   render_treecachetext.cpp:235
namespace f4m_142458340 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1(unsigned int);
};



void Render_TreeCacheText_forceUpdateImages(Object* apThis)
{
	apThis->V1(0x400);
}
}   // namespace f4m_142458340
