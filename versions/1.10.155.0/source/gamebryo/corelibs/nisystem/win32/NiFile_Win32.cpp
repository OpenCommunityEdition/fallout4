#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

void _NiFree(void * pvMem);

NiFile::~NiFile() {
    if (m_bGood)
        Flush();
    _NiFree(m_pBuffer);
}

bool NiFile::DefaultCreateDirectoryFunc(const char *pcDirName) {
    return BSSystemDir::MakeDir(pcDirName) == BSSystemFile::EC_NONE;
}
