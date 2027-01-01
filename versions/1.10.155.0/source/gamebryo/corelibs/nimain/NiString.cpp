#include <string.h>
#include <windows.h>
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nistring.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

char *NiString::AllocateAndCopy(const char *pcString) {
    if (!pcString)
        return 0;
    unsigned __int64 stLength = strlen(pcString);
    char *kHandle = Allocate(stLength);
    if (!kHandle)
        return 0;
    BSmemcpy(kHandle, stLength + 1, pcString, stLength + 1);
    *reinterpret_cast<unsigned __int64 *>(kHandle - 8) = stLength;
    return kHandle;
}

void NiString::Deallocate(char *&kHandle) {
    if (kHandle) {
        _NiFree(&kHandle[-24]);
        kHandle = 0;
    }
}

NiString::NiString(unsigned __int64 stBuffLength) : m_kHandle(Allocate(stBuffLength)) {
    *m_kHandle = '\0';
    char *text = m_kHandle;
    if (text)
        *reinterpret_cast<unsigned __int64 *>(text - 8) = strlen(text);
}

NiString::NiString(int iBuffLength) : m_kHandle(Allocate(iBuffLength < 0 ? 0 : iBuffLength)) {
    *m_kHandle = '\0';
    char *text = m_kHandle;
    if (text)
        *reinterpret_cast<unsigned __int64 *>(text - 8) = strlen(text);
}

NiString::NiString(const char *pcStr) {
    char *text = AllocateAndCopy(pcStr);
    m_kHandle = text;
    if (text)
        *reinterpret_cast<unsigned __int64 *>(text - 8) = strlen(text);
}

NiString::NiString(const BSFixedString &kStr) : m_kHandle(AllocateAndCopy(kStr.QString())) {
    if (m_kHandle) {
        unsigned __int64 n = 0xffffffffffffffff;
        do {
            ++n;
        } while (m_kHandle[n]);
        *reinterpret_cast<unsigned __int64 *>(m_kHandle - 8) = n;
    }
}

unsigned int NiString::Length() const {
    char *data = m_kHandle;
    if (!data)
        return 0;
    return *reinterpret_cast<unsigned int *>(data - 8);
}

int NiString::CompareNoCase(const char *pcString) const {
    return !pcString ? !m_kHandle ? 0 : *m_kHandle : !m_kHandle ? -*pcString : _stricmp(m_kHandle, pcString);
}

bool NiString::EqualsNoCase(const char *pcStr) const {
    if (!pcStr)
        return !m_kHandle;
    unsigned __int64 length = 0;
    if (m_kHandle)
        length = *reinterpret_cast<unsigned __int64 *>(m_kHandle - 8);
    if (strlen(pcStr) != static_cast<unsigned int>(length))
        return false;
    return !(!m_kHandle ? -static_cast<int>(*pcStr) : BSstricmp(m_kHandle, pcStr));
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

char *NiString::MakeExternalCopy() {
    char *pcStr = m_kHandle;
    unsigned __int64 length = !pcStr ? 0 : *reinterpret_cast<unsigned __int64 *>(pcStr - 8);
    unsigned int uiSize = static_cast<unsigned int>(length) + 1;
    char *copy = static_cast<char *>(_NiMalloc(uiSize));
    BSstrcpy(copy, uiSize, m_kHandle);
    return copy;
}
