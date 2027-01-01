// The inline functions and templates of headers that the original's compiler wrote out for Sun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Sky;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) NiDirectionalLight;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/sky/sky.h"

template NiPointer<NiDirectionalLight>::NiPointer();
template NiGeometryData::TConstPtrAllocation<NiColorA>::TConstPtrAllocation();
template NiGeometryData::TConstPtrAllocation<NiPoint2>::TConstPtrAllocation();
template NiGeometryData::TConstPtrAllocation<NiPoint3>::TConstPtrAllocation();
template NiGeometryData::TPtrAllocation<NiColorA>::TPtrAllocation();
template NiGeometryData::TPtrAllocation<NiPoint2>::TPtrAllocation();
template NiGeometryData::TPtrAllocation<NiPoint3>::TPtrAllocation();
template NiPointer<NiDirectionalLight> & NiPointer<NiDirectionalLight>::operator=(NiDirectionalLight *);
template NiDirectionalLight * NiPointer<NiDirectionalLight>::operator->() const;
