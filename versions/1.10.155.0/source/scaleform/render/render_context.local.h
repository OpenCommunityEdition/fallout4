#pragma once
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_context.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; class EntryChange; class Snapshot; struct EntryListAccessor; struct SnapshotPage; }}}

namespace Scaleform {

namespace Render {

namespace ContextImpl {

class Snapshot : public Scaleform::ListNode<Scaleform::Render::ContextImpl::Snapshot>, public Scaleform::NewOverrideBase<69> {
public:
    struct HeapNode : public Scaleform::ListNode<Scaleform::Render::ContextImpl::Snapshot::HeapNode>, public Scaleform::NewOverrideBase<69> {
        HeapNode(Scaleform::MemoryHeap *);
        Scaleform::Render::LinearHeap ChangeHeap;  // 0x10
    };
    Snapshot(Scaleform::Render::ContextImpl::Context *, Scaleform::MemoryHeap *);
    ~Snapshot();
    Scaleform::Render::ContextImpl::EntryChange * AddChangeItem(Scaleform::Render::ContextImpl::Entry *, unsigned int);
    void FreeChangeItem(Scaleform::Render::ContextImpl::EntryChange *);
    Scaleform::Render::LinearHeap & GetChangeHeap();
    void AddToPropagate(Scaleform::Render::ContextImpl::Entry *);
    void RemoveFromPropagate(Scaleform::Render::ContextImpl::Entry *);
    void Merge(Scaleform::Render::ContextImpl::Snapshot *);
    Scaleform::Render::ContextImpl::Context * pContext;  // 0x10
    Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage> SnapshotPages;  // 0x18
    Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63> Changes;  // 0x28
    Scaleform::Render::ContextImpl::EntryChange * pFreeChangeNodes;  // 0x38
    Scaleform::List<Scaleform::Render::ContextImpl::Entry::PropagateNode, Scaleform::Render::ContextImpl::Entry::PropagateNode> PropagateEntrys;  // 0x40
    Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor> DestroyedNodes;  // 0x50
    bool ForceUpdateImagesFlag;  // 0x88
    Scaleform::List<Scaleform::Render::ContextImpl::Snapshot::HeapNode, Scaleform::Render::ContextImpl::Snapshot::HeapNode> Heaps;  // 0x90
};

}  // namespace ContextImpl

}  // namespace Render

}  // namespace Scaleform
