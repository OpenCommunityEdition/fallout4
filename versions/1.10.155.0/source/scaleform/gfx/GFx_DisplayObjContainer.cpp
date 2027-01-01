#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_playerimpl.h"

namespace Scaleform { namespace GFx {

MemoryHeap *DisplayObjContainer::GetMovieHeap() const {
    return pASRoot->GetMovieImpl()->pHeap;
}

}}  // namespace Scaleform::GFx
