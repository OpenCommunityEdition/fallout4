// The inline functions and templates of headers that the original's compiler wrote out for DDS_ImageReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace DDS { class __declspec(dllexport) FileReader; } } }

#include "scaleform/render/imagefiles/dds_imagefile.h"
#include "scaleform/render/imagefiles/render_imagefile.h"

template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::DDS::FileReader, Scaleform::Render::ImageFileReader>::ImageFileReader_Mixin();
template Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::DDS::FileReader, Scaleform::Render::ImageFileReader>::~ImageFileReader_Mixin();
