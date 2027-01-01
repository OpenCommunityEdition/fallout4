// The inline functions and templates of headers that the original's compiler wrote out for Render_Queue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) RQCacheInterface; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueItem; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQEmitBuffer; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQPrepareBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueue; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueProcessor; } }

#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_queue.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (Scaleform::Render::RenderQueue::Iterator::*)(const Scaleform::Render::RenderQueue::Iterator &), &Scaleform::Render::RenderQueue::Iterator::operator=>;
template struct Emit<bool (Scaleform::Render::RenderQueue::Iterator::*)(const Scaleform::Render::RenderQueue::Iterator &) const, &Scaleform::Render::RenderQueue::Iterator::operator!=>;
template struct Emit<Scaleform::Render::RenderQueueItem * (Scaleform::Render::RenderQueue::Iterator::*)() const, &Scaleform::Render::RenderQueue::Iterator::GetItem>;
