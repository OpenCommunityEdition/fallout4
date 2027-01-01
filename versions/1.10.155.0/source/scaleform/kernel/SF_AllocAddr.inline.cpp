// The inline functions and templates of headers that the original's compiler wrote out for SF_AllocAddr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocaddr.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::List();
template Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::RadixTree();
template Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::RadixTree();
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Clear();
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Clear();
template struct Emit<void (*)(Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::AddrAccessor::ClearLinks>;
template struct Emit<void (*)(Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::SizeAccessor::ClearLinks>;
template Scaleform::AllocAddrNode const * Scaleform::RadixTreeMulti<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::FindBestGrEq(unsigned __int64);
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::FindGrEq(unsigned __int64) const;
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::FindGrEq(unsigned __int64) const;
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::FindLeEq(unsigned __int64) const;
template struct Emit<Scaleform::AllocAddrNode * (*)(Scaleform::AllocAddrNode *, unsigned __int64), &Scaleform::AllocAddr::AddrAccessor::GetChild>;
template struct Emit<const Scaleform::AllocAddrNode * (*)(const Scaleform::AllocAddrNode *, unsigned __int64), &Scaleform::AllocAddr::AddrAccessor::GetChild>;
template struct Emit<Scaleform::AllocAddrNode * (*)(Scaleform::AllocAddrNode *, unsigned __int64), &Scaleform::AllocAddr::SizeAccessor::GetChild>;
template struct Emit<const Scaleform::AllocAddrNode * (*)(const Scaleform::AllocAddrNode *, unsigned __int64), &Scaleform::AllocAddr::SizeAccessor::GetChild>;
template struct Emit<Scaleform::AllocAddrNode ** (*)(Scaleform::AllocAddrNode *, unsigned __int64), &Scaleform::AllocAddr::AddrAccessor::GetChildPtr>;
template struct Emit<Scaleform::AllocAddrNode ** (*)(Scaleform::AllocAddrNode *, unsigned __int64), &Scaleform::AllocAddr::SizeAccessor::GetChildPtr>;
template Scaleform::AllocAddrNode * Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::GetFirst();
template struct Emit<unsigned __int64 (*)(const Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::AddrAccessor::GetKey>;
template struct Emit<unsigned __int64 (*)(const Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::SizeAccessor::GetKey>;
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::GetLeftmost(Scaleform::AllocAddrNode const *);
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::GetLeftmost(Scaleform::AllocAddrNode const *);
template struct Emit<Scaleform::AllocAddrNode * (*)(Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::AddrAccessor::GetParent>;
template struct Emit<Scaleform::AllocAddrNode * (*)(Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::SizeAccessor::GetParent>;
template Scaleform::AllocAddrNode const * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::GetRightmost(Scaleform::AllocAddrNode const *);
template Scaleform::AllocAddrNode * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Insert(Scaleform::AllocAddrNode *);
template Scaleform::AllocAddrNode * Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Insert(Scaleform::AllocAddrNode *);
template void Scaleform::RadixTreeMulti<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Insert(Scaleform::AllocAddrNode *);
template bool Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::IsEmpty() const;
template Scaleform::AllocAddrNode * Scaleform::RadixTreeMulti<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::PullBestGrEq(unsigned __int64);
template void Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::PushBack(Scaleform::AllocAddrNode *);
template void Scaleform::List<Scaleform::AllocAddrNode, Scaleform::AllocAddrNode>::Remove(Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Remove(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor>::Remove(Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Remove(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *);
template void Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor>::Remove(Scaleform::AllocAddrNode *);
template struct Emit<void (*)(Scaleform::AllocAddrNode *, unsigned __int64, Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::AddrAccessor::SetChild>;
template struct Emit<void (*)(Scaleform::AllocAddrNode *, unsigned __int64, Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::SizeAccessor::SetChild>;
template struct Emit<void (*)(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::AddrAccessor::SetParent>;
template struct Emit<void (*)(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *), &Scaleform::AllocAddr::SizeAccessor::SetParent>;
