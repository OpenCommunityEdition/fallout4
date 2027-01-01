// The inline functions and templates of headers that the original's compiler wrote out for bhkPackedNiTriStripsShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkPackedNiTriStripsShape;
class __declspec(dllexport) hkPackedNiTriStripsShapeCinfo;
class __declspec(dllexport) hkpShapeCollection;
class __declspec(dllexport) hkPackedNiTriStripsShape;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "havok/common/base/math/vector/hkvector4f.h"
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
// template NiPointer<hkPackedNiTriStripsData>::NiPointer();
template NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<unsigned short>::NiTPrimitiveArray(unsigned int, unsigned int);
#ifndef BETAVERSION
template NiPointer<hkPackedNiTriStripsData>::~NiPointer();
#endif
template NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::~NiTArray();
template NiTPrimitiveArray<unsigned short>::~NiTPrimitiveArray();
#ifndef BETAVERSION
template NiPointer<hkPackedNiTriStripsData> & NiPointer<hkPackedNiTriStripsData>::operator=(hkPackedNiTriStripsData *);
#endif
#ifndef BETAVERSION
template struct EmitConversion<NiPointer<hkPackedNiTriStripsData>, hkPackedNiTriStripsData *>;
#endif
#ifndef BETAVERSION
template hkPackedNiTriStripsData * NiPointer<hkPackedNiTriStripsData>::Acquire(hkPackedNiTriStripsData *);
#endif
template unsigned int NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::Add(unsigned short const &);
template unsigned short * NiTMallocInterface<unsigned short>::Allocate(unsigned int);
template void NiTMallocInterface<unsigned short>::Deallocate(unsigned short *);
template unsigned short * NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::GetBase();
template unsigned int NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::GetSize() const;
template struct Emit<hkVector4f & (*)(hkVector4f &, const NiPoint3 &), &NI2HKNSMIGRATION>;
#ifndef BETAVERSION
template void NiPointer<hkPackedNiTriStripsData>::Release(hkPackedNiTriStripsData *);
#endif
template void NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::RemoveAll();
#ifndef BETAVERSION
template void NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::SetAt(unsigned int, unsigned short const &);
#endif
#ifndef BETAVERSION
template unsigned int NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::SetAtGrow(unsigned int, unsigned short const &);
#endif
template void NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::SetSize(unsigned int);
#endif
