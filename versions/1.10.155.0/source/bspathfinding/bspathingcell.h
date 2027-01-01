#pragma once
#include "bssystem/bstsmartpointer.h"

class BSPathingCell;
class BSPathingNumericIDVisitor;
class BSPathingSpace;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class bhkWorld;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell() {}
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite &) const = 0;
    virtual void Read(BSPathingStreamRead &) = 0;
    virtual void FixupNumericID(BSPathingNumericIDVisitor &) = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bhkWorld * GetBhkWorld() const = 0;
    virtual bool QValid() const = 0;
    virtual bool QAttached() const = 0;
    virtual bool QLoaded() const = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &) const = 0;
#ifdef BETAVERSION
    virtual void PrintCellName(char *, unsigned int) const = 0;
#endif
protected:
    BSPathingCell() {}
};
