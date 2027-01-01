#include "scaleform/render/imagefiles/dds_imagereader.local.h"

namespace Scaleform { namespace Render { namespace DDS {

DDSDescr::DDSDescr() {
    HasAlpha = false;
    BBitMask = 0;
    ABitMask = 0;
    RBitMask = 0;
    GBitMask = 0;
    RGBBitCount = 0;
    ShiftB = ShiftA;
    ShiftG = ShiftA;
    ShiftR = ShiftA;
}

DDSFileImageSource::~DDSFileImageSource() {}

unsigned int DDSFileImageSource::GetMipmapCount() const {
    return HeaderInfo.MipmapCount;
}

}}}  // namespace Scaleform::Render::DDS
