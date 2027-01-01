// The inline functions and templates of headers that the original's compiler wrote out for SF_AllocAddr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocaddr.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

template Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>();
template Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>();
template Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>();
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Clear();
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Clear();
template Scaleform::AllocAddrNode const * Scaleform::RadixTreeMulti<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::FindBestGrEq(unsigned __int64);
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::FindGrEq(unsigned __int64) const;
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::FindGrEq(unsigned __int64) const;
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::FindLeEq(unsigned __int64) const;
template Scaleform::AllocAddrNode * Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::GetFirst();
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::GetLeftmost(Scaleform::AllocAddrNode const *);
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::GetLeftmost(Scaleform::AllocAddrNode const *);
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::GetRightmost(Scaleform::AllocAddrNode const *);
template Scaleform::AllocAddrNode * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Insert(Scaleform::AllocAddrNode *);
template Scaleform::AllocAddrNode * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Insert(Scaleform::AllocAddrNode *);
template bool Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::IsEmpty() const;
template Scaleform::AllocAddrNode * Scaleform::RadixTreeMulti<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::PullBestGrEq(unsigned __int64);
template void Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::PushBack(Scaleform::AllocAddrNode *);
template void Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::Remove(Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Remove(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Remove(Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Remove(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Remove(Scaleform::AllocAddrNode *);
