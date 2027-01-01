#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiFile::NiFile() : m_uiBufferAllocSize(0), m_uiBufferReadSize(0), m_uiPos(0), m_uiCurrentFilePos(0), m_pBuffer(0), m_eMode(READ_ONLY),
    m_bGood(false) {
}

NiFile::~NiFile() {
    if (m_bGood)
        Flush();
    _NiFree(m_pBuffer);
}

bool NiFile::DefaultCreateDirectoryFunc(const char *pcDirName) {
    return !BSSystemDir::MakeDir(pcDirName);
}

bool NiFile::DefaultDirectoryExistsFunc(const char *pcDirName) {
    BSSystemDir Dir(pcDirName);
    return !Dir.QLastError();
}
