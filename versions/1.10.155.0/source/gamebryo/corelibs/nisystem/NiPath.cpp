#include <string.h>
#include "gamebryo/corelibs/nisystem/nipath.h"

unsigned __int64 NiPath::ConvertToAbsolute(char *pcPath, unsigned __int64 stPathBytes) {
    char acCWD[260];
    if (!GetCurrentWorkingDirectory(&acCWD[0], 260))
        return 0;
    return ConvertToAbsolute(pcPath, stPathBytes, &acCWD[0]);
}

bool NiPath::Standardize(char *pcPath) {
    return false;
}

void NiPath::ReplaceInvalidFilenameCharacters(char *pcFilename, char cReplacement) {
    unsigned __int64 uiLen = strlen(pcFilename);
    char * pcString = pcFilename;
    for (unsigned __int64 i = 0; i < uiLen; ++i, ++pcString) {
        switch (*pcString) {
        case '"':
        case '*':
        case '/':
        case ':':
        case '<':
        case '>':
        case '?':
        case '\\':
        case '|':
            *pcString = cReplacement;
            break;
        }
    }
}
