// The inline functions and templates of headers that the original's compiler wrote out for PNG_ImageReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) MemoryFile; }
namespace Scaleform { namespace Render { namespace PNG { class __declspec(dllexport) Input; } } }
namespace Scaleform { namespace Render { namespace PNG { class __declspec(dllexport) FileReader; } } }
namespace Scaleform { namespace Render { namespace PNG { class __declspec(dllexport) FileWriter; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FileHeaderReaderImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageFileWriter; } }

#include "scaleform/kernel/sf_file.h"
#include "scaleform/render/imagefiles/png_imagefile.h"
#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"

template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::PNG::FileReader, Scaleform::Render::ImageFileReader>::ImageFileReader_Mixin();
template Scaleform::Render::ImageFileWriter_Mixin<Scaleform::Render::PNG::FileWriter, Scaleform::Render::ImageFileWriter>::ImageFileWriter_Mixin();
template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::PNG::FileReader, Scaleform::Render::ImageFileReader>::~ImageFileReader_Mixin();
template Scaleform::Render::ImageFileWriter_Mixin<Scaleform::Render::PNG::FileWriter, Scaleform::Render::ImageFileWriter>::~ImageFileWriter_Mixin();
