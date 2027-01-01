// The inline functions and templates of headers that the original's compiler wrote out for NiPick.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::NiTArray(unsigned int, unsigned int);
template NiTScrapArray<NiPick::Record *>::NiTScrapArray(unsigned int, unsigned int);
template NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::~NiTArray();
template NiTScrapArray<NiPick::Record *>::~NiTScrapArray();
template NiPick::Record ** NiTScrapHeapInterface<NiPick::Record *>::Allocate(unsigned int);
template void NiTScrapHeapInterface<NiPick::Record *>::Deallocate(NiPick::Record **);
template void NiTScrapHeapInterface<NiPick::Record>::Deallocate(NiPick::Record *);
template struct Emit<float (NiPick::Record::*)() const, &NiPick::Record::GetDistance>;
template struct Emit<unsigned int (NiPick::Results::*)() const, &NiPick::Results::GetEffectiveSize>;
template unsigned int NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::GetSize() const;
template struct Emit<void (NiPick::Record::*)(NiAVObject *), &NiPick::Record::Initialize>;
template void NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::RemoveAll();
template void NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::SetAt(unsigned int, NiPick::Record *const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, unsigned int a1) { ::new (p) NiPick::Results(a0, a1); }
void EmitCall2(NiPick::Results *p) { p->NiPick::Results::~Results(); }
#pragma inline_depth()
