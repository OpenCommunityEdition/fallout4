// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ImageSpaceTexture;
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) ImageSpaceEffect;
class __declspec(dllexport) ImageSpaceManager;
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
class __declspec(dllexport) BSShadowLight;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) NiColor;
class __declspec(dllexport) BSShadowFrustumLight;
namespace BSGraphics { struct __declspec(dllexport) ShaderMacro; }
class __declspec(dllexport) NiPoint4;

#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadowfrustumlight.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template void BSTArray<char const *, BSTArrayHeapAllocator>::ConstructItems<char const *const &>(unsigned int, unsigned int, char const *const &);
template bool BSGraphics::Renderer::IsShaderConstantUsed<BSGraphics::PixelShader>(BSGraphics::PixelShader *, unsigned int);
template bool BSGraphics::Renderer::IsShaderConstantUsed<BSGraphics::VertexShader>(BSGraphics::VertexShader *, unsigned int);
template NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<ImageSpaceEffect *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::~NiTArray();
template NiTPrimitiveArray<ImageSpaceEffect *>::~NiTPrimitiveArray();
template BSShadowLight::ShadowMapData const & BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<char const *, BSTArrayHeapAllocator>::Add(char const *const &);
template ImageSpaceEffect ** NiTMallocInterface<ImageSpaceEffect *>::Allocate(unsigned int);
template ImageSpaceTexture ** NiTMallocInterface<ImageSpaceTexture *>::Allocate(unsigned int);
template void NiTMallocInterface<ImageSpaceEffect *>::Deallocate(ImageSpaceEffect **);
template void NiTMallocInterface<ImageSpaceTexture *>::Deallocate(ImageSpaceTexture **);
template ImageSpaceTexture *const & NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::GetSize() const;
template unsigned int BSTArray<char const *, BSTArrayHeapAllocator>::QAllocSize() const;
template void NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::RemoveAll();
template bool BSTArray<char const *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::SetAt(unsigned int, ImageSpaceEffect *const &);
template void NiTArray<ImageSpaceTexture *, NiTMallocInterface<ImageSpaceTexture *>>::SetSize(unsigned int);
