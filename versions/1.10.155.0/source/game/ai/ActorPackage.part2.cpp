#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e21750
// ActorPackage::~ActorPackage   actorpackage.cpp:61
namespace f4m_140e21760 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140e21760
{
    explicit BSAutoLock_140e21760(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140e21760() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Child_140e21760
{
public:
    virtual ~Child_140e21760();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void FUN_Slot4();
};

struct Owner_140e21760
{
    BSSpinLock lock;            // 0x00
    char pad08[8];
    Child_140e21760* child;     // 0x10

    void ActorPackage_dtor();
};

void Owner_140e21760::ActorPackage_dtor()
{
    {
        BSAutoLock_140e21760 guard(&lock);
        Child_140e21760* old = child;
        if (old)
        {
            child = 0;
            delete old;
        }
    }
    if (child)
        child->FUN_Slot4();
}
}   // namespace f4m_140e21760
