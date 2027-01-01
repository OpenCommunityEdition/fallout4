// The inline functions and templates of headers that the original's compiler wrote out for SIF_ImageReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace SIF { class __declspec(dllexport) FileReader; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageData; } }

#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/imagefiles/sif_imagefile.h"
#include "scaleform/render/render_image.h"

template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::SIF::FileReader, Scaleform::Render::ImageFileReader>::ImageFileReader_Mixin();
template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::SIF::FileReader, Scaleform::Render::ImageFileReader>::~ImageFileReader_Mixin();
