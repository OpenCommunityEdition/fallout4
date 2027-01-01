// The inline functions and templates of headers that the original's compiler wrote out for HeapPT_AllocLite.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/heappt/heappt_alloclite.h"
#include "scaleform/kernel/sf_radixtree.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::RadixTree();
template Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::RadixTree();
template struct Emit<void (*)(Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::AddrAccessor::ClearLinks>;
template struct Emit<void (*)(Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::SizeAccessor::ClearLinks>;
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::FindBestGrEq(unsigned __int64);
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::FindGrEq(unsigned __int64) const;
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::FindGrEq(unsigned __int64) const;
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::FindLeEq(unsigned __int64) const;
template struct Emit<Scaleform::HeapPT::DualTNode * (*)(Scaleform::HeapPT::DualTNode *, unsigned __int64), &Scaleform::HeapPT::AllocLite::AddrAccessor::GetChild>;
template struct Emit<const Scaleform::HeapPT::DualTNode * (*)(const Scaleform::HeapPT::DualTNode *, unsigned __int64), &Scaleform::HeapPT::AllocLite::AddrAccessor::GetChild>;
template struct Emit<Scaleform::HeapPT::DualTNode * (*)(Scaleform::HeapPT::DualTNode *, unsigned __int64), &Scaleform::HeapPT::AllocLite::SizeAccessor::GetChild>;
template struct Emit<const Scaleform::HeapPT::DualTNode * (*)(const Scaleform::HeapPT::DualTNode *, unsigned __int64), &Scaleform::HeapPT::AllocLite::SizeAccessor::GetChild>;
template struct Emit<Scaleform::HeapPT::DualTNode ** (*)(Scaleform::HeapPT::DualTNode *, unsigned __int64), &Scaleform::HeapPT::AllocLite::AddrAccessor::GetChildPtr>;
template struct Emit<Scaleform::HeapPT::DualTNode ** (*)(Scaleform::HeapPT::DualTNode *, unsigned __int64), &Scaleform::HeapPT::AllocLite::SizeAccessor::GetChildPtr>;
template struct Emit<unsigned __int64 (*)(const Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::AddrAccessor::GetKey>;
template struct Emit<unsigned __int64 (*)(const Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::SizeAccessor::GetKey>;
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::GetLeftmost(Scaleform::HeapPT::DualTNode const *);
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::GetLeftmost(Scaleform::HeapPT::DualTNode const *);
template struct Emit<Scaleform::HeapPT::DualTNode * (*)(Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::AddrAccessor::GetParent>;
template struct Emit<Scaleform::HeapPT::DualTNode * (*)(Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::SizeAccessor::GetParent>;
template Scaleform::HeapPT::DualTNode const * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::GetRightmost(Scaleform::HeapPT::DualTNode const *);
template Scaleform::HeapPT::DualTNode * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::Insert(Scaleform::HeapPT::DualTNode *);
template Scaleform::HeapPT::DualTNode * Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::Insert(Scaleform::HeapPT::DualTNode *);
template void Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::Insert(Scaleform::HeapPT::DualTNode *);
template Scaleform::HeapPT::DualTNode * Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::PullBestGrEq(unsigned __int64);
template void Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::Remove(Scaleform::HeapPT::DualTNode *, Scaleform::HeapPT::DualTNode *);
template void Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor>::Remove(Scaleform::HeapPT::DualTNode *);
template void Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::Remove(Scaleform::HeapPT::DualTNode *, Scaleform::HeapPT::DualTNode *);
template void Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor>::Remove(Scaleform::HeapPT::DualTNode *);
template struct Emit<void (*)(Scaleform::HeapPT::DualTNode *, unsigned __int64, Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::AddrAccessor::SetChild>;
template struct Emit<void (*)(Scaleform::HeapPT::DualTNode *, unsigned __int64, Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::SizeAccessor::SetChild>;
template struct Emit<void (*)(Scaleform::HeapPT::DualTNode *, Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::AddrAccessor::SetParent>;
template struct Emit<void (*)(Scaleform::HeapPT::DualTNode *, Scaleform::HeapPT::DualTNode *), &Scaleform::HeapPT::AllocLite::SizeAccessor::SetParent>;
