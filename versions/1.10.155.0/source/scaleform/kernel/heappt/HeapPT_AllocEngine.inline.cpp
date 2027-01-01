// The inline functions and templates of headers that the original's compiler wrote out for HeapPT_AllocEngine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace HeapPT { class __declspec(dllexport) HeapRoot; } }
namespace Scaleform { namespace HeapPT { class __declspec(dllexport) AllocBitSet2; } }

#include "scaleform/kernel/heappt/heappt_allocbitset2.h"
#include "scaleform/kernel/heappt/heappt_allocengine.h"
#include "scaleform/kernel/heappt/heappt_root.h"
#include "scaleform/kernel/sf_heaptypes.h"
#include "scaleform/kernel/sf_list.h"

template Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment>::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment>();
template Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>();
template Scaleform::Heap::HeapSegment * Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment>::GetFirst();
template Scaleform::Heap::HeapSegment const * Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment>::GetFirst() const;
template Scaleform::HeapPT::AllocEngine::TinyBlock * Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>::GetFirst();
template Scaleform::HeapPT::AllocEngine::TinyBlock const * Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>::GetFirst() const;
template bool Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment>::IsNull(Scaleform::Heap::HeapSegment const *) const;
template bool Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>::IsNull(Scaleform::HeapPT::AllocEngine::TinyBlock const *) const;
template void Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>::PushBack(Scaleform::HeapPT::AllocEngine::TinyBlock *);
template void Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment>::PushFront(Scaleform::Heap::HeapSegment *);
template void Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>::PushFront(Scaleform::HeapPT::AllocEngine::TinyBlock *);
template void Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment>::Remove(Scaleform::Heap::HeapSegment *);
template void Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock>::Remove(Scaleform::HeapPT::AllocEngine::TinyBlock *);
