// The inline functions and templates of headers that the original's compiler wrote out for bhkNiTriStripsShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkNiTriStripsShape;
class __declspec(dllexport) hkNiTriStripsShape;
class __declspec(dllexport) hkNiTriStripsShapeCinfo;
class __declspec(dllexport) NiTriStripsData;
class __declspec(dllexport) NiGeometryData;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationutilfunctions.h"
#include "bshavokmigration/bhknitristripsshape.local.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
// template void NiBinaryStreamLoad<bhkVector4>(NiBinaryStream &, bhkVector4 *, unsigned int);
#ifndef BETAVERSION
template void NiStreamLoadBinary<bhkVector4>(NiStream &, bhkVector4 &);
#endif
template NiPointer<NiTriStripsData>::NiPointer();
#ifndef BETAVERSION
template NiTLargeArray<hkNiTriStripsData, NiTMallocInterface<hkNiTriStripsData>>::NiTLargeArray(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template NiTLargePrimitiveArray<hkNiTriStripsData>::NiTLargePrimitiveArray(unsigned int, unsigned int);
#endif
template NiPointer<NiTriStripsData>::~NiPointer();
#ifndef BETAVERSION
template NiTLargeArray<hkNiTriStripsData, NiTMallocInterface<hkNiTriStripsData>>::~NiTLargeArray();
#endif
#ifndef BETAVERSION
template NiTLargePrimitiveArray<hkNiTriStripsData>::~NiTLargePrimitiveArray();
#endif
template NiPointer<NiTriStripsData> & NiPointer<NiTriStripsData>::operator=(NiPointer<NiTriStripsData> const &);
template NiPointer<NiTriStripsData> & NiPointer<NiTriStripsData>::operator=(NiTriStripsData *);
template bool NiPointer<NiTriStripsData>::operator==(NiPointer<NiTriStripsData> const &) const;
template struct EmitConversion<NiGeometryData::TConstPtrAllocation<NiColorA>, bool>;
template struct EmitConversion<NiGeometryData::TConstPtrAllocation<NiPoint2>, bool>;
template NiTriStripsData * NiPointer<NiTriStripsData>::Acquire(NiTriStripsData *);
#ifndef BETAVERSION
template unsigned int NiTLargeArray<hkNiTriStripsData, NiTMallocInterface<hkNiTriStripsData>>::Add(hkNiTriStripsData const &);
#endif
#ifndef BETAVERSION
template hkNiTriStripsData * NiTMallocInterface<hkNiTriStripsData>::Allocate(unsigned int);
#endif
#ifndef BETAVERSION
template void NiTMallocInterface<hkNiTriStripsData>::Deallocate(hkNiTriStripsData *);
#endif
template struct Emit<const NiGeometryData::TPtrAllocation<NiColorA> & (NiGeometryData::*)(), &NiGeometryData::GetColors>;
#ifndef BETAVERSION
template unsigned int NiTLargeArray<hkNiTriStripsData, NiTMallocInterface<hkNiTriStripsData>>::GetGrowBy() const;
#endif
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint2> & (NiGeometryData::*)(), &NiGeometryData::GetTextures>;
template void NiPointer<NiTriStripsData>::Release(NiTriStripsData *);
#ifndef BETAVERSION
template unsigned int NiTLargeArray<hkNiTriStripsData, NiTMallocInterface<hkNiTriStripsData>>::SetAtGrow(unsigned int, hkNiTriStripsData const &);
#endif
#endif
