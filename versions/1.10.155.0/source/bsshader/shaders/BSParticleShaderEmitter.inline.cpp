// The inline functions and templates of headers that the original's compiler wrote out for BSParticleShaderEmitter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFlattenedBoneSmartRef;
class __declspec(dllexport) BSParticleShaderProperty;
class __declspec(dllexport) BSFlattenedBoneTree;
class __declspec(dllexport) BSFlattenedBoneRef;

#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/shaders/bsparticleshaderemitter.h"
#include "bsshader/shaders/bsparticleshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>::~BSTArray();
template BSParticleShaderGeometryEmitter::BonePair const & BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSParticleShaderGeometryEmitter::EmissionSource & BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>::Add();
template unsigned int NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode>>>::AddFirstEmpty(NiPointer<NiNode> const &);
template unsigned int BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>::AddUninitialized();
template NiPointer<NiNode> * NiTNewInterface<NiPointer<NiNode>>::Allocate(unsigned int);
template void BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void NiTNewInterface<NiPointer<NiNode>>::Deallocate(NiPointer<NiNode> *);
template void BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSParticleShaderGeometryEmitter::EmissionSource const & BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<NiNode> const & NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode>>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode>>>::GetSize() const;
template struct Emit<unsigned int (*)(unsigned int, unsigned int), &NiMin>;
template struct Emit<int (*)(), &NiRand>;
template bool BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode>>>::SetAt(unsigned int, NiPointer<NiNode> const &);
template unsigned int NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode>>>::SetAtGrow(unsigned int, NiPointer<NiNode> const &);
template void NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode>>>::SetSize(unsigned int);
