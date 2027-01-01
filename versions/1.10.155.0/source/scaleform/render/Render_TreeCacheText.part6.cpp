#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x142457810
// Scaleform::Render::TreeCacheText::GetMesh   render_treecachetext.h:67
namespace f4m_142457820 {
// Returns a null value for this interface slot.
int Render_TreeCacheText_GetMesh()
{
    return 0;
}
}   // namespace f4m_142457820

// @f4 0x142457840
// Scaleform::Render::TreeCacheText::GetNode   render_treecachetext.h:46
namespace f4m_142457850 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* Render_TreeCacheText_GetNode(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_142457850

// @f4 0x1424579a0
// Scaleform::Render::TreeCacheText::RemoveMesh   render_treecachetext.h:68
namespace f4m_1424579b0 {
// Does nothing (an empty override or callback).
void Render_TreeCacheText_RemoveMesh()
{
}
}   // namespace f4m_1424579b0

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
