#pragma once
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSResource {

class AsyncStream;
class Location;

// The directory of all files of the game: in archives, loose, and in memory. A reader or a writer holds the lock of the directory.
namespace SDirectory2 {

class Cursor;

struct HandlePolicy {
public:
    HandlePolicy() {}
    ~HandlePolicy() {}

    static Cursor *Acquire(Cursor *&arpPtr) {
        Cursor *ptemp = arpPtr;
        arpPtr = 0;
        return ptemp;
    }
    static void ReleaseReader(Cursor *apPtr);
    static void ReleaseWriter(Cursor *apPtr);
};

template <class T>
struct ReaderHandlePolicy : public HandlePolicy {
public:
    ReaderHandlePolicy() {}
    ~ReaderHandlePolicy() {}

    static T *Acquire(T *&arpPtr) { return HandlePolicy::Acquire(arpPtr); }
    static void Release(T *apPtr) { ReleaseReader(apPtr); }
};

template <class T>
struct WriterHandlePolicy : public HandlePolicy {
public:
    WriterHandlePolicy() {}
    ~WriterHandlePolicy() {}

    static T *Acquire(T *&arpPtr) { return HandlePolicy::Acquire(arpPtr); }
    static void Release(T *apPtr) { ReleaseWriter(apPtr); }
};

typedef BSTSmartPointer<Cursor, ReaderHandlePolicy> ReaderHandle;
typedef BSTSmartPointer<Cursor, WriterHandlePolicy> WriterHandle;

void InitSDM();
void KillSDM();

ReaderHandle GetReader();
WriterHandle GetWriter();

void Register(const WriterHandle &arHandle, const ID &arID, const char *apNameText, Location *apLocation);
void Register(const WriterHandle &arHandle, const ID &arID, const BSFixedString &arNameText, Location *apLocation);
void ReplicateTo(const WriterHandle &arHandle, const ID &arID);
void ReplicateDirTo(const ID &arFrom, const ID &arTo, bool abReplace, unsigned int auiExt);

bool Retrieve(const ID &arID, BSTSmartPointer<Stream> &arspStream);
bool Retrieve(Cursor &arCursor, BSTSmartPointer<Stream> &arspStream);
bool Retrieve(Cursor &arCursor, BSTSmartPointer<AsyncStream> &arspStream);
bool Retrieve(Cursor &arCursor, const ID &arID, BSTSmartPointer<Stream> &arspStream);
bool Retrieve(Cursor &arCursor, const ID &arID, BSTSmartPointer<AsyncStream> &arspStream);
bool Goto(Cursor &arCursor, const ID &arID);
bool Next(Cursor &arCursor, ID &arID);
bool Next(Cursor &arCursor, ID &arID, BSTSmartPointer<Stream> &arspStream);
bool Exists(Cursor &arCursor, const ID &arID);
const BSFixedString &QName(Cursor &arCursor);
const ID &QID(Cursor &arCursor);
unsigned int QSize(Cursor &arCursor);

template <template <class> class Policy>
bool Retrieve(const BSTSmartPointer<Cursor, Policy> &arHandle, BSTSmartPointer<Stream> &arspStream) {
    return Retrieve(*GetPtr(arHandle), arspStream);
}
template <template <class> class Policy>
bool Retrieve(const BSTSmartPointer<Cursor, Policy> &arHandle, const ID &arID, BSTSmartPointer<Stream> &arspStream) {
    return Retrieve(*GetPtr(arHandle), arID, arspStream);
}
template <template <class> class Policy>
bool Retrieve(const BSTSmartPointer<Cursor, Policy> &arHandle, const ID &arID, BSTSmartPointer<AsyncStream> &arspStream) {
    return Retrieve(*GetPtr(arHandle), arID, arspStream);
}
template <template <class> class Policy>
bool Goto(const BSTSmartPointer<Cursor, Policy> &arHandle, const ID &arID) {
    return Goto(*GetPtr(arHandle), arID);
}
template <template <class> class Policy>
bool Next(const BSTSmartPointer<Cursor, Policy> &arHandle, ID &arID) {
    return Next(*GetPtr(arHandle), arID);
}
template <template <class> class Policy>
bool Next(const BSTSmartPointer<Cursor, Policy> &arHandle, ID &arID, BSTSmartPointer<Stream> &arspStream) {
    return Next(*GetPtr(arHandle), arID, arspStream);
}
template <template <class> class Policy>
const BSFixedString &QName(const BSTSmartPointer<Cursor, Policy> &arHandle) {
    return QName(*GetPtr(arHandle));
}
template <template <class> class Policy>
bool Exists(const BSTSmartPointer<Cursor, Policy> &arHandle, const ID &arID) {
    return Exists(*GetPtr(arHandle), arID);
}

}  // namespace SDirectory2

}  // namespace BSResource
