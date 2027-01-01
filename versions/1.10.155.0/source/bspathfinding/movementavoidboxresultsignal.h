#pragma once
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

class MovementAvoidBoxResultSignal;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementAvoidBoxResultSignal {
public:
    enum RESULT_TYPE {
        RESULT_INVALID = -1,
        RESULT_FAIL,
        RESULT_PASS,
    };
    class Result {
    public:
        Result(const MovementAvoidBoxResultSignal::Result &);
        Result() : eType(RESULT_INVALID) {}
        const MovementAvoidBoxResultSignal::Result & operator=(const MovementAvoidBoxResultSignal::Result & arResult);
        MovementAvoidBoxResultSignal::RESULT_TYPE eType;  // 0x0
        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;  // 0x8
    };
private:
    MovementAvoidBoxResultSignal(const MovementAvoidBoxResultSignal &);
public:
    MovementAvoidBoxResultSignal() : eState(0) {}
    ~MovementAvoidBoxResultSignal() {}
    void Get(MovementAvoidBoxResultSignal::Result &);
    bool TryGet(MovementAvoidBoxResultSignal::Result & arRetValue);
    void Set(const MovementAvoidBoxResultSignal::Result & arValue);
    bool TrySet(const MovementAvoidBoxResultSignal::Result &);
private:
    const MovementAvoidBoxResultSignal & operator=(const MovementAvoidBoxResultSignal &);
    static const unsigned int INVALID;
    static const unsigned int EMPTY;
    static const unsigned int AVAILABLE;
    MovementAvoidBoxResultSignal::Result Value;  // 0x0
    volatile unsigned int eState;  // 0x10
};
