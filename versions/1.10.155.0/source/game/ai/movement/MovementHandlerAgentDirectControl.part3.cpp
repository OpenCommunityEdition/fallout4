#include "f4_common.h"


// @f4 0x140f38540
// MovementHandlerAgentDirectControl::RampToRotationSpeed   movementhandleragentdirectcontrol.cpp:296
namespace f4m_140f38550 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140f38550
{
    explicit BSAutoWriteLock_140f38550(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_140f38550() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Vec3_140f38550
{
    float x, y, z;
};

extern const float DAT_142c4b198;

class Object_140f38550
{
public:
    void MovementHandlerAgentDirectControl_RampToRotationSpeed(const Vec3_140f38550* value, float amount);
    void MovementHandlerAgentDirectControl_SetRotationSpeed(const Vec3_140f38550* value) throw();

    char pad00[0x44];
    float amount;               // 0x44
    char pad48[0x50 - 0x48];
    BSReadWriteLock lock;       // 0x50
    char pad58[0x68 - 0x58];
    Vec3_140f38550 stored;      // 0x68
};

void Object_140f38550::MovementHandlerAgentDirectControl_RampToRotationSpeed(const Vec3_140f38550* value, float newAmount)
{
    BSAutoWriteLock_140f38550 guard(&lock);
    if (newAmount < DAT_142c4b198)
    {
        MovementHandlerAgentDirectControl_SetRotationSpeed(value);
    }
    else
    {
        stored.x = value->x;
        stored.y = value->y;
        stored.z = value->z;
        amount = newAmount;
    }
}
}   // namespace f4m_140f38550
