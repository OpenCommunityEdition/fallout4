// The inline functions and templates of headers that the original's compiler wrote out for BSGraphicsRenderer_Resources.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { struct __declspec(dllexport) TextureHeader; }
namespace BSGraphics { class __declspec(dllexport) State; }

#include <d3d11.h>
#include <new>
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (BSD3DResourceCreator::TextureCreationRequest::*)(BSGraphics::Texture *, D3D11_SUBRESOURCE_DATA *, D3D11_TEXTURE2D_DESC *), &BSD3DResourceCreator::TextureCreationRequest::Setup>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) NiBinaryStream::BufferInfo(); }
void EmitCall2(NiBinaryStream::BufferInfo *p) { p->NiBinaryStream::BufferInfo::~BufferInfo(); }
#pragma inline_depth()
