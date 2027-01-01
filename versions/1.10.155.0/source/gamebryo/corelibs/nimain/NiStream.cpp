#include <stdlib.h>
#include <string.h>
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"
#include "gamebryo/corelibs/nisystem/nisearchpath.h"

BSStreamHeader::BSStreamHeader() : uiVersion(130) {
    pAuthor[0] = 0;
    pProcessScript[0] = 0;
    pExportScript[0] = 0;
}

bool NiStream::GetSaveAsLittleEndian() {
    return m_bSaveLittleEndian;
}

void NiStream::SetSaveAsLittleEndian(bool bLittle) {
    m_bSaveLittleEndian = bLittle;
}

bool NiStream::GetSourceIsLittleEndian() {
    return m_bSourceIsLittleEndian;
}

void NiStream::SetLastError(unsigned int error) {
    m_uiLastError = error;
}

void NiStream::RTTIError(const char *pcRTTI) {
    m_uiLastError = 5;
    strcpy_s(m_acLastErrorMessage, 260, pcRTTI);
    strcat_s(m_acLastErrorMessage, 260, ": cannot find create function.");
}

bool NiStream::Load(char *apcBuffer, unsigned __int64 auiBufferSize) {
    NiMemStream kIstr(apcBuffer, auiBufferSize);
    bool bResult = Load(&kIstr);
    return bResult;
}

void NiStream::SetSelectiveUpdateFlagsForOldVersions() {
}

unsigned int NiStream::GetVersionFromString(const char *pcVersionString) {
    char acVS[16];
    char * pcD;
    strcpy_s(acVS, 16, pcVersionString);
    int iShift = 24;
    unsigned int uiVersion = 0;
    char * pcContext = strtok_s(acVS, ".", &pcD);
    while (pcContext) {
        uiVersion |= atoi(pcContext) << iShift;
        iShift -= 8;
        pcContext = strtok_s(0, ".", &pcD);
    }
    return uiVersion;
}

void NiStream::SetSearchPath(NiSearchPath *__formal) {
}
