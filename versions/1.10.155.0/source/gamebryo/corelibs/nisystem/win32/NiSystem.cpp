#include <string.h>

void NiStandardizeFilePath(char *pcTempPath) {
    if (pcTempPath) {
        unsigned __int64 uiWrite = strlen(pcTempPath);
        unsigned __int64 uiLen = 0;
        bool bLastCharWasSlash = false;
        for (unsigned __int64 uiRead = 0; uiRead < uiWrite; ++uiRead) {
            char c = pcTempPath[uiRead];
            char separator = c == '/' ? '\\' : c;
            bool bThisCharIsSlash = separator == '\\';
            if (!bThisCharIsSlash || !bLastCharWasSlash || uiRead <= 1) {
                pcTempPath[uiLen++] = separator;
                bLastCharWasSlash = bThisCharIsSlash;
            }
        }
        pcTempPath[uiLen] = '\0';
    }
}
