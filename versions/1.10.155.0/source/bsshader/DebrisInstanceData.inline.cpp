// The inline functions and templates of headers that the original's compiler wrote out for DebrisInstanceData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace NVFlex { class __declspec(dllexport) DebrisInstanceDataOwner; }

#include <functional>
#include <xtr1common>
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsshader/debrisinstancedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::Add<NVFlex::DebrisInstanceData *>(NVFlex::DebrisInstanceData *);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::ConstructItems<NVFlex::DebrisInstanceData *>(unsigned int, unsigned int, NVFlex::DebrisInstanceData *);
template BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::BSTArray();
template NiPointer<NVFlex::DebrisInstanceData>::NiPointer(NVFlex::DebrisInstanceData *);
template NiPointer<NVFlex::DebrisInstanceDataOwner>::NiPointer(NiPointer<NVFlex::DebrisInstanceDataOwner> const &);
template NiPointer<NVFlex::DebrisInstanceDataOwner>::NiPointer();
template BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<NVFlex::DebrisInstanceDataOwner>::~NiPointer();
template NiPointer<NVFlex::DebrisInstanceDataOwner> & NiPointer<NVFlex::DebrisInstanceDataOwner>::operator=(NVFlex::DebrisInstanceDataOwner *);
template struct EmitConversion<NiPointer<NVFlex::DebrisInstanceDataOwner>, NVFlex::DebrisInstanceDataOwner *>;
template NVFlex::DebrisInstanceDataOwner * NiPointer<NVFlex::DebrisInstanceDataOwner>::operator->() const;
template void std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &) const;
template void std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &) const;
template NVFlex::DebrisInstanceDataOwner * NiPointer<NVFlex::DebrisInstanceDataOwner>::Acquire(NVFlex::DebrisInstanceDataOwner *);
template unsigned int BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<NVFlex::DebrisInstanceData> & BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve(unsigned int);
template void NiPointer<NVFlex::DebrisInstanceDataOwner>::Release(NVFlex::DebrisInstanceDataOwner *);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceData>, BSTArrayHeapAllocator>::RemoveLast();
