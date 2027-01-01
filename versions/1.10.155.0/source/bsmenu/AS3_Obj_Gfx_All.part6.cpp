#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x14240fea0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~DefArgs3<Scaleform::GFx::AS3::Instances::fl_disp
namespace f4m_14240feb0 {
// An object with a plain (not interlocked) reference count at +0x18.
struct CountedObject_14240feb0
{
	void* m_00;        // 00
	void* m_08;        // 08
	void* m_10;        // 10
	int   m_refCount;  // 18
};

void GFx_ASStringNode_ReleaseNode(CountedObject_14240feb0* a_object);

// Holds two counted objects at +8 and +0x10.
struct CountedPair_14240feb0
{
	void*                    m_00;      // 00
	CountedObject_14240feb0* m_first;   // 08
	CountedObject_14240feb0* m_second;  // 10

	void AS3_DefArgs3_dtor();
};

// Drops one reference on each object, the second first; an object whose count reaches zero goes to GFx_ASStringNode_ReleaseNode.
void CountedPair_14240feb0::AS3_DefArgs3_dtor()
{
	CountedObject_14240feb0* second = m_second;
	if (--second->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(second);
	CountedObject_14240feb0* first = m_first;
	if (--first->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(first);
}
}   // namespace f4m_14240feb0

// @f4 0x142410730
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV3<S
namespace f4m_142410740 {
struct Counted_142410740
{
    char pad[0x18];
    int refCount;
};

struct Pair_142410740
{
    char pad[0x18];
    Counted_142410740* first;
    Counted_142410740* second;
};

void GFx_ASStringNode_ReleaseNode(Counted_142410740* obj);

void AS3_UnboxArgV3_dtor(Pair_142410740* self)
{
    Counted_142410740* b = self->second;
    if (--b->refCount == 0)
        GFx_ASStringNode_ReleaseNode(b);
    Counted_142410740* a = self->first;
    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode(a);
}
}   // namespace f4m_142410740
