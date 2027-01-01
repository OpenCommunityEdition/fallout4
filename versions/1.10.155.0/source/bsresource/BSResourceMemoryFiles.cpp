#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcememoryfiles.h"
#include "bsresource/bsresourcememoryfiles.local.h"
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

ErrorCode MemoryFileStream::DoGetInfo(Info &arResult) {
    return EC_UNSUPPORTED;
}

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
