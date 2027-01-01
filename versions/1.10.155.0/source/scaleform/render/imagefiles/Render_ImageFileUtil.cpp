#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"

namespace Scaleform { namespace Render {

FileImageSource::~FileImageSource() {}

bool FileImageSource::seekFileToDecodeStart() const {
    return pFile && pFile->LSeek(FilePos, 0) == FilePos;
}

ImageScanlineBufferImpl::~ImageScanlineBufferImpl() {
    if (BuffersAllocated)
        Memory::pGlobalHeap->Free(pReadScanline);
}

}}  // namespace Scaleform::Render
