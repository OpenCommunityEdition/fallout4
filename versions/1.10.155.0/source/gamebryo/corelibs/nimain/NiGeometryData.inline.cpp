// The inline functions and templates of headers that the original's compiler wrote out for NiGeometryData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) NiBlendWeights;
class __declspec(dllexport) NiBound;
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) NiGeometryData;
class __declspec(dllexport) NiAdditionalGeometryData;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) NiPoint3;

#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nigeometrydataiterators.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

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

template NiPointer<NiAdditionalGeometryData>::NiPointer(NiAdditionalGeometryData *);
template NiGeometryData::TConstPtrAccessor<NiColorA>::TConstPtrAccessor(NiGeometryData::TConstPtrAllocation<NiColorA> const &);
template NiGeometryData::TConstPtrAccessor<NiColorA>::TConstPtrAccessor();
template NiGeometryData::TConstPtrAccessor<NiPoint2>::TConstPtrAccessor(NiGeometryData::TConstPtrAllocation<NiPoint2> const &);
template NiGeometryData::TConstPtrAccessor<NiPoint2>::TConstPtrAccessor();
template NiGeometryData::TConstPtrAccessor<NiPoint3>::TConstPtrAccessor(NiGeometryData::TConstPtrAllocation<NiPoint3> const &);
template NiGeometryData::TConstPtrAccessor<NiPoint3>::TConstPtrAccessor();
template NiGeometryData::TConstPtrAllocation<NiColorA>::TConstPtrAllocation(NiColorA const *);
template NiGeometryData::TConstPtrAllocation<NiPoint2>::TConstPtrAllocation(NiPoint2 const *);
template NiGeometryData::TConstPtrAllocation<NiPoint3>::TConstPtrAllocation(NiPoint3 const *);
template NiGeometryData::TPtrAllocation<NiColorA>::TPtrAllocation(NiColorA *);
template NiGeometryData::TPtrAllocation<NiPoint2>::TPtrAllocation(NiPoint2 *);
template NiGeometryData::TPtrAllocation<NiPoint3>::TPtrAllocation(NiPoint3 *);
template NiPointer<NiAdditionalGeometryData>::~NiPointer();
template NiPointer<NiAdditionalGeometryData> & NiPointer<NiAdditionalGeometryData>::operator=(NiAdditionalGeometryData *);
template bool NiGeometryData::TConstPtrAllocation<NiColorA>::operator==(NiGeometryData::TConstPtrAllocation<NiColorA> &) const;
template bool NiGeometryData::TConstPtrAllocation<NiPoint2>::operator==(NiGeometryData::TConstPtrAllocation<NiPoint2> &) const;
template bool NiGeometryData::TConstPtrAllocation<NiPoint3>::operator==(NiGeometryData::TConstPtrAllocation<NiPoint3> &) const;
template bool NiGeometryData::TConstPtrAllocation<NiColorA>::operator!=(NiGeometryData::TConstPtrAllocation<NiColorA> &) const;
template bool NiGeometryData::TConstPtrAllocation<NiPoint2>::operator!=(NiGeometryData::TConstPtrAllocation<NiPoint2> &) const;
template bool NiGeometryData::TConstPtrAllocation<NiPoint3>::operator!=(NiGeometryData::TConstPtrAllocation<NiPoint3> &) const;
template struct EmitConversion<NiPointer<NiAdditionalGeometryData>, NiAdditionalGeometryData *>;
template struct EmitConversion<NiGeometryData::TConstPtrAccessor<NiColorA>, NiColorA const *>;
template struct EmitConversion<NiGeometryData::TConstPtrAccessor<NiPoint2>, NiPoint2 const *>;
template struct EmitConversion<NiGeometryData::TConstPtrAccessor<NiPoint3>, NiPoint3 const *>;
template struct EmitConversion<NiGeometryData::TConstPtrAllocation<NiColorA>, bool>;
template struct EmitConversion<NiGeometryData::TConstPtrAllocation<NiPoint2>, bool>;
template struct EmitConversion<NiGeometryData::TConstPtrAllocation<NiPoint3>, bool>;
template NiAdditionalGeometryData * NiPointer<NiAdditionalGeometryData>::operator->() const;
template NiAdditionalGeometryData * NiPointer<NiAdditionalGeometryData>::Acquire(NiAdditionalGeometryData *);
template struct Emit<NiGeometryData::TPtrAllocation<NiColorA> (NiGeometryData::*)(unsigned int) const, &NiGeometryData::AllocateColors>;
template void NiPointer<NiAdditionalGeometryData>::Release(NiAdditionalGeometryData *);
