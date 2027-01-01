// The inline functions and templates of headers that the original's compiler wrote out for BSDFPrePassShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGrassShaderProperty;
class __declspec(dllexport) NiIntegersExtraData;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSCombinedTriShape;
class __declspec(dllexport) BSLeafAnimNode;
class __declspec(dllexport) NiTexture;

#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadertechniqueidmap.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::GetAt<BSGraphics::PixelShader *>(BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &, BSGraphics::PixelShader *&) const;
template bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::GetAt<BSGraphics::VertexShader *>(BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &, BSGraphics::VertexShader *&) const;
template BSGraphics::Texture *& BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSDismember::Blade const & BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::GetAt(BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::GetAt(BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::GetAtImpl(unsigned int const &, BSGraphics::PixelShader *&) const;
template bool BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::GetAtImpl(unsigned int const &, BSGraphics::VertexShader *&) const;
template unsigned int BSShaderTechniqueIDMap::HashPolicy<unsigned int>::Hash(unsigned int);
template BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const * BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::PixelShader *>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::VertexShader *>>::HashToIndex(unsigned int) const;
template unsigned int const BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy>::QKey() const;
template unsigned int const BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy>::QKey() const;
template unsigned int BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::PixelShader *>::QKey() const;
template unsigned int BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::VertexShader *>::QKey() const;
template BSGraphics::PixelShader *const BSTScatterTableEntry<unsigned int, BSGraphics::PixelShader *, BSShaderTechniqueIDMap::StoragePolicy>::QValue() const;
template BSGraphics::VertexShader *const BSTScatterTableEntry<unsigned int, BSGraphics::VertexShader *, BSShaderTechniqueIDMap::StoragePolicy>::QValue() const;
template BSGraphics::PixelShader * BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::PixelShader *>::QValue() const;
template BSGraphics::VertexShader * BSShaderTechniqueIDMap::StoragePolicy<unsigned int, BSGraphics::VertexShader *>::QValue() const;
