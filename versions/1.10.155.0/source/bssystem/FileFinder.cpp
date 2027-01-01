#include <string.h>
#include "bscore/bssimplelist.h"
#include "bssystem/filefinder.h"

FileFinder::FILE_LOCATION FileFinder::Exist(const char *apName, char *apFilePath, unsigned int aiFlags, unsigned int aiArchiveType) {
    if (!apName || !*apName)
        return NOTFOUND;
    if (aiArchiveType == 0xFFFFFFFF)
        aiArchiveType = 65535;
    const char * pcext = apName;
    if (apName[1] == ':') {
        aiFlags |= 5;
    } else if (*apName == '.' && apName[1] == '\\') {
        aiFlags |= 4;
        pcext = &apName[2];
    }
    char pexistFileName[260];
    if (*pcext == '\\')
        strcpy_s(pexistFileName, 260, &pcext[1]);
    else
        strcpy_s(pexistFileName, 260, pcext);
    FileFinder::FILE_LOCATION eres = LookForFile(&pexistFileName[0], aiFlags, aiArchiveType);
    if (eres == NOTFOUND) {
        if (apFilePath)
            *apFilePath = '\0';
    } else if (apFilePath)
        strcpy_s(apFilePath, 260, pexistFileName);
    return eres;
}

FileFinder::FILE_LOCATION FileFinder::LookForFile(char *apFilePath, unsigned int aiFlags) {
    return LookForFile(apFilePath, aiFlags, 0xFFFF);
}

BSSimpleList<const char *> *FileFinder::BuildFileList(const char *apSearchName, const char *apBaseFilename) {
    return BuildFileList(apSearchName, apBaseFilename, 0xFFFF, 0);
}

BSSimpleList<const char *> *FileFinder::BuildSingleFileList(const char *apSearchName, const char *apBaseFilename, BSSimpleList<const char *> *apFileList) {
    return BuildFileList(apSearchName, apBaseFilename, 0xFFFF, apFileList);
}
