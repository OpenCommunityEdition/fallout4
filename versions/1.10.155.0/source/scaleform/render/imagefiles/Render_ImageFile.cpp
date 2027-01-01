#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/imagefiles/render_imagefile.h"

namespace Scaleform { namespace Render {

ImageFileReader *ImageFileHandlerRegistry::GetReader(ImageFileFormat aeImageFileFormat) {
    for (unsigned __int64 i = 0; i < Handlers.GetSize(); ++i) {
        if (Handlers[i]->IsReader() && Handlers[i]->GetFormat() == aeImageFileFormat)
            return static_cast<ImageFileReader *>(Handlers[i]);
    }
    return 0;
}

ImageFileWriter *ImageFileHandlerRegistry::GetWriter(ImageFileFormat aeImageFileFormat) {
    for (unsigned __int64 i = 0; i < Handlers.GetSize(); ++i) {
        if (Handlers[i]->IsWriter() && Handlers[i]->GetFormat() == aeImageFileFormat)
            return static_cast<ImageFileWriter *>(Handlers[i]);
    }
    return 0;
}

}}  // namespace Scaleform::Render
