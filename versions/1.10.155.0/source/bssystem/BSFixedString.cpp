#include <ctype.h>
#include <string.h>
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"

extern const unsigned short usCRCTable[256];
bool operator==(const BSFixedStringW &, const wchar_t *);
bool operator==(const BSFixedStringWCS &, const wchar_t *);

namespace {

BucketTable::AlignedLock::AlignedLock() {
    uiVal = 0;
}

BucketTable::AlignedLock::~AlignedLock() {}

}  // namespace

namespace BSStringPool {

void IncrementMallocStringBytes(unsigned int auiSize) {}

void DecrementMallocStringBytes(unsigned int auiSize) {}

Entry *Entry::QLeft() {
    return pLeft;
}

bool Entry::QIsWChar() const {
    return ((uiFlags >> 15) & 1) != 0;
}

unsigned short Entry::QCRC() const {
    return uiFlags >> 16;
}

bool Entry::QLengthIsPtr() const {
    return ((uiFlags >> 14) & 1) != 0;
}

}  // namespace BSStringPool

void BSStringPool::Entry::CreateAfter(BSStringPool::Entry *&apResult, BSStringPool::Entry *apPrevEntry, const void *apString,
    unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar) {
    BSStringPool::Entry * pentry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0)
        memcpy_s(&pentry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    unsigned int uiFlags = apPrevEntry->uiFlags / 0x10000 * 0x10000 | 1;
    if (apPrevEntry)
        uiFlags |= abIsWChar << 15;
    pentry->uiFlags = uiFlags;
    pentry->pLeft = apPrevEntry->pLeft;
    apResult = apPrevEntry->pLeft = pentry;
}

void BSStringPool::Entry::CreateNoLink(BSStringPool::Entry *&apResult, const void *apString, unsigned int auiStringLength,
    unsigned int auiLenInBytesWithNull) {
    BSStringPool::Entry * pentry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(&pentry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
        apResult = pentry;
    } else {
        apResult = pentry;
    }
}

namespace {

void GetCRCTable(const unsigned short *&apCRCTable) {
    apCRCTable = &usCRCTable[0];
}

unsigned int GenerateCaseInsensitiveCRC(unsigned short &ausCRC, const char *apString) {
    char c = *apString;
    unsigned int uilen = 0;
    int iValue = 0;
    if (c != '\0') {
        do {
            apString = &apString[1];
            int iValue2 = tolower(c);
            uilen = usCRCTable[(static_cast<char>(iValue2) ^ uilen) & 0xFF] ^ uilen >> 8;
            iValue = iValue + 1;
            c = *apString;
        } while (c != '\0');
        ausCRC = uilen;
    } else {
        ausCRC = 0;
    }
    return iValue;
}

unsigned int GenerateCaseSensitiveCRC(unsigned short &ausCRC, const char *apString) {
    unsigned int uilen = 0;
    unsigned int uiCRC = 0;
    for (const char * p = apString; *p; ++p, ++uiCRC)
        uilen = usCRCTable[(uilen ^ *p) & 0xFF] ^ uilen >> 8;
    ausCRC = uilen;
    return uiCRC;
}

}  // namespace

namespace BSStringPool {

void InitSDM() {
}

void Clean() {}

}  // namespace BSStringPool

BSStringPool::IterationCallback::~IterationCallback() {
}

BSFixedString::~BSFixedString() {
    BSStringPool::Entry::Release(pData);
}

BSFixedString::BSFixedString(BSFixedString &&aRhs) {
    BSStringPool::Entry * pEntry = aRhs.pData;
    pData = pEntry;
    aRhs.pData = 0;
}

BSFixedString & BSFixedString::operator=(BSFixedString &&aRhs) {
    BSStringPool::Entry * temp = aRhs.pData;
    BSStringPool::Entry * dest_val = pData;
    if (temp != dest_val) {
        pData = temp;
        aRhs.pData = dest_val;
    }
    return *this;
}

