// The inline functions and templates of headers that the original's compiler wrote out for Interface3DRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Viewport; } }
class __declspec(dllexport) BSEffectShaderProperty;
class __declspec(dllexport) BSRenderPass;
struct __declspec(dllexport) UIShaderColors;
class __declspec(dllexport) ImageSpaceEffectScalableAmbientObscuranceCS;
class __declspec(dllexport) BSDistantObjectInstanceRenderer;
class __declspec(dllexport) ImageSpaceEffectHUDGlass;
class __declspec(dllexport) ImageSpaceManager;
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
class __declspec(dllexport) OldScreenEffectControl;
class __declspec(dllexport) VatsEffectControl;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) NiPick;
class __declspec(dllexport) NiCamera;
class __declspec(dllexport) BSShaderManager;
namespace BSGraphics { class __declspec(dllexport) Renderer; }
namespace BSGraphics { struct __declspec(dllexport) RendererShadowState; }

#include <functional>
#include <xtr1common>
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstscattertable.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsnodevisitation.h"
#include "bsshader/bsdistantobjectinstancerenderer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/debrisinstancegroup.h"
#include "bsshader/imagespaceeffecthudglass.h"
#include "bsshader/imagespaceeffectscalableambientobscurancecs.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/uishaderfxinfo.h"
#include "game/interface/interface3drenderer.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/render/render_viewport.h"
#include "shared/misc/oldscreeneffectcontrol.h"
#include "shared/misc/vatseffectcontrol.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/shaders/bsimagespaceshaderhudglass.h"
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

template unsigned int AddUnique<NiPointer<BSGeometry>, BSTArrayHeapAllocator>(BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> &, NiPointer<BSGeometry> const &);
template void BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::ConstructItems<Interface3D::Renderer *const &>(unsigned int, unsigned int, Interface3D::Renderer *const &);
template void BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::ConstructItems<Interface3D::Renderer::LightParams const &>(unsigned int, unsigned int, Interface3D::Renderer::LightParams const &);
template void BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSGeometry> const &>(unsigned int, unsigned int, NiPointer<BSGeometry> const &);
template unsigned int Find<Interface3D::Renderer *, ArrayEqualFunctor<Interface3D::Renderer *, Interface3D::Renderer *>, BSTArrayHeapAllocator, Interface3D::Renderer *>(BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator> const &, Interface3D::Renderer *const &, unsigned int, ArrayEqualFunctor<Interface3D::Renderer *, Interface3D::Renderer *> const &);
template unsigned int Find<Interface3D::Renderer *, BSTArrayHeapAllocator, Interface3D::Renderer *>(BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator> const &, Interface3D::Renderer *const &);
template unsigned int Find<NiPointer<BSGeometry>, ArrayEqualFunctor<NiPointer<BSGeometry>, NiPointer<BSGeometry>>, BSTArrayHeapAllocator, NiPointer<BSGeometry>>(BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> const &, NiPointer<BSGeometry> const &, unsigned int, ArrayEqualFunctor<NiPointer<BSGeometry>, NiPointer<BSGeometry>> const &);
template unsigned int Find<NiPointer<BSGeometry>, BSTArrayHeapAllocator, NiPointer<BSGeometry>>(BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> const &, NiPointer<BSGeometry> const &);
template BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<UIShaderFXInfo>::BSTArrayConstIterator(UIShaderFXInfo const *);
template BSTArrayIterator<UIShaderFXInfo>::BSTArrayIterator(UIShaderFXInfo *);
template NiPointer<ShadowSceneNode>::NiPointer();
template BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<UIShaderFXInfo>::~BSTArrayConstIterator();
template BSTArrayIterator<UIShaderFXInfo>::~BSTArrayIterator();
template NiPointer<ShadowSceneNode>::~NiPointer();
template NiPointer<ShadowSceneNode> & NiPointer<ShadowSceneNode>::operator=(ShadowSceneNode *);
template bool BSTArrayConstIterator<UIShaderFXInfo>::operator!=(BSTArrayConstIterator<UIShaderFXInfo> const &) const;
template Interface3D::Renderer *& BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::operator[](unsigned int);
template Interface3D::Renderer *const & BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Interface3D::Renderer::LightParams & BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSGeometry> & BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSGeometry> const & BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<ShadowSceneNode>, ShadowSceneNode *>;
template ShadowSceneNode * NiPointer<ShadowSceneNode>::operator->() const;
template UIShaderFXInfo const & BSTArrayConstIterator<UIShaderFXInfo>::operator*() const;
template UIShaderFXInfo & BSTArrayIterator<UIShaderFXInfo>::operator*() const;
template bool ArrayEqualFunctor<Interface3D::Renderer *, Interface3D::Renderer *>::operator()(Interface3D::Renderer *const &, Interface3D::Renderer *const &) const;
template bool ArrayEqualFunctor<NiPointer<BSGeometry>, NiPointer<BSGeometry>>::operator()(NiPointer<BSGeometry> const &, NiPointer<BSGeometry> const &) const;
template void std::_Func_class<void, Interface3D::Renderer *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(Interface3D::Renderer *) const;
template ShadowSceneNode * NiPointer<ShadowSceneNode>::Acquire(ShadowSceneNode *);
template unsigned int BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::Add(Interface3D::Renderer *const &);
template unsigned int BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::Add(Interface3D::Renderer::LightParams const &);
template unsigned int BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::Add(NiPointer<BSGeometry> const &);
template unsigned int BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<BSRenderPass * (BSShaderProperty::RenderPassArray::*)() const, &BSShaderProperty::RenderPassArray::QHead>;
template struct Emit<NiRect<float> (UIShaderFXInfo::*)() const, &UIShaderFXInfo::QScreenSpaceBackgroundRect>;
template void NiPointer<ShadowSceneNode>::Release(ShadowSceneNode *);
template void BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<Interface3D::Renderer *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<Interface3D::Renderer *, 8>::Swap(Interface3D::Renderer **, Interface3D::Renderer **);
template BSTArrayIterator<UIShaderFXInfo> BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayConstIterator<UIShaderFXInfo> BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayIterator<NiPointer<BSGeometry>> BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSGeometry>> BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSImagespaceShaderHUDGlassCopy & mustDerefHelper::mustDerefT<BSImagespaceShaderHUDGlassCopy>(BSImagespaceShaderHUDGlassCopy *, char const *);
template ImageSpaceEffectHUDGlass & mustDerefHelper::mustDerefT<ImageSpaceEffectHUDGlass>(ImageSpaceEffectHUDGlass *, char const *);
template struct Emit<void (*)(MEM_CONTEXT), &SetMemContext>;
#endif
