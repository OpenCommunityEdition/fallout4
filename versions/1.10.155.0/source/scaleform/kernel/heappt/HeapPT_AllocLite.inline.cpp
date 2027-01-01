// The inline functions and templates of headers that the original's compiler wrote out for HeapPT_AllocLite.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/heappt/heappt_alloclite.h"
#include "scaleform/kernel/sf_radixtree.h"

template Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>();
template Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>();
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::FindBestGrEq(unsigned __int64);
template Scaleform::HeapPT::DualTNode * Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::PullBestGrEq(unsigned __int64);
