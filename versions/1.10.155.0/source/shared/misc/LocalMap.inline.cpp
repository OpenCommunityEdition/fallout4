// The inline functions and templates of headers that the original's compiler wrote out for LocalMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSInputEventUser;
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) TESCameraState;
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) BSDistantObjectInstanceRenderer;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) NiColor;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) LocalMapRenderer;
class __declspec(dllexport) BSEffectShaderProperty;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSGrassManager;
class __declspec(dllexport) LocalMapCamera;
class __declspec(dllexport) BSPortalGraphEntry;
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
class __declspec(dllexport) BSScaleformManager;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) TESCamera;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSShaderManager;
namespace BSGraphics { struct __declspec(dllexport) RendererShadowState; }
class __declspec(dllexport) ImageSpaceEffect;
class __declspec(dllexport) NiTexture;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsdistantobjectinstancerenderer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tes.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/localmap.h"
#include "shared/misc/localmap.local.h"
#include "shared/tesforms/world/tesobjectcell.h"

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

template NiPoint3::NiPoint3(BSTPoint3<float, BSTPointDefaultOps<float>> const &);
template unsigned int ArrayPartitionRecursive<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *), unsigned int, unsigned int);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::ConstructItems<TESObjectCELL *const &>(unsigned int, unsigned int, TESObjectCELL *const &);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<AccumulateSceneFunctor>(AccumulateSceneFunctor const &, TESObjectCELL *);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<BuildOverlayFunctor>(BuildOverlayFunctor const &, TESObjectCELL *);
template BSContainer::ForEachResult TES::ForEachLoadedCell<AccumulateSceneFunctor>(AccumulateSceneFunctor const &, TESObjectCELL *) const;
template BSContainer::ForEachResult TES::ForEachLoadedCell<BuildOverlayFunctor>(BuildOverlayFunctor const &, TESObjectCELL *) const;
template void QuickSort<TESObjectCELL *, int (*)(TESObjectCELL *, TESObjectCELL *), BSTArrayHeapAllocator>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, int (*const &)(TESObjectCELL *, TESObjectCELL *));
template BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiPointer<BSShaderAccumulator>::NiPointer();
template NiPointer<NiCamera>::NiPointer();
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<BSShaderAccumulator>::~NiPointer();
template NiPointer<NiCamera>::~NiPointer();
template BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::operator=(LocalMapCamera::DefaultState *);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator=(TESCameraState *);
template NiPointer<BSShaderAccumulator> & NiPointer<BSShaderAccumulator>::operator=(BSShaderAccumulator *);
template NiPointer<NiCamera> & NiPointer<NiCamera>::operator=(NiCamera *);
template TESObjectCELL *& BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<BSShaderAccumulator>, BSShaderAccumulator *>;
template LocalMapCamera::DefaultState * BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template TESCameraState * BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSShaderAccumulator * NiPointer<BSShaderAccumulator>::operator->() const;
template LocalMapCamera::DefaultState * BSTSmartPointerIntrusiveRefCount<LocalMapCamera::DefaultState>::Acquire(LocalMapCamera::DefaultState *);
template TESCameraState * BSTSmartPointerIntrusiveRefCount<TESCameraState>::Acquire(TESCameraState *);
template BSShaderAccumulator * NiPointer<BSShaderAccumulator>::Acquire(BSShaderAccumulator *);
template NiCamera * NiPointer<NiCamera>::Acquire(NiCamera *);
template unsigned int BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Add(TESObjectCELL *const &);
template unsigned int BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template ImageSpaceEffect *const & NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::GetAt(unsigned int) const;
template LocalMapCamera::DefaultState * BSTSmartPointer<LocalMapCamera::DefaultState, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template bool BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template TESObjectCELL *const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template struct Emit<const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> * (BSPortalGraph::*)() const, &BSPortalGraph::QAlwaysRenderArray>;
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSScaleformManager & BSTSingletonSDM<BSScaleformManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSScaleformManager & BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstance();
template BSScaleformManager *& BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstancePtr();
template unsigned int BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template struct Emit<const BSTPoint3<float, BSTPointDefaultOps<float> > & (TESCamera::*)(), &TESCamera::QTranslationInput>;
template void BSTSmartPointerIntrusiveRefCount<LocalMapCamera::DefaultState>::Release(LocalMapCamera::DefaultState *);
template void BSTSmartPointerIntrusiveRefCount<TESCameraState>::Release(TESCameraState *);
template void NiPointer<BSShaderAccumulator>::Release(BSShaderAccumulator *);
template void NiPointer<NiCamera>::Release(NiCamera *);
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<TESObjectCELL *, 8>::Swap(TESObjectCELL **, TESObjectCELL **);

#ifdef BETAVERSION
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
