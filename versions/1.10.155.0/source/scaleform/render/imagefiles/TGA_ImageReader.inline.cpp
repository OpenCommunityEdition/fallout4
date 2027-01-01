// The inline functions and templates of headers that the original's compiler wrote out for TGA_ImageReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageFileHandler; } }
namespace Scaleform { namespace Render { namespace TGA { class __declspec(dllexport) FileReader; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageFileReader; } }

#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/imagefiles/tga_imagefile.h"

template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::TGA::FileReader, Scaleform::Render::ImageFileReader>::ImageFileReader_Mixin();
template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::TGA::FileReader, Scaleform::Render::ImageFileReader>::~ImageFileReader_Mixin();
