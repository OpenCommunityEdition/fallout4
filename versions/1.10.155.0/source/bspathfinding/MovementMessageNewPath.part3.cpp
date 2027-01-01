#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <atomic>
#include <locale>

// @f4 0x142554190
// MovementMessagePathEvent::MovementMessagePathEvent   movementmessagenewpath.cpp:54
namespace f4m_1425541a0 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessagePathEvent : RC { virtual ~MovementMessagePathEvent(); W<void*> m10; MovementMessagePathEvent(); };
// src: RTTI
MovementMessagePathEvent::MovementMessagePathEvent() : m10(0) {}
}   // namespace f4m_1425541a0

// @f4 0x142555070
// BSTDerivedCreator<MovementMessageNewPath,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142555080 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class BSPathingRequest;
class BSPathingSolution;

template<class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw();
private:
    T* ptr;
};

class MovementMessagePathEvent : public MovementMessage {
public:
    virtual ~MovementMessagePathEvent();
    BSTSmartPointer<BSPathingRequest> request;
};

class MovementMessageNewPath : public MovementMessagePathEvent {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    virtual ~MovementMessageNewPath();
    BSTSmartPointer<BSPathingSolution> path;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142555080
MovementMessage* BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Create() const
{
    return new MovementMessageNewPath;
}
}   // namespace f4m_142555080
