// The inline functions and templates of headers that the original's compiler wrote out for Render_DrawableImage_Queue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommandContext; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DICommandSet; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DIQueuePage; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DISourceImages; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DrawableImage; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DICommandQueue; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_drawableimage_queue.h"
#include "scaleform/render/render_sync.h"
#include "scaleform/render/render_types2d.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::Ptr<Scaleform::Render::DrawableImage>::Ptr(Scaleform::Ptr<Scaleform::Render::DrawableImage> &);
template Scaleform::Render::Rect<float>::operator Scaleform::Render::Rect<int>() const;
template void Scaleform::Destruct<Scaleform::Render::DICommand>(Scaleform::Render::DICommand *);
template Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::List();
template Scaleform::Ptr<Scaleform::Render::DrawableImage>::Ptr();
template Scaleform::Ptr<Scaleform::Render::DICommandQueue::ExecuteCommand>::Ptr(Scaleform::Render::DICommandQueue::ExecuteCommand &);
template Scaleform::RefCountBase<Scaleform::Render::DICommandQueue, 2>::RefCountBase();
template Scaleform::Ptr<Scaleform::Render::DICommandQueue::ExecuteCommand>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::DICommandQueue, 2>::~RefCountBase();
template bool Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator!=(Scaleform::Ptr<Scaleform::Render::DrawableImage> const &) const;
template Scaleform::Render::DICommandQueue::ExecuteCommand * Scaleform::Ptr<Scaleform::Render::DICommandQueue::ExecuteCommand>::operator->() const;
template void Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::Clear();
template Scaleform::Render::DIQueuePage * Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::GetFirst();
template Scaleform::Render::DIQueuePage * Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::GetLast();
template Scaleform::Render::DrawableImage * Scaleform::Ptr<Scaleform::Render::DrawableImage>::GetPtr() const;
template bool Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::IsNull(Scaleform::Render::DIQueuePage const *) const;
template void Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::PushBack(Scaleform::Render::DIQueuePage *);
template void Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::PushListToBack(Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage> &);
template void Scaleform::ListNode<Scaleform::Render::DIQueuePage>::RemoveNode();
template struct Emit<void (Scaleform::Render::DICommandQueue::ExecuteCommand::*)(), &Scaleform::Render::DICommandQueue::ExecuteCommand::WaitDoneAndReset>;
