// The inline functions and templates of headers that the original's compiler wrote out for BSImagespaceShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) ImageSpaceShaderParam;

#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/imagespaceshaderparam.h"

template bool BSGraphics::Renderer::IsShaderConstantUsed<BSGraphics::ComputeShader>(BSGraphics::ComputeShader *, unsigned int);
