#include <string.h>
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
