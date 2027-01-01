// The inline functions and templates of headers that the original's compiler wrote out for Sun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiDirectionalLight>::NiPointer<NiDirectionalLight>();
template NiGeometryData::TConstPtrAllocation<NiColorA>::TConstPtrAllocation<NiColorA>();
template NiGeometryData::TConstPtrAllocation<NiPoint2>::TConstPtrAllocation<NiPoint2>();
template NiGeometryData::TConstPtrAllocation<NiPoint3>::TConstPtrAllocation<NiPoint3>();
template NiGeometryData::TPtrAllocation<NiColorA>::TPtrAllocation<NiColorA>();
template NiGeometryData::TPtrAllocation<NiPoint2>::TPtrAllocation<NiPoint2>();
template NiGeometryData::TPtrAllocation<NiPoint3>::TPtrAllocation<NiPoint3>();
template NiPointer<NiDirectionalLight> & NiPointer<NiDirectionalLight>::operator=(NiDirectionalLight *);
template NiDirectionalLight * NiPointer<NiDirectionalLight>::operator->() const;
