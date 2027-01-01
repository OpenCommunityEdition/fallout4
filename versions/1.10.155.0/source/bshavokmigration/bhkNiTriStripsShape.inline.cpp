// The inline functions and templates of headers that the original's compiler wrote out for bhkNiTriStripsShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiTriStripsData;
class __declspec(dllexport) NiGeometryData;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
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
template NiPointer<NiTriStripsData>::NiPointer();
template NiPointer<NiTriStripsData>::~NiPointer();
template NiPointer<NiTriStripsData> & NiPointer<NiTriStripsData>::operator=(NiPointer<NiTriStripsData> const &);
template NiPointer<NiTriStripsData> & NiPointer<NiTriStripsData>::operator=(NiTriStripsData *);
template bool NiPointer<NiTriStripsData>::operator==(NiPointer<NiTriStripsData> const &) const;
template struct EmitConversion<NiGeometryData::TConstPtrAllocation<NiColorA>, bool>;
template struct EmitConversion<NiGeometryData::TConstPtrAllocation<NiPoint2>, bool>;
template NiTriStripsData * NiPointer<NiTriStripsData>::Acquire(NiTriStripsData *);
template struct Emit<const NiGeometryData::TPtrAllocation<NiColorA> & (NiGeometryData::*)(), &NiGeometryData::GetColors>;
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint2> & (NiGeometryData::*)(), &NiGeometryData::GetTextures>;
template void NiPointer<NiTriStripsData>::Release(NiTriStripsData *);
#endif
