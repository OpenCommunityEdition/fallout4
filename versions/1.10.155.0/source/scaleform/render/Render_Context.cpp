#include "scaleform/kernel/sf_list.h"
#include "scaleform/render/render_context.local.h"

namespace Scaleform { namespace Render { namespace ContextImpl {

LinearHeap &Snapshot::GetChangeHeap() {
    return Heaps.GetFirst()->ChangeHeap;
}

}}}  // namespace Scaleform::Render::ContextImpl
