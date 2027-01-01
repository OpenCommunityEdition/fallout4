// The inline functions and templates of headers that the original's compiler wrote out for GFx_ImageCreator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) String; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ImageCreateInfo; } }

#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_image.h"

template Scaleform::Render::TextureManager * Scaleform::Ptr<Scaleform::Render::TextureManager>::operator->() const;
