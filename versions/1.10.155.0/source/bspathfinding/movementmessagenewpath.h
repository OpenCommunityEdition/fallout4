#pragma once
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementMessagePathEvent : public MovementMessage {
public:
    virtual ~MovementMessagePathEvent();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & QRequest() const { return spRequest; }
protected:
    MovementMessagePathEvent(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    MovementMessagePathEvent() {}
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x10
};

class MovementMessageNewPath : public MovementMessagePathEvent {
public:
    MovementMessageNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    MovementMessageNewPath() {}
    virtual ~MovementMessageNewPath() {}
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const { return spPath; }
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
protected:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x18
};

class MovementMessageUpdateRequestImmediate : public MovementMessageNewPath {
public:
    MovementMessageUpdateRequestImmediate(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    MovementMessageUpdateRequestImmediate();
    virtual ~MovementMessageUpdateRequestImmediate() {}
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
};

class MovementMessagePathComplete : public MovementMessagePathEvent {
public:
    MovementMessagePathComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath);
    MovementMessagePathComplete();
    virtual ~MovementMessagePathComplete();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const;
protected:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x18
};

class MovementMessagePathFailed : public MovementMessagePathEvent {
public:
    MovementMessagePathFailed(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath);
    MovementMessagePathFailed();
    virtual ~MovementMessagePathFailed();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const { return spPath; }
protected:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x18
};

class MovementMessagePathCleared : public MovementMessagePathEvent {
public:
    MovementMessagePathCleared(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath);
    MovementMessagePathCleared();
    virtual ~MovementMessagePathCleared();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const;
protected:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x18
};
