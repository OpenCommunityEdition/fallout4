#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"

// @f4 0x1416a5fd0
// hknpCharacterContext::hknpCharacterContext   hknpcharactercontext.cpp:25
namespace f4m_1416a5fe0 {
class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING
    };
};

class hknpCharacterStateManager : public hkReferencedObject
{
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState);

    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    hkReal m_maxLinearAcceleration;
    hkReal m_maxLinearSpeed;
    hkReal m_gain;
    hkVector4 m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

// src: PC_PDB_2019 0x1416a5fe0
hknpCharacterContext::hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState)
    : m_characterType(HK_CHARACTER_PROXY)
    , m_stateManager(Manager)
    , m_currentState(initialState)
    , m_previousState(initialState)
    , m_filterEnable(true)
    , m_maxLinearAcceleration(625.0f)
    , m_maxLinearSpeed(20.0f)
    , m_gain(1.0f)
{
    m_previousSurfaceVelocity.setZero();
    m_numUpdatesInCurrentState = 0;
    m_stateManager->addReference();
}
}   // namespace f4m_1416a5fe0

// @f4 0x1416a6050
// hknpCharacterContext::~hknpCharacterContext   hknpcharactercontext.cpp:31
namespace f4m_1416a6060 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

class hknpCharacterStateManager : public hkReferencedObject
{
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    ~hknpCharacterContext() throw();

    int m_characterType;
    hknpCharacterStateManager* m_stateManager;
};

// src: RTTI (hknpCharacterContext vtable); releases the state manager reference, as in the Havok character context
hknpCharacterContext::~hknpCharacterContext() throw()
{
    m_stateManager->removeReference();
}
}   // namespace f4m_1416a6060

// @f4 0x1416a60c0
// hknpCharacterContext::getState   hknpcharactercontext.cpp:36
namespace f4m_1416a60d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int hknpCharacterContext_getState(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_1416a60d0

// @f4 0x1416a60d0
// hknpCharacterContext::setState   hknpcharactercontext.cpp:41
namespace f4m_1416a60e0 {
extern "C" void* hknpCharacterStateManager_getState(void* self, uint32_t index);

struct Cls_1416a60e0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[0x2c];
    uint32_t unk50;
};

extern "C" void hknpCharacterContext_setState(Cls_1416a60e0* self, uint32_t a, void* b, void* c)
{
    uint32_t edi = self->unk20;
    void* rax = hknpCharacterStateManager_getState(self->unk18, edi);
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, Cls_1416a60e0*, uint32_t, void*, void*)>(vtbl[8])(rax, self, a, b, c);
    self->unk20 = a;
    self->unk50 = 0;
    void* rax2 = hknpCharacterStateManager_getState(self->unk18, a);
    void** vtbl2 = *reinterpret_cast<void***>(rax2);
    reinterpret_cast<void(*)(void*, Cls_1416a60e0*, uint32_t, void*, void*)>(vtbl2[7])(rax2, self, edi, b, c);
}
}   // namespace f4m_1416a60e0
