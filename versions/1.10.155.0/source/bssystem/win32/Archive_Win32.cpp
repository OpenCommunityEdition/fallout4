#include <string.h>
#include "bssystem/archive.h"

const char * ArchiveManager::TrimFileName(const char *apFileName) {
    if (*apFileName == '\\')
        ++apFileName;
    return strncmp(apFileName, "Data\\", 5) == 0 || strncmp(apFileName, "data\\", 5) == 0 ? &apFileName[5] : apFileName;
}
