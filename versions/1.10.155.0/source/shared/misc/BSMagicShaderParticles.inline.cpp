// The inline functions and templates of headers that the original's compiler wrote out for BSMagicShaderParticles.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiExtraDataContainer;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) BSXFlags;
class __declspec(dllexport) BSPositionData;
class __declspec(dllexport) NiPSysMeshEmitter;
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) BSTriShape;
class __declspec(dllexport) NiParticleSystem;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsxflags.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bspositiondata.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshemitter.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::Add<NiExtraData *>(NiExtraData *);
template NiExtraDataContainer * BSAtomicCompareExchange<NiExtraDataContainer *>(NiExtraDataContainer *volatile *, NiExtraDataContainer *, NiExtraDataContainer *);
template NiExtraDataContainer * BSAtomicCompareExchange<NiExtraDataContainer *>(NiExtraDataContainer *volatile *, NiExtraDataContainer *, NiExtraDataContainer *, BSIntToType<8>);
template void BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::ConstructItems<NiPSysMeshEmitter *const &>(unsigned int, unsigned int, NiPSysMeshEmitter *const &);
template void BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::ConstructItems<NiExtraData *>(unsigned int, unsigned int, NiExtraData *);
template BSXFlags * NiObjectNET::GetOrCreateExtraDataType<BSXFlags>();
template BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<NiPSysMeshEmitter *>::BSTArrayConstIterator(NiPSysMeshEmitter *const *);
template BSTArrayIterator<NiPSysMeshEmitter *>::BSTArrayIterator(NiPSysMeshEmitter **);
template NiPointer<BSTriShape>::NiPointer(BSTriShape *);
template NiPointer<NiExtraData>::NiPointer(NiExtraData *);
template BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPSysMeshEmitter *>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPSysMeshEmitter *>::~BSTArrayIterator();
template NiPointer<NiExtraData>::~NiPointer();
template bool BSTArrayConstIterator<NiPSysMeshEmitter *>::operator!=(BSTArrayConstIterator<NiPSysMeshEmitter *> const &) const;
template struct EmitConversion<NiPointer<NiExtraData>, NiExtraData *>;
template NiPSysMeshEmitter *& BSTArrayIterator<NiPSysMeshEmitter *>::operator*() const;
template BSTArrayIterator<NiPSysMeshEmitter *> & BSTArrayIterator<NiPSysMeshEmitter *>::operator++();
template NiExtraData * NiPointer<NiExtraData>::Acquire(NiExtraData *);
template unsigned int BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::Add(NiPSysMeshEmitter *const &);
template unsigned int BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<NiExtraData> const & BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<BSTriShape> const & NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::GetEffectiveSize() const;
template bool BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void NiPointer<NiExtraData>::Release(NiExtraData *);
template void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::RemoveAll();
template BSTArrayIterator<NiPSysMeshEmitter *> BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPSysMeshEmitter *> BSTArray<NiPSysMeshEmitter *, BSTArrayHeapAllocator>::end();
