// The inline functions and templates of headers that the original's compiler wrote out for Render_DrawableImage_Queue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_list.h"
#include "scaleform/render/render_drawableimage_queue.h"

template void Scaleform::Destruct<Scaleform::Render::DICommand>(Scaleform::Render::DICommand *);
template Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>();
template void Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::Clear();
template Scaleform::Render::DIQueuePage * Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::GetFirst();
template Scaleform::Render::DIQueuePage * Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::GetLast();
template bool Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::IsNull(Scaleform::Render::DIQueuePage const *) const;
template void Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::PushBack(Scaleform::Render::DIQueuePage *);
template void Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage>::PushListToBack(Scaleform::List<Scaleform::Render::DIQueuePage, Scaleform::Render::DIQueuePage> &);
template void Scaleform::ListNode<Scaleform::Render::DIQueuePage>::RemoveNode();
