#pragma once
#include "bssystem/bstsmartpointer.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Location; class Stream; struct ArchiveRegisteredEvent; struct ID; struct NameFoundEvent; }

namespace BSResource {

struct NameFoundEvent {
private:
    NameFoundEvent(const BSResource::NameFoundEvent &);
public:
    NameFoundEvent(const char * apNameText, const BSResource::ID & arID, BSResource::Location & arLocation);
    ~NameFoundEvent();
private:
    BSResource::NameFoundEvent & operator=(const BSResource::NameFoundEvent &);
public:
    const char * pNameText;  // 0x0
    const BSResource::ID & rID;  // 0x8
    BSResource::Location & rLocation;  // 0x10
};

struct ArchiveRegisteredEvent {
private:
    ArchiveRegisteredEvent(const BSResource::ArchiveRegisteredEvent &);
public:
    ArchiveRegisteredEvent(const char * apNameText, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & aspSource);
    ~ArchiveRegisteredEvent();
private:
    BSResource::ArchiveRegisteredEvent & operator=(const BSResource::ArchiveRegisteredEvent &);
public:
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;  // 0x0
    const char * pNameText;  // 0x8
};

class ArchiveFoundStreamCB {
public:
    virtual ~ArchiveFoundStreamCB();
    virtual void operator()(const char *, const char *, const BSResource::ID &) = 0;
};

}  // namespace BSResource
