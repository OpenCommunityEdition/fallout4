// The inline functions and templates of headers that the original's compiler wrote out for Sun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSShaderAccumulator;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshaderaccumulator.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiDirectionalLight>::NiPointer();
template NiGeometryData::TConstPtrAllocation<NiColorA>::TConstPtrAllocation();
template NiGeometryData::TConstPtrAllocation<NiPoint2>::TConstPtrAllocation();
template NiGeometryData::TConstPtrAllocation<NiPoint3>::TConstPtrAllocation();
template NiGeometryData::TPtrAllocation<NiColorA>::TPtrAllocation();
template NiGeometryData::TPtrAllocation<NiPoint2>::TPtrAllocation();
template NiGeometryData::TPtrAllocation<NiPoint3>::TPtrAllocation();
template NiPointer<NiDirectionalLight> & NiPointer<NiDirectionalLight>::operator=(NiDirectionalLight *);
template NiDirectionalLight * NiPointer<NiDirectionalLight>::operator->() const;
