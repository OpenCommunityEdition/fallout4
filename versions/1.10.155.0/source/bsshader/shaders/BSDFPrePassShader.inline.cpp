// The inline functions and templates of headers that the original's compiler wrote out for BSDFPrePassShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGrassShaderProperty;
class __declspec(dllexport) NiIntegersExtraData;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSLeafAnimNode;

#include "bscore/bstarray.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"

template BSGraphics::Texture *& BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSDismember::Blade const & BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
