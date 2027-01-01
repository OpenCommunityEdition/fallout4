#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"

extern const unsigned short usCRCTable[256];
static const unsigned short usCRCTable[256];
namespace { template <class T> void GetEntry(BSStringPool::Entry *&, const T *, bool); }
#undef BS_FILE
#define BS_FILE "BSFixedString.cpp"
bool operator==(const BSFixedStringW &, const wchar_t *);
bool operator==(const BSFixedStringWCS &, const wchar_t *);

namespace {

BucketTable::~BucketTable() {}

BucketTable::AlignedLock::AlignedLock() {
    uiVal = 0;
}

BucketTable::AlignedLock::~AlignedLock() {}

}  // namespace

void BucketTable::AlignedLock::LockForWrite() {
    unsigned int spinCount = 0;
    while (BSAtomicCompareExchange(reinterpret_cast<int *>(this), 0, -2147483648)) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
}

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
    BSStringPool::Entry *pentry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength)
        BSmemcpy(&pentry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    unsigned int uiFlags = apPrevEntry->uiFlags / 0x10000 * 0x10000 | 1;
    if (apPrevEntry)
        uiFlags |= abIsWChar << 15;
    pentry->uiFlags = uiFlags;
    pentry->pLeft = apPrevEntry->pLeft;
    apResult = apPrevEntry->pLeft = pentry;
}

BSStringPool::Entry *BSStringPool::Entry::Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull) {
    AutoMemContext tempMemContext(MC_CORE_STRING, true, BS_FILE, 545);
    unsigned __int64 uisize = static_cast<unsigned __int64>(auiLenInBytesWithNull) + 24;
    Entry *presult = static_cast<Entry *>(ourMalloc(uisize));
    BSmemset(presult, 0, uisize);
    presult->uiLengthOrPtr = auiStringLength;
    return presult;
}

void BSStringPool::Entry::CreateNoLink(BSStringPool::Entry *&apResult, const void *apString, unsigned int auiStringLength,
    unsigned int auiLenInBytesWithNull) {
    BSStringPool::Entry *pentry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength) {
        BSmemcpy(&pentry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
        apResult = pentry;
    } else {
        apResult = pentry;
    }
}

namespace {

void GetCRCTable(const unsigned short *&apCRCTable) {
    apCRCTable = &usCRCTable[0];
}

unsigned int GenerateCaseSensitiveCRC(unsigned short &ausCRC, const char *apString) {
    unsigned int uilen = 0;
    unsigned int uiCRC = 0;
    for (const char *p = apString; *p; ++p, ++uiCRC)
        uilen = usCRCTable[(uilen ^ *p) & 0xFF] ^ uilen >> 8;
    ausCRC = uilen;
    return uiCRC;
}

unsigned int GenerateCaseSensitiveCRC(unsigned short &ausCRC, const wchar_t *apString) {
    unsigned int uilen = 0;
    unsigned int uiCRC = 0;
    while (*apString) {
        wchar_t c = *apString++;
        uilen = usCRCTable[(uilen ^ c) & 0xFF] ^ uilen >> 8;
        uilen = usCRCTable[(uilen ^ c >> 8) & 0xFF] ^ uilen >> 8;
        ++uiCRC;
    }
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

BSFixedString::BSFixedString(const char *apString) : pData(0) {
    if (apString)
        GetEntry(pData, apString, false);
}

BSFixedString::BSFixedString(BSFixedString &&aRhs) {
    pData = aRhs.pData;
    aRhs.pData = 0;
}

BSFixedString &BSFixedString::operator=(BSFixedString &&aRhs) {
    BSStringPool::Entry *temp = aRhs.pData;
    BSStringPool::Entry *dest_val = pData;
    if (temp != dest_val) {
        pData = temp;
        aRhs.pData = dest_val;
    }
    return *this;
}

bool BSFixedString::operator!() const {
    return !pData;
}

bool operator!=(const BSFixedString &aLhs, const char *apRhs) {
    return !(aLhs == apRhs);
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

BSFixedStringW::BSFixedStringW(const wchar_t *apString) : pData(0) {
    if (apString)
        GetEntry(pData, apString, false);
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
    return !(aLhs == apRhs);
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

BSFixedStringCS::BSFixedStringCS(const char *apString) : pData(0) {
    if (apString)
        GetEntry(pData, apString, true);
}

BSFixedStringCS::BSFixedStringCS(BSFixedStringCS &&aRhs) {
    pData = aRhs.pData;
    aRhs.pData = 0;
}

BSFixedStringCS &BSFixedStringCS::operator=(BSFixedStringCS &&aRhs) {
    if (aRhs.pData != pData) {
        BSStringPool::Entry::Release(pData);
        pData = aRhs.pData;
        aRhs.pData = 0;
    }
    return *this;
}

bool BSFixedStringCS::operator!() const {
    return !pData;
}

bool operator!=(const BSFixedStringCS &aLhs, const char *apRhs) {
    return !(aLhs == apRhs);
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

BSFixedStringWCS::BSFixedStringWCS(const wchar_t *apString) : pData(0) {
    if (apString)
        GetEntry(pData, apString, true);
}

BSFixedStringWCS::BSFixedStringWCS(BSFixedStringWCS &&aRhs) {
    pData = aRhs.pData;
    aRhs.pData = 0;
}

BSFixedStringWCS &BSFixedStringWCS::operator=(BSFixedStringWCS &&aRhs) {
    if (aRhs.pData != pData) {
        BSStringPool::Entry::Release(pData);
        pData = aRhs.pData;
        aRhs.pData = 0;
    }
    return *this;
}

bool BSFixedStringWCS::operator!() const {
    return !pData;
}

bool operator!=(const BSFixedStringWCS &aLhs, const wchar_t *apRhs) {
    return !(aLhs == apRhs);
}

bool operator==(const wchar_t *apLhs, const BSFixedStringWCS &aRhs) {
    return aRhs == apLhs;
}

bool operator!=(const wchar_t *apLhs, const BSFixedStringWCS &aRhs) {
    return !(aRhs == apLhs);
}

void UnitTestBSFixedString() {
}
