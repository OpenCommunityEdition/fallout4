#pragma once
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementMessage;
struct IPathFollowerAction;

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
    virtual unsigned int GetMessageType() const { return GetType(); }
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite &) const = 0;
    virtual void Read(BSPathingStreamRead &) = 0;
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
    virtual IPathFollowerAction * GetPathFollowerActionInterface();
private:
    MovementMessage(const MovementMessage &);
public:
    MovementMessage() {}
    static unsigned int GetClassType();
private:
    const MovementMessage & operator=(const MovementMessage &);
};

namespace BSPathingStream {

template <>
struct Trait<BSTSmartPointer<MovementMessage> > {
    typedef BSTPathingFactoryManager<MovementMessage, BSTSmartPointerIntrusiveRefCount, 64> FactoryManager;

    static bool Write(BSPathingStreamWrite &arStream, const BSTSmartPointer<MovementMessage> &arspVal) {
        return FactoryManager::Write(arStream, arspVal);
    }

    static bool Read(BSPathingStreamRead &arStream, BSTSmartPointer<MovementMessage> &arspVal) {
        return FactoryManager::Read(arStream, arspVal);
    }
};

}  // namespace BSPathingStream
