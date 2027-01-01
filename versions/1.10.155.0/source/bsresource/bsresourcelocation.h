#pragma once
#include <windows.h>
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bsresource/bsresourceconstants.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class Location; class LocationTraverser; class Stream; struct Info; }

namespace BSResource {

struct Info {
    Info() :
        uiFileSize(0) {
        BSmemset(&ModifyTime, 0, sizeof(ModifyTime));
        BSmemset(&CreateTime, 0, sizeof(CreateTime));
    }
    _FILETIME ModifyTime;
    _FILETIME CreateTime;
    unsigned __int64 uiFileSize;
};

class Location {
public:
    virtual ~Location() { Unmount(); }
private:
    virtual BSResource::ErrorCode DoMount() { return BSResource::EC_NONE; }
    virtual void DoUnmount() {}
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *) = 0;
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *) {
        return BSResource::EC_UNSUPPORTED;
    }
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &) = 0;
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::LocationTraverser *) {
        return BSResource::EC_UNSUPPORTED;
    }
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::Location *&) {
        return BSResource::EC_UNSUPPORTED;
    }
    virtual BSResource::ErrorCode DoDelete(const char *) { return BSResource::EC_UNSUPPORTED; }
    virtual const char * DoGetName() const { return 0; }
    virtual unsigned int DoQBufferHint() const { return 0x10000; }
    virtual unsigned int DoGetMinimumAsyncPacketSize() const { return 0x10000; }
    Location(const BSResource::Location &);
protected:
    Location() : bMounted(false) {}
    void SetMounted(bool abMounted) { bMounted = abMounted; }
public:
    BSResource::ErrorCode Mount() {
        if (!bMounted) {
            BSResource::ErrorCode eDoMount = DoMount();
            if (eDoMount == BSResource::EC_NONE)
                bMounted = true;
            return eDoMount;
        }
        return BSResource::EC_NONE;
    }
    void Unmount() {
        if (bMounted)
            DoUnmount();
    }
    unsigned int QBufferHint() const { return DoQBufferHint(); }
    unsigned int GetMinimumAsyncPacketSize() const { return DoGetMinimumAsyncPacketSize(); }
    BSResource::ErrorCode CreateStream(const char *apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arpResult, BSResource::Location *&arpLocation, bool abWritable, BSResource::LocationTraverser *apTraverser) {
        if (apPath)
            return DoCreateAsyncStream(apPath, arpResult, arpLocation, abWritable, apTraverser);
        return BSResource::EC_INVALID_PATH;
    }
    BSResource::ErrorCode CreateStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::LocationTraverser *);
    BSResource::ErrorCode CreateStream(const char *apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arpResult, bool abWritable, BSResource::LocationTraverser *apTraverser);
    BSResource::ErrorCode CreateStream(const char *apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arpResult, BSResource::Location *&abWritable, BSResource::LocationTraverser *apTraverser);
    BSResource::ErrorCode CreateStream(const char *apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arpResult, BSResource::Location *&arpLocation, bool abWritable, BSResource::LocationTraverser *apTraverser) {
        if (apPath)
            return DoCreateStream(apPath, arpResult, arpLocation, abWritable, apTraverser);
        return BSResource::EC_INVALID_PATH;
    }
    BSResource::ErrorCode CreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::LocationTraverser *);
    BSResource::ErrorCode CreateStream(const char *apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arpResult, bool abWritable, BSResource::LocationTraverser *apTraverser);
    BSResource::ErrorCode CreateAsyncStream(const char *apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arpResult, BSResource::Location *&abWritable, BSResource::LocationTraverser *apTraverser);
    BSResource::ErrorCode CreateAsyncStream(const char *apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arpResult, BSResource::Location *&arpLocation, bool abWritable, BSResource::LocationTraverser *apTraverser) {
        if (apPath)
            return DoCreateAsyncStream(apPath, arpResult, arpLocation, abWritable, apTraverser);
        return BSResource::EC_INVALID_PATH;
    }
    BSResource::ErrorCode CreateAsyncStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::LocationTraverser *);
    BSResource::ErrorCode CreateAsyncStream(const char *apPath, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arpResult, bool abWritable, BSResource::LocationTraverser *apTraverser);
    BSResource::ErrorCode TraversePrefix(const char *apPrefix, BSResource::LocationTraverser &arTraverser) {
        return DoTraversePrefix(apPrefix, arTraverser);
    }
    BSResource::ErrorCode GetInfo(const char *apPath, BSResource::Info &arResult, BSResource::Location *&arpLocation) {
        return DoGetInfo(apPath, arResult, arpLocation);
    }
    BSResource::ErrorCode GetInfo(const char *apPath, BSResource::Info &arResult, BSResource::LocationTraverser *arpLocation) {
        return DoGetInfo(apPath, arResult, arpLocation);
    }
    BSResource::ErrorCode Delete(const char *apPath) { return DoDelete(apPath); }
    const char *GetName() const { return DoGetName(); }
private:
    BSResource::Location & operator=(const BSResource::Location &);
    static const unsigned int uiDefaultBufferHint;
    bool bMounted;
};

class LocationTraverser {
protected:
    virtual ~LocationTraverser() {}
private:
    virtual void ProcessName(const char *, BSResource::Location &) = 0;
public:
    void operator()(const char *apNameText, BSResource::Location &arSource) { ProcessName(apNameText, arSource); }
};

}  // namespace BSResource
