#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcememoryfiles.h"
#include "bsresource/bsresourcememoryfiles.local.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSResource {

MemoryFileBuffer::MemoryFileBuffer(unsigned __int64 aiSize, const BSFixedString &arName) : iSize(aiSize), Name(arName) {}

MemoryFileBuffer::~MemoryFileBuffer() {}

unsigned __int64 MemoryFileBuffer::QSize() const {
    return iSize;
}

const BSFixedString &MemoryFileBuffer::QName() const {
    return Name;
}

MemoryFileStream::MemoryFileStream(const BSTSmartPointer<MemoryFileBuffer> &arspBuffer) :
    Stream(static_cast<unsigned int>(arspBuffer->QSize()), false), spBuffer(arspBuffer), uiFilePos(0) {
}

MemoryFileStream::~MemoryFileStream() {}

MemoryFileStream::MemoryFileStream(const MemoryFileStream &arRhs) : Stream(arRhs), spBuffer(arRhs.spBuffer), uiFilePos(0) {}

ErrorCode MemoryFileStream::DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspResult) const {
    return EC_UNSUPPORTED;
}

ErrorCode MemoryFileStream::DoOpen() {
    uiFilePos = 0;
    return EC_NONE;
}

ErrorCode MemoryFileStream::DoWrite(const void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiWrite) const {
    return EC_UNSUPPORTED;
}

void MemoryFileStream::DoClose() {}

bool MemoryFileStream::DoGetName(BSFixedString &arResult) const {
    arResult = spBuffer->QName();
    return true;
}

ErrorCode MemoryFileStream::DoGetInfo(Info &arResult) {
    return EC_UNSUPPORTED;
}

MemoryFileLocation::~MemoryFileLocation() {}

}  // namespace BSResource

BSResource::ErrorCode BSResource::MemoryFileLocation::DoCreateStream(const char *apPath,
    BSTSmartPointer<BSResource::Stream> &arspResult, BSResource::Location *&arpLocation, bool abWriteable,
    BSResource::LocationTraverser *apTraverser) {
    ErrorCode eresult;
    if (abWriteable) {
        eresult = EC_UNSUPPORTED;
    } else {
        ID *pID = &ID(apPath);
        eresult = CreateStream(*pID, arspResult);
        if (!eresult) {
            arpLocation = this;
            if (apTraverser)
                (*apTraverser)(apPath, *this);
        }
    }
    return eresult;
}

namespace BSResource {

ErrorCode MemoryFileLocation::DoCreateAsyncStream(const char *apString,
                                                  BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer,
                                                  Location *&arValue, bool abValue, LocationTraverser *apLocationTraverser) {
    return EC_UNSUPPORTED;
}

ErrorCode MemoryFileLocation::DoTraversePrefix(const char *apString, LocationTraverser &arLocationTraverser) {
    return EC_UNSUPPORTED;
}

ErrorCode MemoryFileLocation::DoGetInfo(const char *apString, Info &arInfo, LocationTraverser *apLocationTraverser) {
    return EC_UNSUPPORTED;
}

ErrorCode MemoryFileLocation::DoGetInfo(const char *apString, Info &arInfo, Location *&arValue) {
    return EC_UNSUPPORTED;
}

ErrorCode MemoryFileLocation::DoDelete(const char *apString) {
    return EC_UNSUPPORTED;
}

const char *MemoryFileLocation::DoGetName() const {
    return 0;
}

}  // namespace BSResource
