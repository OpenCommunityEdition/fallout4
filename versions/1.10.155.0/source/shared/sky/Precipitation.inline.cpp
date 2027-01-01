// The inline functions and templates of headers that the original's compiler wrote out for Precipitation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCuller;
class __declspec(dllexport) BSCullingGroup;
namespace DirectX { struct __declspec(dllexport) XMFLOAT4; }
namespace DirectX { struct __declspec(dllexport) XMFLOAT4A; }
namespace DirectX { struct __declspec(dllexport) XMFLOAT4X4; }
namespace DirectX { struct __declspec(dllexport) XMFLOAT4X4A; }
class __declspec(dllexport) BGSShaderParticleGeometryData;
class __declspec(dllexport) Sky;
class __declspec(dllexport) TESWeather;
class __declspec(dllexport) ShadowSceneNode;
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) TESWaterSystem;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) NiFrustumPlanes;
class __declspec(dllexport) Main;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstobjectarena.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/magic/referenceeffect.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/world/bgsshaderparticlegeometrydata.h"
#include "shared/tesforms/world/tesweather.h"
#include "shared/water/teswater.h"
#ifdef BETAVERSION
#include "shared/sky/precipitation.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::BSTObjectArena();
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::BSTObjectArena();
template NiPointer<NiCamera>::NiPointer(NiPointer<NiCamera> const &);
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page::Page(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page **&);
template BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::~BSTObjectArena();
template BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::~BSTObjectArena();
template NiPointer<BSGeometry> & NiPointer<BSGeometry>::operator=(NiPointer<BSGeometry> const &);
template bool NiPointer<BSGeometry>::operator!=(NiPointer<BSGeometry> const &) const;
template NiCamera & NiPointer<NiCamera>::operator*() const;
template BSCuller * BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Allocate();
template void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Clear(bool);
template void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Clear(bool);
template void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::ClearFront(bool);
template void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::ClearFront(bool);
template char const * BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::PageEnd(BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Page const *);
template bool BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::QEmpty() const;
template bool BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::QEmpty() const;
template void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::RemoveHeadPage(bool);
template void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Reserve();

#ifdef BETAVERSION
template struct Emit<bool (Sky::*)() const, &Sky::GetIsUnderwater>;
template struct Emit<Precipitation * (Sky::*)() const, &Sky::GetPrecip>;
template struct Emit<bool (Sky::*)() const, &Sky::GetWindUpdateFlag>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSCuller::GeometryFlags(); }
#pragma inline_depth()
