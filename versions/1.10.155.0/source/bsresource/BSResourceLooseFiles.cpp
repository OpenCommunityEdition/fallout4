#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceloosefiles.local.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"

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

LooseFileAsyncBase::FunctorType::FunctorType() : uiTransferred(0) {}

LooseFileAsyncBase::FunctorType::~FunctorType() {}

const BSSystemFile &LooseFileAsyncStream::QFile() const {
    return File;
}

Location *LooseFileStream::QLocation() const {
    return pLocation;
}

}}  // namespace BSResource
