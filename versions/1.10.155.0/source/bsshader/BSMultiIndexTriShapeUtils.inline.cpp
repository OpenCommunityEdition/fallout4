// The inline functions and templates of headers that the original's compiler wrote out for BSMultiIndexTriShapeUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4X4; }
class __declspec(dllexport) BSMultiIndexTriShape;

#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bsshader/bsmultiindextrishapeutils.local.h"
#endif

template BSTArrayConstIterator<NiPointer<NiProperty>>::BSTArrayConstIterator(NiPointer<NiProperty> const *);
template BSTArrayIterator<NiPointer<NiProperty>>::BSTArrayIterator(NiPointer<NiProperty> *);
template NiPointer<BSMultiIndexTriShape>::NiPointer(BSMultiIndexTriShape *);
template BSTArrayConstIterator<NiPointer<NiProperty>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<NiProperty>>::~BSTArrayIterator();
template NiPointer<BSMultiIndexTriShape>::~NiPointer();
template NiPointer<BSMultiIndexTriShape> & NiPointer<BSMultiIndexTriShape>::operator=(BSMultiIndexTriShape *);
template bool BSTArrayConstIterator<NiPointer<NiProperty>>::operator!=(BSTArrayConstIterator<NiPointer<NiProperty>> const &) const;
template BSMultiIndexTriShape * NiPointer<BSMultiIndexTriShape>::operator->() const;
template BSShaderProperty * NiPointer<BSShaderProperty>::operator->() const;
template NiPointer<NiProperty> & BSTArrayIterator<NiPointer<NiProperty>>::operator*() const;
template BSTArrayIterator<NiPointer<NiProperty>> & BSTArrayIterator<NiPointer<NiProperty>>::operator++();
template BSMultiIndexTriShape * NiPointer<BSMultiIndexTriShape>::Acquire(BSMultiIndexTriShape *);
template void NiPointer<BSMultiIndexTriShape>::Release(BSMultiIndexTriShape *);
template BSTArrayIterator<NiPointer<NiProperty>> BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<NiProperty>> BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::end();
template NiProperty * NiPointer<NiProperty>::getPtr() const;

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::ForEach<BSMultiIndexTriShapeUtils::DoSetShaderProperty>(BSMultiIndexTriShapeUtils::DoSetShaderProperty &);
#endif
