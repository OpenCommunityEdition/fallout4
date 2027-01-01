// The inline functions and templates of headers that the original's compiler wrote out for DebrisInstanceGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace NVFlex { class __declspec(dllexport) DebrisInstanceGroup; }
namespace NVFlex { class __declspec(dllexport) DebrisInstanceNode; }
class __declspec(dllexport) BSShader;
class __declspec(dllexport) NiAVObject;
namespace NVFlex { class __declspec(dllexport) DebrisInstanceGroupPass; }

#include <functional>
#include <xmemory0>
#include <xtr1common>
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/debrisinstancedata.h"
#include "bsshader/debrisinstancegroup.h"
#include "bsshader/debrisinstancenode.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::Add<NVFlex::DebrisInstanceNode *>(NVFlex::DebrisInstanceNode *);
template void BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<NVFlex::DebrisData const &>(unsigned int, unsigned int, NVFlex::DebrisData const &);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::ConstructItems<NVFlex::DebrisInstanceNode *>(unsigned int, unsigned int, NVFlex::DebrisInstanceNode *);
template unsigned int Find<NiPointer<NVFlex::DebrisInstanceNode>, ArrayEqualFunctor<NiPointer<NVFlex::DebrisInstanceNode>, NVFlex::DebrisInstanceNode *>, BSTArrayHeapAllocator, NVFlex::DebrisInstanceNode *>(BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator> const &, NVFlex::DebrisInstanceNode *const &, unsigned int, ArrayEqualFunctor<NiPointer<NVFlex::DebrisInstanceNode>, NVFlex::DebrisInstanceNode *> const &);
template unsigned int Find<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator, NVFlex::DebrisInstanceNode *>(BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator> const &, NVFlex::DebrisInstanceNode *const &);
template BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> & std::forward<BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &>(BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &);
template NVFlex::DebrisInstanceNode & std::forward<NVFlex::DebrisInstanceNode &>(NVFlex::DebrisInstanceNode &);
template BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const & std::forward<BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &>(BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &);
template BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<NVFlex::DebrisInstanceNode>>::BSTArrayConstIterator(NiPointer<NVFlex::DebrisInstanceNode> const *);
template BSTArrayIterator<NiPointer<NVFlex::DebrisInstanceNode>>::BSTArrayIterator(NiPointer<NVFlex::DebrisInstanceNode> *);
template NiPointer<NVFlex::DebrisInstanceData>::NiPointer(NiPointer<NVFlex::DebrisInstanceData> const &);
template NiPointer<NVFlex::DebrisInstanceData>::NiPointer();
template NiPointer<NVFlex::DebrisInstanceNode>::NiPointer(NiPointer<NVFlex::DebrisInstanceNode> const &);
template std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<NVFlex::DebrisInstanceNode>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<NVFlex::DebrisInstanceNode>>::~BSTArrayIterator();
template NiPointer<NVFlex::DebrisInstanceData>::~NiPointer();
template std::_Func_base<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSShaderProperty::RenderPassArray * ()>::~function();
template std::function<void (BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &)>::~function();
template std::function<void (BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &)>::~function();
template std::function<void (unsigned int)>::~function();
template std::function<bool (NVFlex::DebrisInstanceNode &)>::~function();
template NiPointer<NVFlex::DebrisInstanceData> & NiPointer<NVFlex::DebrisInstanceData>::operator=(NiPointer<NVFlex::DebrisInstanceData> const &);
template NiPointer<NVFlex::DebrisInstanceData> & NiPointer<NVFlex::DebrisInstanceData>::operator=(NVFlex::DebrisInstanceData *);
template NiPointer<NVFlex::DebrisInstanceGroupPass> & NiPointer<NVFlex::DebrisInstanceGroupPass>::operator=(NVFlex::DebrisInstanceGroupPass *);
template bool NiPointer<NVFlex::DebrisInstanceNode>::operator==(NVFlex::DebrisInstanceNode *) const;
template bool BSTArrayConstIterator<NiPointer<NVFlex::DebrisInstanceNode>>::operator!=(BSTArrayConstIterator<NiPointer<NVFlex::DebrisInstanceNode>> const &) const;
template NVFlex::DebrisData const & BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int) const;
template NiPointer<NVFlex::DebrisInstanceNode> const & BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<NVFlex::DebrisInstanceData>, NVFlex::DebrisInstanceData *>;
template struct EmitConversion<NiPointer<NVFlex::DebrisInstanceGroupPass>, NVFlex::DebrisInstanceGroupPass *>;
template NVFlex::DebrisInstanceData * NiPointer<NVFlex::DebrisInstanceData>::operator->() const;
template NVFlex::DebrisInstanceGroupPass * NiPointer<NVFlex::DebrisInstanceGroupPass>::operator->() const;
template NiPointer<NVFlex::DebrisInstanceNode> & BSTArrayIterator<NiPointer<NVFlex::DebrisInstanceNode>>::operator*() const;
template NVFlex::DebrisInstanceNode & NiPointer<NVFlex::DebrisInstanceNode>::operator*() const;
template BSTArrayIterator<NiPointer<NVFlex::DebrisInstanceNode>> & BSTArrayIterator<NiPointer<NVFlex::DebrisInstanceNode>>::operator++();
template bool ArrayEqualFunctor<NiPointer<NVFlex::DebrisInstanceNode>, NVFlex::DebrisInstanceNode *>::operator()(NiPointer<NVFlex::DebrisInstanceNode> const &, NVFlex::DebrisInstanceNode *const &) const;
template BSShaderProperty::RenderPassArray * std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()() const;
template void std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(unsigned int) const;
template bool std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(NVFlex::DebrisInstanceNode &) const;
template NVFlex::DebrisInstanceData * NiPointer<NVFlex::DebrisInstanceData>::Acquire(NVFlex::DebrisInstanceData *);
template NVFlex::DebrisInstanceGroupPass * NiPointer<NVFlex::DebrisInstanceGroupPass>::Acquire(NVFlex::DebrisInstanceGroupPass *);
template unsigned int BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(NVFlex::DebrisData const &);
template unsigned int BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void NiPointer<NVFlex::DebrisInstanceData>::Release(NVFlex::DebrisInstanceData *);
template void NiPointer<NVFlex::DebrisInstanceGroupPass>::Release(NVFlex::DebrisInstanceGroupPass *);
template void BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSShaderProperty::RenderPassArray *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<void, BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<void, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<bool, NVFlex::DebrisInstanceNode &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayIterator<NiPointer<NVFlex::DebrisInstanceNode>> BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<NVFlex::DebrisInstanceNode>> BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>::end();
template BSGeometry * NiPointer<BSGeometry>::getPtr() const;
template NVFlex::DebrisInstanceNode * NiPointer<NVFlex::DebrisInstanceNode>::getPtr() const;
