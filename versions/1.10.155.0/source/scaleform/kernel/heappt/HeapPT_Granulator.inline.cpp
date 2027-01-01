// The inline functions and templates of headers that the original's compiler wrote out for HeapPT_Granulator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/heappt/heappt_alloclite.h"
#include "scaleform/kernel/heappt/heappt_granulator.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

template Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>();
template Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor>();
template void Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>::PushBack(Scaleform::HeapPT::HdrPage *);
template void Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage>::Remove(Scaleform::HeapPT::HdrPage *);
