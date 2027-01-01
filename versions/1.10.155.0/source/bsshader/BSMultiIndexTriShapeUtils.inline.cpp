// The inline functions and templates of headers that the original's compiler wrote out for BSMultiIndexTriShapeUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4X4; }
class __declspec(dllexport) BSMaterialObject;
class __declspec(dllexport) BSMultiIndexTriShape;
class __declspec(dllexport) BSLODMultiIndexTriShape;

#include "bscore/bstarray.h"
#include "bsmain/bsmaterialobject.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bslodmultiindextrishape.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsmultiindextrishapeutils.local.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSMultiIndexTriShapeUtils::DoProcessMultiIndexProjection>(NiAVObject *, BSMultiIndexTriShapeUtils::DoProcessMultiIndexProjection &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSMultiIndexTriShapeUtils::DoProcessShaderProperty>(NiAVObject *, BSMultiIndexTriShapeUtils::DoProcessShaderProperty &);
template BSTArrayConstIterator<NiPointer<NiProperty>>::BSTArrayConstIterator(NiPointer<NiProperty> const *);
template BSTArrayIterator<NiPointer<NiProperty>>::BSTArrayIterator(NiPointer<NiProperty> *);
template NiPointer<BSMultiIndexTriShape>::NiPointer(BSMultiIndexTriShape *);
template BSTArrayConstIterator<NiPointer<NiProperty>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<NiProperty>>::~BSTArrayIterator();
template NiPointer<BSMultiIndexTriShape>::~NiPointer();
template NiPointer<BSMultiIndexTriShape> & NiPointer<BSMultiIndexTriShape>::operator=(BSMultiIndexTriShape *);
template bool BSTArrayConstIterator<NiPointer<NiProperty>>::operator!=(BSTArrayConstIterator<NiPointer<NiProperty>> const &) const;
template struct EmitConversion<NiPointer<BSMultiIndexTriShape>, BSMultiIndexTriShape *>;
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
