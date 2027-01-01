// The inline functions and templates of headers that the original's compiler wrote out for BSGraphicsRenderer_Resources.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <d3d11.h>
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (BSD3DResourceCreator::TextureCreationRequest::*)(BSGraphics::Texture *, D3D11_SUBRESOURCE_DATA *, D3D11_TEXTURE2D_DESC *), &BSD3DResourceCreator::TextureCreationRequest::Setup>;
