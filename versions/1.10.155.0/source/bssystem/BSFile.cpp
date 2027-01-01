#include <windows.h>
#include "bscore/memorymanager.h"
#include "bssystem/bsfile.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

namespace BSSystemFileStreamer { bool QEnabled(); }
namespace BSSystemFileStreamer { void GetIDForPath(ID &, const char *); }

unsigned __int64 BSFile::GetFileSize() const {
    if (!uiFileSize)
        const_cast<BSFile *>(this)->GetSize();
    return uiFileSize;
}

unsigned __int64 BSFile::DoWrite(const void *apBuffer, unsigned __int64 auiBytes) {
    unsigned __int64 uiDoWrite = NiFile::DoWrite(apBuffer, auiBytes);
    uiTrueFilePos += uiDoWrite;
    return uiDoWrite;
}

unsigned __int64 BSFile::GetLine(char *pBuffer, unsigned __int64 uiMaxBytes, wchar_t cMark) {
    unsigned __int64 uiBytesRead = 0;
    unsigned __int64 i = 0;
    if (uiMaxBytes > 1) {
        unsigned __int64 read = 1;
        do {
            char c;
            unsigned __int64 n = Read(&c, 1);
            uiBytesRead += n;
            if (n != 1)
                break;
            if (c == cMark)
                break;
            pBuffer[read - 1] = c;
            ++read;
            ++i;
        } while (read < uiMaxBytes);
    }
    pBuffer[i] = '\0';
    return uiBytesRead;
}

bool BSFile::QHasExtraFeatures() const {
    return bReadThroughStreamer || spPageCache != 0;
}

void BSFile::EnableReadThroughStreamer(bool abEnable, unsigned int auiPriority) {
    uiStreamerPriority = auiPriority;
    if (abEnable != bReadThroughStreamer) {
        if (!abEnable) {
            Seek(m_uiCurrentFilePos, NiFile::ms_iSeekSet);
            bReadThroughStreamer = abEnable;
        } else if (m_eMode == NiFile::READ_ONLY && BSSystemFileStreamer::QEnabled()) {
            BSSystemFileStreamer::GetIDForPath(PathID, pFileName);
            bReadThroughStreamer = abEnable;
        }
    }
}

void BSFile::Seek(__int64 aiOffset, int aiWhence) {
    unsigned __int64 ipos = 0;
    __int64 iNewPos;
    if (aiWhence == ms_iSeekSet) {
        iNewPos = aiOffset;
        if (!m_eMode) {
            aiWhence = ms_iSeekCur;
            aiOffset -= uiTrueFilePos;
        }
    } else if (aiWhence == ms_iSeekCur) {
        iNewPos = uiTrueFilePos + aiOffset;
    } else if (aiWhence == ms_iSeekEnd) {
        ipos = GetSize();
        iNewPos = ipos - aiOffset;
    } else {
        iNewPos = uiTrueFilePos;
    }
    if (iNewPos == uiTrueFilePos)
        return;
    uiTrueFilePos = iNewPos;
    bool bResult = !bReadThroughStreamer && !spPageCache.GetPtr();
    if (bResult) {
        NiFile::Seek(aiOffset, aiWhence);
        return;
    }
    if (aiWhence == ms_iSeekCur) {
        unsigned __int64 iend = m_uiPos + aiOffset;
        if (static_cast<__int64>(iend) >= 0 && static_cast<__int64>(iend) < static_cast<__int64>(m_uiBufferReadSize)) {
            m_uiPos = iend;
            m_uiAbsoluteCurrentPos += aiOffset;
            return;
        }
        m_uiCurrentFilePos += m_uiPos - m_uiBufferReadSize + aiOffset;
    } else if (aiWhence == ms_iSeekSet)
        m_uiCurrentFilePos = static_cast<unsigned int>(aiOffset);
    else
        m_uiCurrentFilePos = static_cast<unsigned int>(ipos - aiOffset);
    Flush();
}

bool BSFile::AddAuxBuffer(unsigned int aiMinIndex, unsigned int aiMaxIndex) {
    return true;
}

void BSFile::RemoveAuxBuffer() {}

void BSFile::FreeBuffer() {
    char *m_pBuffer = this->m_pBuffer;
    if (m_pBuffer) {
        delete[] m_pBuffer;
        this->m_pBuffer = 0;
    }
}

void BSFile::SetPageCache(const BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> &aspPageCache,
                          unsigned char aBasePageOffset) {
    spPageCache = aspPageCache;
    BasePageOffset = aBasePageOffset;
}

BSFile::PageCache::PhysReadType::PhysReadType() : Transferred(0) {}

BSFile::PageCache::PhysReadType::~PhysReadType() {}

unsigned __int64 BSFile::PageCache::PhysReadType::QTransferred() const {
    return Transferred;
}

void BSFile::PageCache::PhysReadType::operator()(BSSystemFile::ErrorCode, unsigned __int64 aTransferred) {
    Transferred = aTransferred;
}

namespace {

void *AllocatePageCachePages(unsigned int aPageCount) {
    unsigned __int64 amount = static_cast<unsigned __int64>(aPageCount) << 16;
    void *paddr = VirtualAlloc(0, amount, 8192, 4);
    if (paddr)
        VirtualAlloc(paddr, amount, 4096, 4);
    return paddr;
}

}  // namespace
