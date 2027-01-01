#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.local.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSResourceNiBinaryStream::operator bool() const {
    return spStream.GetPtr() != 0;
}

void BSResourceNiBinaryStream::Seek(__int64 iNumBytes) {
    if (pBuffer) {
        uiStreamPos += iNumBytes;
        if (!(spStream.GetPtr()->QFlags() & 1) && uiStreamPos > spStream.GetPtr()->QTotalSize())
            uiStreamPos = spStream.GetPtr()->QTotalSize();
    } else {
        eLastError = spStream.GetPtr()->Seek(iNumBytes, BSResource::SM_CUR, uiStreamPos);
    }
}

unsigned __int64 BSResourceNiBinaryStream::GetPosition() const {
    return uiStreamPos;
}

void BSResourceNiBinaryStream::GetBufferInfo(NiBinaryStream::BufferInfo &aInfo) {
    aInfo.pvBuffer = 0;
    aInfo.uiTotalSize = spStream.GetPtr() ? spStream->QTotalSize() : 0;
    if (pBuffer) {
        eLastError = pBuffer->LockAtRead(aInfo.pvBuffer, aInfo.uiBufferReadSize, uiStreamPos);
        aInfo.uiBufferAllocSize = aInfo.uiBufferReadSize;
        pBuffer->Unlock();
    } else {
        aInfo.uiBufferAllocSize = 0;
        aInfo.uiBufferReadSize = 0;
        aInfo.uiBufferPos = 0;
    }
    aInfo.uiStreamPos = static_cast<unsigned int>(uiStreamPos);
}

unsigned int BSResourceNiBinaryStream::GetLine(char *apDest, unsigned int auiBufferSize, int aiDelim) {
    unsigned int uiresult = 0;
    if (auiBufferSize && apDest) {
        unsigned int uirem = auiBufferSize - 1;
        char c = '\0';
        if (uirem) {
            do {
                --uirem;
                unsigned __int64 read = Read(&c, 1);
                if (!read)
                    break;
                if (c == aiDelim)
                    break;
                *apDest = c;
                ++apDest;
                ++uiresult;
            } while (uirem);
        }
        *apDest = '\0';
    }
    return uiresult;
}

unsigned int BSResourceNiBinaryStream::GetSize() const {
    if (spStream)
        return spStream->QTotalSize();
    return 0;
}
