#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcelocation.h"
#include "bssystem/bsfixedstring.h"

template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class LocationTraverser; class MemoryFileBuffer; class Stream; struct ID; struct Info; }

namespace BSResource {

class MemoryFileLocation : public BSResource::Location {
public:
    MemoryFileLocation(const char * apName);
    virtual ~MemoryFileLocation();
    bool Install(const BSResource::ID & arID, const BSFixedString & arName, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspSource);
    void Remove(const BSResource::ID & arID);
    BSResource::ErrorCode CreateStream(const BSResource::ID & arID, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream);
private:
    virtual BSResource::ErrorCode DoCreateStream(const char * apPath, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspResult, BSResource::Location *& arpLocation, bool abWriteable, BSResource::LocationTraverser * apTraverser);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::Location *&);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoDelete(const char *);
    virtual const char * DoGetName() const;
    BSTHashMap<BSResource::ID, BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> BufferMap;  // 0x10
    BSReadWriteLock MapProtect;  // 0x40
    BSFixedString Name;  // 0x48
};

}  // namespace BSResource
