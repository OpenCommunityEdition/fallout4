#include "gamebryo/corelibs/nisystem/nifilename.h"

bool NiFilename::GetFullPath(char *pcFullPath, unsigned int uiStrLen) const {
    return const_cast<NiFilename *>(this)->Makepath(pcFullPath, uiStrLen);
}
