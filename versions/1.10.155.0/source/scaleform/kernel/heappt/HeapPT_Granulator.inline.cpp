// The inline functions and templates of headers that the original's compiler wrote out for HeapPT_Granulator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/heappt/heappt_alloclite.h"
#include "scaleform/kernel/heappt/heappt_granulator.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

template Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>();
template Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>();
template Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>();
template Scaleform::HeapPT::TreeSeg const * Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::FindEqual(unsigned __int64) const;
template Scaleform::HeapPT::TreeSeg const * Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::FindLeEq(unsigned __int64) const;
template Scaleform::HeapPT::TreeSeg * Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::GetFirst();
template Scaleform::HeapPT::TreeSeg * Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::GetNext(Scaleform::HeapPT::TreeSeg *);
template Scaleform::HeapPT::TreeSeg const * Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::GetNext(Scaleform::HeapPT::TreeSeg const *);
template Scaleform::HeapPT::TreeSeg * Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::GetPrev(Scaleform::HeapPT::TreeSeg *);
template Scaleform::HeapPT::TreeSeg const * Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::GetRightmost(Scaleform::HeapPT::TreeSeg const *);
template Scaleform::HeapPT::TreeSeg * Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::Insert(Scaleform::HeapPT::TreeSeg *);
template bool Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::IsEmpty() const;
template void Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::PushBack(Scaleform::HeapPT::TreeSeg *);
template void Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>::PushBack(Scaleform::HeapPT::HdrPage *);
template void Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::PushFront(Scaleform::HeapPT::TreeSeg *);
template void Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::Remove(Scaleform::HeapPT::TreeSeg *);
template void Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>::Remove(Scaleform::HeapPT::HdrPage *);
template void Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::Remove(Scaleform::HeapPT::TreeSeg *, Scaleform::HeapPT::TreeSeg *);
template void Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::Remove(Scaleform::HeapPT::TreeSeg *);
template void Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::SetNext(Scaleform::HeapPT::TreeSeg *, Scaleform::HeapPT::TreeSeg *);
template void Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor>::SetPrev(Scaleform::HeapPT::TreeSeg *, Scaleform::HeapPT::TreeSeg *);
