// The inline functions and templates of headers that the original's compiler wrote out for Render_Queue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) RQCacheInterface; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueItem; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQEmitBuffer; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQPrepareBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueue; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueProcessor; } }

#include <new>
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

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::Render::RenderQueue * a0, unsigned int a1) { ::new (p) Scaleform::Render::RenderQueue::Iterator(a0, a1); }
#pragma inline_depth()
