#include "bscore/bseventflags.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourceloosefiles.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"

namespace BSSystemFileStreamer { bool QEnabled(); }
namespace BSSystemFileStreamer { void WaitOnSignalCount(volatile unsigned int *, unsigned int, bool, BSEventFlag *); }
namespace BSSystemFileStreamer { bool RequestAt(const BSSystemFile *, const ID &, unsigned __int64, unsigned __int64, unsigned int, BSEventFlag *); }
namespace BSResource { extern __declspec(thread) bool bEnableSignalOnPrefetch; }
namespace BSSystemFileStreamer { void Signal(); }
namespace BSResource { extern __declspec(thread) unsigned int PrefetchedWhileDisabled; }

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

ErrorCode LooseFileAsyncStream::DoWait(unsigned __int64 &auiTransferred, bool abBlock) {
    return WaitOperation(auiTransferred, abBlock);
}

ErrorCode LooseFileAsyncStream::DoGetInfo(Info &arResult) {
    return GetFileInfo(arResult);
}

ErrorCode LooseFileAsyncChild::DoWait(unsigned __int64 &auiTransferred, bool abBlock) {
    return WaitOperation(auiTransferred, abBlock);
}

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
