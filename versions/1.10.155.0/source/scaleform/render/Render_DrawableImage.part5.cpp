// @f4 0x1422d13d0
// Scaleform::Render::DICommandQueue::AddCommand_NTS<Scaleform::Render::DICommand_Compare>   render_drawableimage_queue.h:307
#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
class Lock;
namespace Render {
class DICommandQueue;
}
}
bool Render_DICommandQueue_AddCommand_NTS(uint8_t *self,uint8_t *a1);
namespace Scaleform {
namespace Render {
class DICommandQueue {
    friend bool ::Render_DICommandQueue_AddCommand_NTS(uint8_t *self,uint8_t *a1);
protected:
    void * allocCommandFromPage(unsigned int, ::Scaleform::Lock *);
};
}
}

extern uint8_t DAT_142ee70c0;
uint8_t Render_DICommand_SourceRect_ctor(uint8_t *, uint8_t *);

bool Render_DICommandQueue_AddCommand_NTS(uint8_t *self,uint8_t *a1)
{
    struct { uint8_t *v; } w_this_00;

    w_this_00.v = ((uint8_t *)(((::Scaleform::Render::DICommandQueue *)(self))->allocCommandFromPage(0x38, (::Scaleform::Lock *)((uint8_t *)(self + 0x70)))));
    if (w_this_00.v != (uint8_t *)0x0) {
        Render_DICommand_SourceRect_ctor(w_this_00.v,(uint8_t *)a1);
        *(uint8_t ***)w_this_00.v = (uint8_t **)(&DAT_142ee70c0);
        if (*(int64_t **)(a1 + 0x30) != (int64_t *)0x0) {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x30) + 8)))(*(int64_t **)(a1 + 0x30));
        }
        *(uint64_t *)(w_this_00.v + 0x30) = *(uint64_t *)(a1 + 0x30);
        return true;
    }
    return false;
}
