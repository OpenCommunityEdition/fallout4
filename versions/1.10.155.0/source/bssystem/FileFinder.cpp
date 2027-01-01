#include <string.h>
#include "bscore/bssimplelist.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/filefinder.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

FileFinder::FileFinder(const char *apBasePath, int aiFileLogging, bool abUseDDXTextures) {
    AutoMemContext memContext(MC_FILE_SYSTEM, true, __FILE__, __LINE__);
    pFinder = !pFinder ? this : pFinder;
    NiFile::SetFileCreateFunc(GetFile);
    NiFile::SetFileAccessFunc(AccessFile);
    bUseDDXTextures = abUseDDXTextures;
}

NiFile *FileFinder::GetFile(const char *apName, NiFile::OpenMode aeMode, unsigned int aiSize) {
    return GetFile(apName, aeMode, aiSize, 0xFFFF);
}



FileFinder::FILE_LOCATION FileFinder::LookForFile(char *apFilePath, unsigned int aiFlags) {
    return LookForFile(apFilePath, aiFlags, 0xFFFF);
}

BSSimpleList<const char *> *FileFinder::BuildFileList(const char *apSearchName, const char *apBaseFilename) {
    return BuildFileList(apSearchName, apBaseFilename, 0xFFFF, 0);
}

BSSimpleList<const char *> *FileFinder::BuildSingleFileList(const char *apSearchName, const char *apBaseFilename,
                                                            BSSimpleList<const char *> *apFileList) {
    return BuildFileList(apSearchName, apBaseFilename, 0xFFFF, apFileList);
}
