#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"

namespace Scaleform { namespace Render {

FileImageSource::~FileImageSource() {}

bool FileImageSource::seekFileToDecodeStart() const {
    return pFile && pFile->LSeek(FilePos, 0) == FilePos;
}

FileHeaderReaderImpl::FileHeaderReaderImpl(File *apFile, unsigned char *apValue, unsigned __int64 aiValue, unsigned char *apValue2,
                                           unsigned char aucValue) : pHeader(0) {
    if (apFile && apFile->IsValid()) {
        if (apValue && aiValue >= aucValue) {
            pHeader = apValue;
        } else {
            __int64 iLTell = apFile->LTell();
            int iRead = apFile->Read(apValue2, aucValue);
            apFile->LSeek(iLTell, 0);
            if (iRead >= aucValue)
                pHeader = apValue2;
        }
    }
}

ImageScanlineBufferImpl::~ImageScanlineBufferImpl() {
    if (BuffersAllocated)
        Memory::pGlobalHeap->Free(pReadScanline);
}

}}  // namespace Scaleform::Render
