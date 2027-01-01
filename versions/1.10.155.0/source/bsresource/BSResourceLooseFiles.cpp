#include <string.h>
#include "bscore/bseventflags.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourceloosefiles.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"

namespace BSResource { unsigned int QPathSeparator(); }
namespace BSSystemFileStreamer { bool QEnabled(); }
namespace BSSystemFileStreamer { void WaitOnSignalCount(volatile unsigned int *, unsigned int, bool, BSEventFlag *); }
namespace BSSystemFileStreamer { bool RequestAt(const BSSystemFile *, const ID &, unsigned __int64, unsigned __int64, unsigned int, BSEventFlag *); }
namespace BSResource { extern __declspec(thread) bool bEnableSignalOnPrefetch; }
namespace BSSystemFileStreamer { void Signal(); }
namespace BSResource { extern __declspec(thread) unsigned int PrefetchedWhileDisabled; }
namespace BSSystemFileStreamer {
BSSystemFile::ErrorCode ReadAtAsync(const BSSystemFile *apFile, const ID &arID, void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned int auiPriority,
                                    volatile unsigned int *apSignal, unsigned int &arSignalsToWait, BSEventFlag *apEventFlag, bool abCache, unsigned __int64 *apRead);
}
#undef BS_FILE
#define BS_FILE "BSResourceLooseFiles.cpp"

namespace BSResource {

ErrorCode TranslateErrorCode(BSSystemFile::ErrorCode aeErrorCode) {
    switch (aeErrorCode) {
    case BSSystemFile::EC_INVALID_PATH:
        return static_cast<ErrorCode>(aeErrorCode - 2);
    case BSSystemFile::EC_NOT_EXIST:
        return EC_NOT_EXIST;
    case BSSystemFile::EC_INVALID_FILE:
        return EC_FILE_ERROR;
    case BSSystemFile::EC_NONE:
        return EC_NONE;
    }
    return EC_FILE_ERROR;
}

}  // namespace BSResource

namespace BSResource { namespace {

TranslatedPath::~TranslatedPath() {}

void BuildLooseFilePath(char *apDest, unsigned int auiLen, const char *apPrefix, const char *apDirName, const char *apFileName) {
    *apDest = '\0';
    if (apPrefix)
        BSstrcat(apDest, auiLen, apPrefix);
    if (apDirName)
        BSstrcat(apDest, auiLen, apDirName);
    if (apFileName)
        BSstrcat(apDest, auiLen, apFileName);
}

void PrefetchFromSystemFile(const BSSystemFile &arFile, const BSSystemFileStreamer::ID &arPathID, unsigned __int64 auiBytes,
                            unsigned __int64 auiOffset, unsigned int auiPriority) {
    if (BSSystemFileStreamer::RequestAt(&arFile, arPathID, auiBytes, auiOffset, auiPriority, 0)) {
        if (bEnableSignalOnPrefetch)
            BSSystemFileStreamer::Signal();
        else
            ++PrefetchedWhileDisabled;
    }
}

LooseFileSBTraits::LooseFileSBTraits() {}

LooseFileSBTraits::~LooseFileSBTraits() {}

LooseFileStreamBase::LooseFileStreamBase(const BSFixedString &aPrefix, const BSFixedString &aDirName, const BSFixedString &aFileName) :
                                         Prefix(aPrefix), DirName(aDirName), FileName(aFileName) {}

LooseFileStreamBase::~LooseFileStreamBase() {
    File = BSSystemFile();
}

void LooseFileStreamBase::CloseFile() {
    File = BSSystemFile();
}

LooseFileAsyncBase::FunctorType::FunctorType() : uiTransferred(0) {}

LooseFileAsyncBase::FunctorType::~FunctorType() {}

void LooseFileAsyncBase::FunctorType::operator()(BSSystemFile::ErrorCode aeErrorCode, unsigned __int64 aiValue) {
    uiTransferred = aiValue;
}

LooseFileAsyncBase::LooseFileAsyncBase(const LooseFileAsyncBase &arRhs) : Params(0, false, nullptr), PathID(arRhs.PathID), pCurrentBuffer(nullptr), bUseStreamer(false) {}

LooseFileAsyncBase::LooseFileAsyncBase(const BSSystemFileStreamer::ID &arPathID) : Params(0, false, nullptr), PathID(arPathID), pCurrentBuffer(nullptr), bUseStreamer(false) {}

ErrorCode LooseFileAsyncBase::PrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned int auiPriority,
                                         const BSSystemFile &arFile) const {
    if (BSSystemFileStreamer::RequestAt(&arFile, PathID, auiBytes, auiOffset, auiPriority, 0)) {
        if (bEnableSignalOnPrefetch)
            BSSystemFileStreamer::Signal();
        else
            ++PrefetchedWhileDisabled;
    }
    return EC_NONE;
}

LooseFileAsyncChild::~LooseFileAsyncChild() {}

const BSSystemFile &LooseFileAsyncStream::QFile() const {
    return File;
}

const BSSystemFileStreamer::ID &LooseFileAsyncStream::QPathID() const { return LooseFileStreamBase::PathID; }

ErrorCode LooseFileAsyncStream::DoWait(unsigned __int64 &auiTransferred, bool abBlock) {
    return WaitOperation(auiTransferred, abBlock);
}

ErrorCode LooseFileAsyncStream::DoGetInfo(Info &arResult) {
    return GetFileInfo(arResult);
}

ErrorCode LooseFileAsyncChild::DoWait(unsigned __int64 &auiTransferred, bool abBlock) {
    return WaitOperation(auiTransferred, abBlock);
}

void LooseFileStream::UpdateTotalSize(unsigned __int64 auiPos) {
    if (auiPos > QTotalSize()) {
        BSASSERT(805, auiPos <= 0xFFFFFFFF, "need 64bit file size");
        SetTotalSize(static_cast<unsigned int>(auiPos));
    }
}

void LooseFileStream::UpdateTotalSize() { UpdateTotalSize(uiFilePos); }

Location *LooseFileStream::QLocation() const {
    return pLocation;
}

ErrorCode LooseFileStream::DoPrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned int auiPriority) const {
    if (BSSystemFileStreamer::RequestAt(&File, PathID, auiBytes, auiOffset, auiPriority, 0)) {
        if (bEnableSignalOnPrefetch)
            BSSystemFileStreamer::Signal();
        else
            ++PrefetchedWhileDisabled;
    }
    return EC_NONE;
}

