#include <string.h>
#include "bscore/memorymanager.h"
#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

void _NiFree(void *);

NiFile::NiFile() : m_uiBufferAllocSize(0), m_uiBufferReadSize(0), m_uiPos(0), m_uiCurrentFilePos(0), m_pBuffer(0), m_eMode(READ_ONLY),
               m_bGood(false) {}

NiFile::~NiFile() {
    if (m_bGood)
        Flush();
    _NiFree(m_pBuffer);
}

unsigned __int64 NiFile::DoRead(void *pBuffer, unsigned __int64 uiBytes) {
    if (m_bGood) {
        char *out = static_cast<char *>(pBuffer);
        unsigned __int64 uiAvailBufferBytes = m_uiBufferReadSize - m_uiPos;
        unsigned __int64 uiRead = 0;
        if (uiBytes > uiAvailBufferBytes) {
            if (uiAvailBufferBytes) {
                BSmemcpy(out, uiAvailBufferBytes, &m_pBuffer[m_uiPos], uiAvailBufferBytes);
                out += uiAvailBufferBytes;
                uiBytes -= uiAvailBufferBytes;
                uiRead = uiAvailBufferBytes;
            }
            Flush();
            if (uiBytes > m_uiBufferAllocSize)
                return DiskRead(out, uiBytes) + uiRead;
            unsigned __int64 got = DiskRead(m_pBuffer, m_uiBufferAllocSize);
            m_uiBufferReadSize = got;
            if (got < uiBytes)
                uiBytes = got;
        }
        BSmemcpy(out, uiBytes, &m_pBuffer[m_uiPos], uiBytes);
        m_uiPos += uiBytes;
        return uiRead + uiBytes;
    }
    return 0;
}

bool NiFile::DefaultCreateDirectoryFunc(const char *pcDirName) {
    return BSSystemDir::MakeDir(pcDirName) == BSSystemFile::EC_NONE;
}

bool NiFile::DefaultDirectoryExistsFunc(const char *pcDirName) {
    BSSystemDir Dir(pcDirName);
    return !Dir.QLastError();
}
