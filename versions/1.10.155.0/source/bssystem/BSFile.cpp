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

bool BSFile::AddAuxBuffer(unsigned int aiMinIndex, unsigned int aiMaxIndex) {
    return true;
}

void BSFile::RemoveAuxBuffer() {}

void BSFile::AllocateBuffer(unsigned __int64 auiNewSize) {
    char *pcString = m_pBuffer;
    if (pcString) {
        delete[] pcString;
        m_pBuffer = 0;
    }
    m_uiBufferAllocSize = auiNewSize;
    if (auiNewSize) {
        char *r3 = new char[auiNewSize];
        m_pBuffer = r3;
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