bool BSFixedString::operator!() const {
    return pData == 0;
}

bool operator!=(const BSFixedString &aLhs, const char *apRhs) {
    bool bResult = aLhs == apRhs;
    return bResult == false;
}

bool operator==(const char *apLhs, const BSFixedString &aRhs) {
    return aRhs == apLhs;
}

bool operator!=(const char *apLhs, const BSFixedString &aRhs) {
    return !(aRhs == apLhs);
}

BSFixedStringW::~BSFixedStringW() {
    BSStringPool::Entry::Release(pData);
}

BSFixedStringW::BSFixedStringW(BSFixedStringW &&aRhs) : pData(aRhs.pData) {
    aRhs.pData = 0;
}

BSFixedStringW &BSFixedStringW::operator=(BSFixedStringW &&aRhs) {
    BSStringPool::Entry *pData2 = aRhs.pData;
    BSStringPool::Entry *pData3 = pData;
    if (pData2 != pData3) {
        pData = pData2;
        aRhs.pData = pData3;
    }
    return *this;
}

bool BSFixedStringW::operator!() const {
    return !pData;
}

bool operator!=(const BSFixedStringW &aLhs, const wchar_t *apRhs) {
    bool bResult = aLhs == apRhs;
    return bResult == false;
}

bool operator==(const wchar_t *apLhs, const BSFixedStringW &aRhs) {
    return aRhs == apLhs;
}

bool operator!=(const wchar_t *apLhs, const BSFixedStringW &aRhs) {
    return !(aRhs == apLhs);
}

BSFixedStringCS::~BSFixedStringCS() {
    BSStringPool::Entry::Release(pData);
}

BSFixedStringCS::BSFixedStringCS(BSFixedStringCS &&aRhs) {
    pData = aRhs.pData;
    aRhs.pData = 0;
}

BSFixedStringCS & BSFixedStringCS::operator=(BSFixedStringCS &&aRhs) {
    BSStringPool::Entry * pEntry = aRhs.pData;
    if (pEntry != pData) {
        BSStringPool::Entry::Release(pData);
        pData = aRhs.pData;
        aRhs.pData = 0;
    }
    return *this;
}

bool BSFixedStringCS::operator!() const {
    return pData == 0;
}

bool operator!=(const BSFixedStringCS &aLhs, const char *apRhs) {
    bool bResult = aLhs == apRhs;
    return bResult == false;
}

bool operator==(const char *apLhs, const BSFixedStringCS &aRhs) {
    return aRhs == apLhs;
}

bool operator!=(const char *apLhs, const BSFixedStringCS &aRhs) {
    return !(aRhs == apLhs);
}

BSFixedStringWCS::~BSFixedStringWCS() {
    BSStringPool::Entry::Release(pData);
}

BSFixedStringWCS::BSFixedStringWCS(BSFixedStringWCS &&aRhs) {
    pData = aRhs.pData;
    aRhs.pData = 0;
}

BSFixedStringWCS & BSFixedStringWCS::operator=(BSFixedStringWCS &&aRhs) {
    BSStringPool::Entry * pEntry = aRhs.pData;
    if (pEntry != pData) {
        BSStringPool::Entry::Release(pData);
        pData = aRhs.pData;
        aRhs.pData = 0;
    }
    return *this;
}

bool BSFixedStringWCS::operator!() const {
    return pData == 0;
}

bool operator!=(const BSFixedStringWCS &aLhs, const wchar_t *apRhs) {
    bool bResult = aLhs == apRhs;
    return bResult == false;
}

bool operator==(const wchar_t *apLhs, const BSFixedStringWCS &aRhs) {
    return aRhs == apLhs;
}

bool operator!=(const wchar_t *apLhs, const BSFixedStringWCS &aRhs) {
    return !(aRhs == apLhs);
}

void UnitTestBSFixedString() {
}
