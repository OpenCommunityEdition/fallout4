#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkString { int strCmp(const char *, const char *); }
namespace hkString { int strCasecmp(const char *, const char *); }
namespace hkString { int strLen(const char *); }

int hkStringBuf::lastIndexOf(char c, int start, int end) const {
    if (end > getLength())
        end = getLength();
    for (int i = end - 1; i >= start; --i) {
        if (m_string[i] == c)
            return i;
    }
    return -1;
}

int hkStringBuf::lastIndexOf(const char *needle, int startIndex, int endIndex) const {
    int iValue = -1;
    const char *found = hkString::strStr(m_string.begin(), needle);
    while (found) {
        iValue = found - m_string.begin();
        found = hkString::strStr(&found[1], needle);
    }
    return iValue;
}

int hkStringBuf::compareTo(const char *apString) const {
    return hkString::strCmp(&m_string[0], apString);
}

int hkStringBuf::compareToIgnoreCase(const char *apString) const {
    return hkString::strCasecmp(&m_string[0], apString);
}

hkBool hkStringBuf::operator<(const char *apString) const {
    return hkBool(hkString::strCmp(&m_string[0], apString) < 0);
}

unsigned int hkStringBuf::operator==(const char *apString) const {
    return compareTo(apString) == 0 ? 1 : 0;
}

unsigned int hkStringBuf::startsWith(const char *s) const {
    int i = 0;
    for (; m_string[i] && s[i]; ++i) {
        if (m_string[i] != s[i])
            return 0;
    }
    return !s[i];
}

unsigned int hkStringBuf::startsWithCase(const char *s) const {
    for (int i = 0; m_string[i] && s[i]; ++i) {
        char c = m_string[i];
        char iValue = s[i];
        if (static_cast<char>(c >= 'A' && c <= 'Z' ? c + 32 : c) != static_cast<char>(iValue >= 'A'
            && iValue <= 'Z' ? iValue + 32 : iValue))
            return 0;
    }
    return 1;
}

unsigned int hkStringBuf::endsWith(const char *s) const {
    int len = hkString::strLen(s);
    if (len > getLength())
        return 0;
    int offset = getLength() - len;
    for (int i = 0; i < len; ++i) {
        if (*reinterpret_cast<const char *>(m_string.begin() + offset + i) != s[i])
            return 0;
    }
    return 1;
}

void hkStringBuf::clear() {
    m_string.setSize(1);
    m_string[0] = '\0';
}

hkStringBuf &hkStringBuf::operator+=(const char *apString) {
    if (apString) {
        int iStrLen = hkString::strLen(apString);
        m_string._insertAt(hkContainerTempAllocator::s_alloc, m_string.getSize() - 1, apString, iStrLen);
    }
    return *this;
}

hkStringBuf &hkStringBuf::setJoin(const char *apString, const char *apString2, const char *apString3, const char *apString4,
                                  const char *apString5, const char *apString6) {
    clear();
    appendJoin(apString, apString2, apString3, apString4, apString5, apString6);
    return *this;
}

void hkStringBuf::chompStart(int n) {
    int b = getLength();
    n = n < b ? n : b;
    if (n > 0)
        m_string.removeAtAndCopy(0, n);
}

void hkStringBuf::chompEnd(int aNumChars) {
    if (aNumChars > 0) {
        int iNewLength = m_string.getSize() - aNumChars - 1;
        setLength(iNewLength < 0 ? 0 : iNewLength);
    }
}

void hkStringBuf::prepend(const char *apString, int aiValue) {
    insert(0, apString, aiValue);
}

void hkStringBuf::insert(int aiValue, const char *apString, int aiValue2) {
    if (apString)
        m_string._insertAt(hkContainerTempAllocator::s_alloc, aiValue, apString, aiValue2 < 0 ? hkString::strLen(apString) : aiValue2);
}

void hkStringBuf::pathBasename() {
    int iLastIndexOf = lastIndexOf(47, 0, 0x7FFFFFFF);
    int iLastIndexOf2 = lastIndexOf(92, 0, 0x7FFFFFFF);
    int iValue = iLastIndexOf2 > iLastIndexOf ? iLastIndexOf2 : iLastIndexOf;
    if (iValue >= 0)
        chompStart(iValue + 1);
}

void hkStringBuf::pathDirname() {
    int iLastIndexOf = lastIndexOf(47, 0, 0x7FFFFFFF);
    int iLastIndexOf2 = lastIndexOf(92, 0, 0x7FFFFFFF);
    int iValue = iLastIndexOf2 > iLastIndexOf ? iLastIndexOf2 : iLastIndexOf;
    if (iValue >= 0)
        slice(0, iValue);
    else
        clear();
}

void hkStringBuf::pathExtension() {
    int iLastIndexOf = lastIndexOf(46, 0, 0x7FFFFFFF);
    if (iLastIndexOf != -1)
        chompStart(iLastIndexOf);
    else
        clear();
}

unsigned int hkStringBuf::replace(char from, char to, hkStringBuf::ReplaceType rt) {
    unsigned int replaced = 0;
    for (int i = 0; i < getLength(); ++i) {
        if (m_string[i] == from) {
            m_string[i] = to;
            replaced = 1;
            if (!rt)
                break;
        }
    }
    return replaced;
}

void hkStringBuf::lowerCase() {
    for (int i = 0; i < m_string.getSize() - 1; ++i) {
        const char *data = m_string.begin();
        char c = m_string[i];
        m_string[i] = c >= 'A' && c <= 'Z' ? c + 32 : c;
    }
}

void hkStringBuf::upperCase() {
    for (int i = 0; i < getLength(); ++i) {
        char c = m_string[i];
        m_string[i] = c >= 'a' && c <= 'z' ? c - 32 : c;
    }
}

hkArray<char, hkContainerTempAllocator> &hkStringBuf::getArray() {
    return m_string;
}
