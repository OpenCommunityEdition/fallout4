#include <string.h>
#include <windows.h>
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nistring.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void NiString::Deallocate(char *&kHandle) {
    if (kHandle) {
        _NiFree(&kHandle[-24]);
        kHandle = 0;
    }
}

int NiString::CompareNoCase(const char *pcString) const {
    return !pcString ? !m_kHandle ? 0 : *m_kHandle : !m_kHandle ? -*pcString : _stricmp(m_kHandle, pcString);
}

bool NiString::ContainsNoCase(const char *pcStr) const {
    char * pcMyString = m_kHandle;
    if (pcMyString == pcStr && pcStr)
        return true;
    if (!pcStr || !pcMyString)
        return false;
    unsigned __int64 stOtherLength = strlen(pcStr);
    for (unsigned int uiMyIdx = 0; uiMyIdx < Length(); ++uiMyIdx) {
        if (_strnicmp(&pcMyString[uiMyIdx], pcStr, stOtherLength) == 0)
            return true;
    }
    return false;
}

NiString &NiString::operator=(NiString &stringSrc) {
    if (stringSrc.m_kHandle != m_kHandle)
        SetBuffer(stringSrc.m_kHandle);
    return *this;
}

NiString &NiString::operator+=(char ch) {
    Concatenate(ch);
    return *this;
}

NiString &NiString::operator+=(NiString &stringSrc) {
    Concatenate(stringSrc.m_kHandle);
    return *this;
}

NiString &NiString::operator+=(char *lpsz) {
    Concatenate(lpsz);
    return *this;
}

NiString &NiString::operator+=(const char *pcString) {
    Concatenate(pcString);
    return *this;
}

NiString &NiString::operator+=(const BSFixedString &kString) {
    Concatenate(kString.QString());
    return *this;
}
