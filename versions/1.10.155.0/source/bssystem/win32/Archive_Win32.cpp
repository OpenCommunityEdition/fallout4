#include <string.h>
#include "bssystem/archive.h"

const char *ArchiveManager::TrimFileName(const char *apFileName) {
    if (*apFileName == '\\')
        ++apFileName;
    return !strncmp(apFileName, "Data\\", 5) || !strncmp(apFileName, "data\\", 5) ? &apFileName[5] : apFileName;
}
