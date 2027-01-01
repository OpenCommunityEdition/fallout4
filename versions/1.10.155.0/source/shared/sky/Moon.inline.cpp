// The inline functions and templates of headers that the original's compiler wrote out for Moon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template NiTFlags<unsigned short, NiBillboardNode>::NiTFlags(unsigned short const &);
template NiGeometryData::TPtrAccessor<NiColorA>::TPtrAccessor(NiGeometryData::TPtrAllocation<NiColorA> const &);
template NiColorA & NiGeometryData::TPtrAccessor<NiColorA>::operator[](int);
template NiPoint2 & NiGeometryData::TPtrAccessor<NiPoint2>::operator[](int);
template NiPoint3 & NiGeometryData::TPtrAccessor<NiPoint3>::operator[](int);
template void NiTFlags<unsigned short, NiBillboardNode>::SetField(unsigned short, unsigned short, unsigned short);
