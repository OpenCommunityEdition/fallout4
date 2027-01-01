// The inline functions and templates of headers that the original's compiler wrote out for Render_Context.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) ContextLock; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) EntryTable; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) LinearHeap; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Entry; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) RenderNotify; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) EntryRef; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { struct __declspec(dllexport) SnapshotPage; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { struct __declspec(dllexport) EntryListAccessor; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) EntryChange; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) ContextCaptureNotify; } } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Context; } } }

#include <new>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_context.local.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock>::Ptr(Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock> &);
template Scaleform::Render::ContextImpl::EntryChange * Scaleform::Construct<Scaleform::Render::ContextImpl::EntryChange>(void *);
template Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::ContextImpl::Entry::PropagateNode *>::DepthUpdateArrayPOD(Scaleform::MemoryHeap *, Scaleform::Render::ContextImpl::Entry::PropagateNode *);
template Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::List2();
template Scaleform::List<Scaleform::Render::ContextImpl::EntryPage, Scaleform::Render::ContextImpl::EntryPageBase>::List();
template Scaleform::List<Scaleform::Render::ContextImpl::RTHandle::HandleData, Scaleform::Render::ContextImpl::RTHandle::HandleData>::List();
template Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode>::List();
template Scaleform::List<Scaleform::Render::ContextImpl::Entry::PropagateNode, Scaleform::Render::ContextImpl::Entry::PropagateNode>::List();
template Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage>::List();
template Scaleform::List<Scaleform::Render::ContextImpl::ContextCaptureNotify, Scaleform::Render::ContextImpl::ContextCaptureNotify>::List();
template Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::PagedItemBuffer();
template Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock>::Ptr();
template Scaleform::RefCountBase<Scaleform::Render::ContextImpl::RTHandle::HandleData, 69>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ContextImpl::ContextLock, 69>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 69>::RefCountBaseStatImpl();
template Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::ContextImpl::Entry::PropagateNode *>::~DepthUpdateArrayPOD();
template Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::~PagedItemBuffer();
template Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::ContextImpl::RTHandle::HandleData, 69>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ContextImpl::ContextLock, 69>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 69>::~RefCountBaseStatImpl();
template void * Scaleform::NewOverrideBase<69>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 69>::operator new(unsigned __int64);
template void Scaleform::NewOverrideBase<69>::operator delete(void *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 69>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData> const & Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::operator=(Scaleform::Render::ContextImpl::RTHandle::HandleData &);
template Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock> const & Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock>::operator=(Scaleform::Render::ContextImpl::ContextLock &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock>, Scaleform::Render::ContextImpl::ContextLock *>;
template Scaleform::Render::ContextImpl::ContextLock * Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock>::operator->() const;
template Scaleform::Render::ContextImpl::EntryChange * Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::AddItem();
template void Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::Clear();
template void Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode>::Clear();
template void Scaleform::List<Scaleform::Render::ContextImpl::Entry::PropagateNode, Scaleform::Render::ContextImpl::Entry::PropagateNode>::Clear();
template struct Emit<void (Scaleform::Render::ContextImpl::Entry::PropagateNode::*)(), &Scaleform::Render::ContextImpl::Entry::PropagateNode::Clear>;
template Scaleform::Render::ContextImpl::Entry::PropagateNode * Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::ContextImpl::Entry::PropagateNode *>::Get(unsigned int) const;
template unsigned int Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::ContextImpl::Entry::PropagateNode *>::GetDepthUsed() const;
template Scaleform::Render::ContextImpl::Entry * Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::GetFirst();
template Scaleform::Render::ContextImpl::RenderNotify::ContextNode * Scaleform::List<Scaleform::Render::ContextImpl::RenderNotify::ContextNode, Scaleform::Render::ContextImpl::RenderNotify::ContextNode>::GetFirst();
template Scaleform::Render::ContextImpl::EntryPage * Scaleform::List<Scaleform::Render::ContextImpl::EntryPage, Scaleform::Render::ContextImpl::EntryPageBase>::GetFirst();
template Scaleform::Render::ContextImpl::RTHandle::HandleData * Scaleform::List<Scaleform::Render::ContextImpl::RTHandle::HandleData, Scaleform::Render::ContextImpl::RTHandle::HandleData>::GetFirst();
template Scaleform::Render::ContextImpl::Snapshot::HeapNode * Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode>::GetFirst();
template Scaleform::Render::ContextImpl::Entry::PropagateNode * Scaleform::List<Scaleform::Render::ContextImpl::Entry::PropagateNode, Scaleform::Render::ContextImpl::Entry::PropagateNode>::GetFirst();
template Scaleform::Render::ContextImpl::SnapshotPage * Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage>::GetFirst();
template Scaleform::Render::ContextImpl::ContextCaptureNotify * Scaleform::List<Scaleform::Render::ContextImpl::ContextCaptureNotify, Scaleform::Render::ContextImpl::ContextCaptureNotify>::GetFirst();
template Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::Page * Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::GetFirstPage() const;
template Scaleform::Render::ContextImpl::EntryChange & Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::Page::GetItem(unsigned int);
template Scaleform::Render::ContextImpl::Entry * Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::GetLast();
template Scaleform::Render::ContextImpl::Snapshot::HeapNode * Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode>::GetLast();
template Scaleform::Render::ContextImpl::Entry * Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::GetNext(Scaleform::Render::ContextImpl::Entry *);
template Scaleform::Render::ContextImpl::Entry const * Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::GetNext(Scaleform::Render::ContextImpl::Entry const *);
template Scaleform::Render::ContextImpl::SnapshotPage * Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage>::GetNext(Scaleform::Render::ContextImpl::SnapshotPage *);
template Scaleform::Render::ContextImpl::Entry * Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::GetPrev(Scaleform::Render::ContextImpl::Entry *);
template unsigned int Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::Page::GetSize() const;
template bool Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::RenderNotify::ContextNode, Scaleform::Render::ContextImpl::RenderNotify::ContextNode>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::RTHandle::HandleData, Scaleform::Render::ContextImpl::RTHandle::HandleData>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::ContextCaptureNotify, Scaleform::Render::ContextImpl::ContextCaptureNotify>::IsEmpty() const;
template bool Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::IsEmpty() const;
template bool Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::IsNull(Scaleform::Render::ContextImpl::Entry const *) const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::RenderNotify::ContextNode, Scaleform::Render::ContextImpl::RenderNotify::ContextNode>::IsNull(Scaleform::Render::ContextImpl::RenderNotify::ContextNode const *) const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::EntryPage, Scaleform::Render::ContextImpl::EntryPageBase>::IsNull(Scaleform::Render::ContextImpl::EntryPage const *) const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::RTHandle::HandleData, Scaleform::Render::ContextImpl::RTHandle::HandleData>::IsNull(Scaleform::Render::ContextImpl::RTHandle::HandleData const *) const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::Entry::PropagateNode, Scaleform::Render::ContextImpl::Entry::PropagateNode>::IsNull(Scaleform::Render::ContextImpl::Entry::PropagateNode const *) const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage>::IsNull(Scaleform::Render::ContextImpl::SnapshotPage const *) const;
template bool Scaleform::List<Scaleform::Render::ContextImpl::ContextCaptureNotify, Scaleform::Render::ContextImpl::ContextCaptureNotify>::IsNull(Scaleform::Render::ContextImpl::ContextCaptureNotify const *) const;
template void Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::ContextImpl::Entry::PropagateNode *>::Link(unsigned int, Scaleform::Render::ContextImpl::Entry::PropagateNode **, Scaleform::Render::ContextImpl::Entry::PropagateNode *);
template void Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::PushBack(Scaleform::Render::ContextImpl::Entry *);
template void Scaleform::List<Scaleform::Render::ContextImpl::RenderNotify::ContextNode, Scaleform::Render::ContextImpl::RenderNotify::ContextNode>::PushBack(Scaleform::Render::ContextImpl::RenderNotify::ContextNode *);
template void Scaleform::List<Scaleform::Render::ContextImpl::EntryPage, Scaleform::Render::ContextImpl::EntryPageBase>::PushBack(Scaleform::Render::ContextImpl::EntryPage *);
template void Scaleform::List<Scaleform::Render::ContextImpl::RTHandle::HandleData, Scaleform::Render::ContextImpl::RTHandle::HandleData>::PushBack(Scaleform::Render::ContextImpl::RTHandle::HandleData *);
template void Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode>::PushBack(Scaleform::Render::ContextImpl::Snapshot::HeapNode *);
template void Scaleform::List<Scaleform::Render::ContextImpl::Entry::PropagateNode, Scaleform::Render::ContextImpl::Entry::PropagateNode>::PushBack(Scaleform::Render::ContextImpl::Entry::PropagateNode *);
template void Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage>::PushBack(Scaleform::Render::ContextImpl::SnapshotPage *);
template void Scaleform::List<Scaleform::Render::ContextImpl::ContextCaptureNotify, Scaleform::Render::ContextImpl::ContextCaptureNotify>::PushBack(Scaleform::Render::ContextImpl::ContextCaptureNotify *);
template void Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::PushFront(Scaleform::Render::ContextImpl::Entry *);
template void Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::PushListToFront(Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor> &);
template void Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode>::PushListToFront(Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode> &);
template void Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::Remove(Scaleform::Render::ContextImpl::Entry *);
template void Scaleform::ListNode<Scaleform::Render::ContextImpl::RenderNotify::ContextNode>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::ContextImpl::EntryPageBase>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::ContextImpl::RTHandle::HandleData>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::ContextImpl::Snapshot::HeapNode>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::ContextImpl::Entry::PropagateNode>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::ContextImpl::SnapshotPage>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::ContextImpl::ContextCaptureNotify>::RemoveNode();
template void Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::SetNext(Scaleform::Render::ContextImpl::Entry *, Scaleform::Render::ContextImpl::Entry *);
template void Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>::SetPrev(Scaleform::Render::ContextImpl::Entry *, Scaleform::Render::ContextImpl::Entry *);
template void Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>::freePages(bool);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::Render::ContextImpl::Context * a0) { ::new (p) Scaleform::Render::ContextImpl::RenderNotify::ContextNode(a0); }
#pragma inline_depth()
