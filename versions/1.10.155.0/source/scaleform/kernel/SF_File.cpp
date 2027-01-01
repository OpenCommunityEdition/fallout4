#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform {

BufferedFile::~BufferedFile() {
    if (pFile)
        FlushBuffer();
    if (pBuffer)
        Memory::pGlobalHeap->Free(pBuffer);
}

bool BufferedFile::SetBufferMode(BufferedFile::BufferModeType aeBufferModeType) {
    if (!pBuffer)
        return false;
    if (aeBufferModeType != BufferMode) {
        FlushBuffer();
        if (aeBufferModeType == WriteBuffer && (!pFile || !pFile->IsWritable()))
            return false;
        BufferMode = aeBufferModeType;
        Pos = 0;
        DataSize = 0;
        return true;
    }
    return true;
}

void BufferedFile::FlushBuffer() {
    switch (BufferMode) {
    case WriteBuffer:
        FilePos += pFile->Write(pBuffer, Pos);
        Pos = 0;
        break;
    case ReadBuffer:
        if (DataSize != Pos)
            FilePos = pFile->LSeek(static_cast<int>(Pos - DataSize), 1);
        Pos = 0;
        DataSize = 0;
        break;
    }
}

bool BufferedFile::Flush() {
    FlushBuffer();
    return pFile->Flush();
}

bool BufferedFile::ChangeSize(int aiValue) {
    FlushBuffer();
    return pFile->ChangeSize(aiValue);
}

bool BufferedFile::Close() {
    switch (BufferMode) {
    case WriteBuffer:
        FlushBuffer();
        break;
    case ReadBuffer:
        BufferMode = NoBuffer;
        break;
    }
    return pFile->Close();
}

}  // namespace Scaleform
