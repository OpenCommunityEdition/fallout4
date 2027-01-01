#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bssystem/bstsmartpointer.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class Location; class Stream; struct ArchiveRegisteredEvent; struct ID; struct NameFoundEvent; }

namespace BSResource {

struct NameFoundEvent {
private:
    NameFoundEvent(const BSResource::NameFoundEvent &);
public:
    NameFoundEvent(const char *apNameText, const BSResource::ID &arID, BSResource::Location &arLocation) :
        pNameText(apNameText),
        rID(arID),
        rLocation(arLocation) {
    }
    ~NameFoundEvent() {}
private:
    BSResource::NameFoundEvent & operator=(const BSResource::NameFoundEvent &);
public:
    const char *pNameText;
    const BSResource::ID &rID;
    BSResource::Location &rLocation;
};

struct ArchiveRegisteredEvent {
private:
    ArchiveRegisteredEvent(const BSResource::ArchiveRegisteredEvent &);
public:
    ArchiveRegisteredEvent(const char *apNameText, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &aspSource);
    ~ArchiveRegisteredEvent();
private:
    BSResource::ArchiveRegisteredEvent & operator=(const BSResource::ArchiveRegisteredEvent &);
public:
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;
    const char *pNameText;
};

class ArchiveFoundStreamCB {
public:
    virtual ~ArchiveFoundStreamCB() {}
    virtual void operator()(const char *, const char *, const BSResource::ID &) = 0;
};

// Opens the file with this name, from an archive or from the folder.
ErrorCode GetStream(const ID &arName, BSTSmartPointer<Stream> &arspStream);
ErrorCode GetAsyncStream(const ID &arName, BSTSmartPointer<AsyncStream> &arspStream);

}  // namespace BSResource
