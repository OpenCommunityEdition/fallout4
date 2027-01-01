#pragma once
#include "scaleform/kernel/sf_threads.h"

namespace Scaleform { class AcquireInterface; class Event; class Semaphore; class Waitable; }

namespace Scaleform {

struct Waitable_SingleWaitData {
    Waitable_SingleWaitData(Scaleform::Waitable *, Scaleform::Event *);
    Scaleform::Waitable * pWaitable;  // 0x0
    Scaleform::Event * pEvent;  // 0x8
};

struct AcquireInterface_AcquireDesc {
    AcquireInterface_AcquireDesc(Scaleform::Waitable **, unsigned int, Scaleform::Event *, Scaleform::AcquireInterface **);
    bool AddHandlers(void (*)(void *));
    void RemoveHandlers(void (*)(void *));
    Scaleform::Waitable ** pWaitList;  // 0x0
    unsigned int WaitCount;  // 0x8
    Scaleform::Event * pEvent;  // 0x10
    Scaleform::AcquireInterface ** pAcquireList;  // 0x18
};

struct AcquireInterface_AcquireList {
    AcquireInterface_AcquireList(Scaleform::Waitable **, unsigned int);
    ~AcquireInterface_AcquireList();
    Scaleform::AcquireInterface ** pList;  // 0x0
    Scaleform::AcquireInterface * StaticList[32];  // 0x8
};

class SemaphoreWaitableIncrement : public Scaleform::Waitable, public Scaleform::AcquireInterface {
public:
    virtual void AddRef();
    virtual void Release(unsigned int);
    SemaphoreWaitableIncrement(Scaleform::Semaphore *, int);
    SemaphoreWaitableIncrement();
    virtual ~SemaphoreWaitableIncrement();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    virtual bool IsSignaled() const;
    virtual Scaleform::AcquireInterface * GetAcquireInterface();
private:
    Scaleform::Semaphore * pSemaphore;  // 0x20
    int Count;  // 0x28
};

}  // namespace Scaleform
