#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcelocation.h"
#include "bssystem/bsfixedstring.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class LocationTraverser; class LooseFileLocation; class Stream; struct Info; }

namespace BSResource {

class LooseFileLocation : public BSResource::Location {
    LooseFileLocation(const BSResource::LooseFileLocation &apPrefix);
public:
    LooseFileLocation(const char *apPrefix, unsigned int auiMinimumAsyncPacketSize, bool abAsyncSupported) :
        Prefix(apPrefix),
        uiMinimumAsyncPacketSize(auiMinimumAsyncPacketSize),
        bAsyncSupported(abAsyncSupported) {
    }
    LooseFileLocation(const char *apPrefix) : Prefix(apPrefix), uiMinimumAsyncPacketSize(0x10000), bAsyncSupported(false) {}
    virtual ~LooseFileLocation() {}
    const BSFixedString & QPrefix() const { return Prefix; }
    const bool QAsyncSupported() const;
    BSResource::ErrorCode CreateStreamFromNames(const char *apDirName, const char *apFileName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &apResult, BSResource::Location *&arpLocation, bool abWritable);
    BSResource::ErrorCode CreateAsyncStreamFromNames(const char *apDirName, const char *apFileName, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspResult, BSResource::Location *&arpLocation, bool abWritable);
    static void BuildCannonicalNames(const char *apPath, char *apDirName, char *apFileName);
    BSResource::ErrorCode RenameFile(const char *apSourcePath, const char *apDestPath);
    BSResource::ErrorCode DeleteFileA(const char *apSourcePath);
    bool GetLocationFreeSpace(unsigned __int64 &arFreeSpace) const;
protected:
    static bool FileExists(const char *apCanonicalFullPath, unsigned int &auiTotalSize);
    static bool DirectoryExists(const char *apCanonicalFullPath);
    static void ConvertSeparators(char *apDest, const char *apSource);
    void SetPrefix(const BSFixedString &);
    void SetAsyncSupported(bool);
private:
    const BSResource::LooseFileLocation & operator=(const BSResource::LooseFileLocation &);
    virtual BSResource::ErrorCode DoCreateStream(const char *apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspResult, BSResource::Location *&arpLocation, bool abWritable, BSResource::LocationTraverser *apTraverser);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspResult, BSResource::Location *&arpLocation, bool abWritable, BSResource::LocationTraverser *apTraverser);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *apPrefix, BSResource::LocationTraverser &arTraverser);
    virtual BSResource::ErrorCode DoGetInfo(const char *apPath, BSResource::Info &arResult, BSResource::Location *&apTraverser);
    virtual BSResource::ErrorCode DoGetInfo(const char *apPath, BSResource::Info &arResult, BSResource::LocationTraverser *apTraverser);
    virtual BSResource::ErrorCode DoDelete(const char *apPath);
    virtual const char *DoGetName() const;
    virtual unsigned int DoGetMinimumAsyncPacketSize() const;
    static const unsigned int uiDefaultPacketSize;
    BSFixedString Prefix;
    unsigned int uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

}  // namespace BSResource
