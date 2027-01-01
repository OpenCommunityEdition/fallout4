// The inline functions and templates of headers that the original's compiler wrote out for NiPSysMeshEmitter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysMeshEmitter;
class __declspec(dllexport) BSPositionData;
class __declspec(dllexport) NiPSysModifier;
class __declspec(dllexport) NiPoint3;

#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bspositiondata.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void NiBinaryStreamLoadEnum<NiPSysMeshEmitter::InitialVelocityType>(NiBinaryStream &, NiPSysMeshEmitter::InitialVelocityType *);
template void NiBinaryStreamLoadEnum<NiPSysMeshEmitter::MeshEmissionType>(NiBinaryStream &, NiPSysMeshEmitter::MeshEmissionType *);
template void NiBinaryStreamSaveEnum<NiPSysMeshEmitter::InitialVelocityType>(NiBinaryStream &, NiPSysMeshEmitter::InitialVelocityType const &);
template void NiBinaryStreamSaveEnum<NiPSysMeshEmitter::MeshEmissionType>(NiBinaryStream &, NiPSysMeshEmitter::MeshEmissionType const &);
template void NiStreamLoadEnum<NiPSysMeshEmitter::InitialVelocityType>(NiStream &, NiPSysMeshEmitter::InitialVelocityType &);
template void NiStreamLoadEnum<NiPSysMeshEmitter::MeshEmissionType>(NiStream &, NiPSysMeshEmitter::MeshEmissionType &);
template void NiStreamSaveEnum<NiPSysMeshEmitter::InitialVelocityType>(NiStream &, NiPSysMeshEmitter::InitialVelocityType const &);
template void NiStreamSaveEnum<NiPSysMeshEmitter::MeshEmissionType>(NiStream &, NiPSysMeshEmitter::MeshEmissionType const &);
template BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::BSTArray();
template NiPointer<NiGeometry>::NiPointer(NiGeometry *);
template NiPointer<NiGeometry>::NiPointer();
template NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::NiTArray(unsigned int, unsigned int);
template NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::NiTArray(unsigned int, unsigned int);
template NiTObjectArray<NiPointer<BSTriShape>>::NiTObjectArray(unsigned int, unsigned int);
template NiTObjectArray<NiPointer<NiGeometry>>::NiTObjectArray(unsigned int, unsigned int);
template BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<NiGeometry>::~NiPointer();
template NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::~NiTArray();
template NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::~NiTArray();
template NiTObjectArray<NiPointer<BSTriShape>>::~NiTObjectArray();
template NiTObjectArray<NiPointer<NiGeometry>>::~NiTObjectArray();
template NiPointer<NiGeometry> & NiPointer<NiGeometry>::operator=(NiPointer<NiGeometry> const &);
template bool NiPointer<BSTriShape>::operator==(NiPointer<BSTriShape> const &) const;
template bool NiPointer<NiGeometry>::operator==(NiPointer<NiGeometry> const &) const;
template bool NiPointer<BSTriShape>::operator!=(NiPointer<BSTriShape> const &) const;
template bool NiPointer<NiGeometry>::operator!=(NiPointer<NiGeometry> const &) const;
template BSTArray<float, BSTArrayHeapAllocator> & BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiGeometry * NiPointer<NiGeometry>::Acquire(NiGeometry *);
template unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::Add(NiPointer<BSTriShape> const &);
template unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::AddFirstEmpty(NiPointer<BSTriShape> const &);
template unsigned int NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::AddFirstEmpty(NiPointer<NiGeometry> const &);
template NiPointer<BSTriShape> * NiTNewInterface<NiPointer<BSTriShape>>::Allocate(unsigned int);
template NiPointer<NiGeometry> * NiTNewInterface<NiPointer<NiGeometry>>::Allocate(unsigned int);
template struct Emit<float (*)(float), &BSFastInvSqrt>;
template struct Emit<float (*)(float), &BSFastSqrt>;
template void BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void NiTNewInterface<NiPointer<BSTriShape>>::Deallocate(NiPointer<BSTriShape> *);
template void NiTNewInterface<NiPointer<NiGeometry>>::Deallocate(NiPointer<NiGeometry> *);
template void BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTArray<float, BSTArrayHeapAllocator> const & BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::GetSize() const;
template struct Emit<float (*)(), &NiSymmetricRandom>;
template struct Emit<float (*)(), &NiUnitRandom>;
template void NiPointer<NiGeometry>::Release(NiGeometry *);
template void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::SetAt(unsigned int, NiPointer<BSTriShape> const &);
template void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::SetAt(unsigned int, NiPointer<NiGeometry> const &);
template unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::SetAtGrow(unsigned int, NiPointer<BSTriShape> const &);
template unsigned int NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::SetAtGrow(unsigned int, NiPointer<NiGeometry> const &);
template bool BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>::SetSize(unsigned int);
template void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::SetSize(unsigned int);
