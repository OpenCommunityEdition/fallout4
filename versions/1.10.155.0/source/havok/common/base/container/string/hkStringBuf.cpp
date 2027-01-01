#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkString { int strCmp(const char *, const char *); }
namespace hkString { int strCasecmp(const char *, const char *); }
namespace hkString { int strLen(const char *); }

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

hkArray<char, hkContainerTempAllocator> &hkStringBuf::getArray() {
    return m_string;
}
