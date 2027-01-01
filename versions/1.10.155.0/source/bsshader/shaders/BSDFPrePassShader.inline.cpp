// The inline functions and templates of headers that the original's compiler wrote out for BSDFPrePassShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) BSGrassShaderProperty;
class __declspec(dllexport) NiIntegersExtraData;
class __declspec(dllexport) BSCombinedTriShape;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) BSEffectShaderData;
class __declspec(dllexport) BSShader;
class __declspec(dllexport) BSLightingShaderMaterialDismemberment;
class __declspec(dllexport) BSLightingShaderMaterialParallaxOcc;
namespace BSDismember { class __declspec(dllexport) BSShaderDismembermentExtraData; }
class __declspec(dllexport) BSLightingShaderMaterialLODLandscape;
class __declspec(dllexport) BSLightingShaderMaterialLandscape;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSLeafAnimNode;
class __declspec(dllexport) NiTexture;
class __declspec(dllexport) BSLightingShaderMaterialFace;
namespace BSGraphics { struct __declspec(dllexport) RendererShadowState; }

#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadertechniqueidmap.h"
#include "bsshader/shaders/bseffectshaderdata.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::GetAt<BSGraphics::PixelShader *>(BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &, BSGraphics::PixelShader *&) const;
template bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::GetAt<BSGraphics::VertexShader *>(BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &, BSGraphics::VertexShader *&) const;
template bool BSGraphics::Renderer::IsShaderConstantUsed<BSGraphics::DomainShader>(BSGraphics::DomainShader *, unsigned int);
template bool BSGraphics::Renderer::IsShaderConstantUsed<BSGraphics::HullShader>(BSGraphics::HullShader *, unsigned int);
template BSGraphics::Texture *& BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSDismember::Blade const & BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::MapPolicy<unsigned int, BSGraphics::PixelShader *>>>::GetAt(unsigned int const &, BSGraphics::PixelShader *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::MapPolicy<unsigned int, BSGraphics::VertexShader *>>>::GetAt(unsigned int const &, BSGraphics::VertexShader *&) const;
template BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::GetAt(BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::GetAt(BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::GetAtImpl(unsigned int const &, BSGraphics::PixelShader *&) const;
template bool BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::GetAtImpl(unsigned int const &, BSGraphics::VertexShader *&) const;
template unsigned int BSShaderTechniqueIDMap::HashPolicy<unsigned int>::Hash(unsigned int);
template BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::HashToIndex(unsigned int) const;
template struct Emit<float (*)(float), &NiFastInvSqrt>;
template struct Emit<float (*)(float), &NiFastSqrt>;
template unsigned int const BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy>::QKey() const;
template unsigned int const BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy>::QKey() const;
template unsigned int BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::PixelShader *>::QKey() const;
template unsigned int BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::VertexShader *>::QKey() const;
template BSGraphics::PixelShader *const BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy>::QValue() const;
template BSGraphics::VertexShader *const BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy>::QValue() const;
template BSGraphics::PixelShader * BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::PixelShader *>::QValue() const;
template BSGraphics::VertexShader * BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::VertexShader *>::QValue() const;