ErrorCode LooseFileStream::DoStartTaggedPrioritizedRead(void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned int auiPriority,
                                                        volatile unsigned int *apuiCompletionTagOut, unsigned int &aruiCompletionTagWaitValue, BSEventFlag *apEventFlag) const {
    ErrorCode eresult = EC_UNSUPPORTED;
    if (BSSystemFileStreamer::ReadAtAsync(&File, PathID, apBuffer, auiBytes, auiOffset, auiPriority, apuiCompletionTagOut, aruiCompletionTagWaitValue, apEventFlag, true, nullptr) ==
        BSSystemFile::EC_NONE)
        eresult = EC_NONE;
    return eresult;
}

ErrorCode LooseFileStream::DoWaitTags(volatile unsigned int *apuiCompletionTag, unsigned int auiCompletionTagWaitValue,
                                      BSEventFlag *apEventFlag) const {
    if (BSSystemFileStreamer::QEnabled()) {
        BSSystemFileStreamer::WaitOnSignalCount(apuiCompletionTag, auiCompletionTagWaitValue, true, apEventFlag);
        return EC_NONE;
    }
    return EC_UNSUPPORTED;
}

ErrorCode LooseFileStream::DoGetInfo(Info &arResult) {
    return GetFileInfo(arResult);
}

unsigned __int64 LooseFileStream::DoGetKey() const {
    return static_cast<unsigned __int64>(PathID) << 32;
}

}}  // namespace BSResource

BSResource::ErrorCode BSResource::LooseFileLocation::RenameFile(const char *apSourcePath, const char *apDestPath) {
    char sourcePath[259];
    char destPath[259];
    BSstrcpy(sourcePath, 259, Prefix.QString());
    BSstrcat(sourcePath, 259, apSourcePath);
    char *pdest = sourcePath;
    char *p = sourcePath;
    int c;
    while (c = *pdest++) {
        if (c == 47 || c == 92)
            *p++ = BSResource::QPathSeparator();
        else
            *p++ = c;
    }
    BSstrcpy(destPath, 259, Prefix.QString());
    BSstrcat(destPath, 259, apDestPath);
    char *pSrc = destPath;
    char *pDst = destPath;
    int iValue;
    while (iValue = *pSrc++) {
        if (iValue == 47 || iValue == 92)
            *pDst++ = BSResource::QPathSeparator();
        else
            *pDst++ = iValue;
    }
    switch (BSSystemFile::RenameFile(sourcePath, destPath, true)) {
    case BSSystemFile::EC_NONE:
        return EC_NONE;
    case BSSystemFile::EC_INVALID_FILE:
        return EC_FILE_ERROR;
    case BSSystemFile::EC_NOT_EXIST:
        return EC_NOT_EXIST;
    case BSSystemFile::EC_INVALID_PATH:
        return EC_INVALID_PATH;
    default:
        return EC_FILE_ERROR;
    }
}

BSResource::ErrorCode BSResource::LooseFileLocation::DeleteFileA(const char *apSourcePath) {
    char path[259];
    BSstrcpy(path, 259, Prefix.QString());
    BSstrcat(path, 259, apSourcePath);
    int c = path[0];
    char *pdest = path;
    char *p = path;
    while (c) {
        ++pdest;
        if (c == 47 || c == 92)
            *p = BSResource::QPathSeparator();
        else
            *p = c;
        c = *pdest;
        ++p;
    }
    switch (BSSystemFile::DeleteFileA(path)) {
    case BSSystemFile::EC_NONE:
        return EC_NONE;
    case BSSystemFile::EC_INVALID_FILE:
        return EC_FILE_ERROR;
    case BSSystemFile::EC_NOT_EXIST:
        return EC_NOT_EXIST;
    case BSSystemFile::EC_INVALID_PATH:
        return EC_INVALID_PATH;
    default:
        return EC_FILE_ERROR;
    }
}

namespace BSResource {

ErrorCode LooseFileLocation::DoGetInfo(const char *apPath, Info &arResult, Location *&apTraverser) {
    ErrorCode eDoGetInfo = LooseFileLocation::DoGetInfo(apPath, arResult, 0);
    if (eDoGetInfo == EC_NONE) {
        apTraverser = this;
        return EC_NONE;
    }
    return eDoGetInfo;
}

const char *LooseFileLocation::DoGetName() const {
    return Prefix.QString();
}

unsigned int LooseFileLocation::DoGetMinimumAsyncPacketSize() const {
    return uiMinimumAsyncPacketSize;
}

}  // namespace BSResource

void UnitTestBSResourceLooseFiles() {}
