#include "bscore/bseventflags.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourceloosefiles.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"

namespace BSSystemFileStreamer { bool QEnabled(); }
namespace BSSystemFileStreamer { void WaitOnSignalCount(volatile unsigned int *, unsigned int, bool, BSEventFlag *); }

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
