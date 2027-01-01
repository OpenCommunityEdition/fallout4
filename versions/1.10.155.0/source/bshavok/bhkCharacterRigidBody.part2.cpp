#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <type_traits>
#include "BSTArray.h"
#include <new>

// @f4 0x141e1d250
// hknpBSCharacterRigidBody::~hknpBSCharacterRigidBody   bhkcharacterrigidbody.cpp:89
namespace f4m_141e1d260 {
// Private types: not yet in the shared headers.
class hknpBSWorld;

void hknpBSWorld_markForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkWorldWriteLock {
public:
    enum LockType {
        LOCK_READ,
        LOCK_WRITE,
        LOCK_NONE
    };

    bhkWorldWriteLock(hknpBSWorld* world) : m_world(world), m_type(LOCK_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            hknpBSWorld_markForWrite(m_world);
        } else {
            m_world = 0;
            m_type = LOCK_NONE;
        }
    }

    ~bhkWorldWriteLock()
    {
        if (m_world) {
            if (m_type == LOCK_READ) {
                hknpBSWorld_unmarkForRead(m_world);
            } else {
                hknpBSWorld_unmarkForWrite(m_world);
            }
        }
    }

    hknpBSWorld* m_world;
    LockType m_type;
};

class hknpBSWorld : public hkReferencedObject {
};

class hknpCharacterRigidBody : public hkReferencedObject {
public:
    struct ContactPointInfo {
        hkUint8 m_storage[0x40];
    };

    virtual ~hknpCharacterRigidBody();

    hkUint32 m_bodyId;
    hkUint8 m_pad14[0xc];
    hknpBSWorld* m_world;
    hkUint8 m_pad28[0x58];
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody {
public:
    virtual ~hknpBSCharacterRigidBody();
    void removeWorldSubscriptions();

    hkArray<ContactPointInfo> StairContactA;
    hkArray<ContactPointInfo> DynamicBodyContactA;
    void* m_userData;
    bool m_subscribedToWorld;
    void* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1d260
hknpBSCharacterRigidBody::~hknpBSCharacterRigidBody()
{
    if (m_world) {
        bhkWorldWriteLock lock(m_world);
        if (m_world) {
            if (m_subscribedToWorld) {
                removeWorldSubscriptions();
            }
            m_world->removeReference();
            m_world = 0;
        }
        m_bodyId = 0x7fffffff;
    }
}
}   // namespace f4m_141e1d260

// @f4 0x141e1e7d0
// bhkCharacterRigidBody::~bhkCharacterRigidBody   bhkcharacterrigidbody.cpp:46
namespace f4m_141e1e7e0 {
// src: PC_PDB_2019 0x141e1e7e0
extern long NiRefObject_ms_uiObjects;extern unsigned bhkCharacterRigidBody_uiCountS;
class NiRefObject{public:virtual ~NiRefObject(){_InterlockedDecrement(&NiRefObject_ms_uiObjects);}long refs;unsigned fC;};class NiObject:public NiRefObject{public:virtual ~NiObject(){}};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void Release();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void hknpCharacterRigidBody_setListener(void*);void AddReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)Release();}}};
template<class T>class hkRefPtr{public:T*value;void Reset(){if(value)value->RemoveReference();value=0;}~hkRefPtr(){Reset();}};class bhkCharacterRigidBody:public NiObject{public:hkRefPtr<hkReferencedObject>spCharRigidObject;virtual ~bhkCharacterRigidBody();};
bhkCharacterRigidBody::~bhkCharacterRigidBody(){if(spCharRigidObject.value)spCharRigidObject.value->hknpCharacterRigidBody_setListener(0);spCharRigidObject.Reset();--bhkCharacterRigidBody_uiCountS;}
}   // namespace f4m_141e1e7e0

// @f4 0x141e1e9a0
// bhkCharacterRigidBody::SetLinearVelocity   bhkcharacterrigidbody.cpp:268
namespace f4m_141e1e9b0 {
class hknpBSWorld;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

class bhkWorldLock
{
public:
    explicit bhkWorldLock(hknpBSWorld* world) : m_world(world), m_mode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (m_world) {
                hknpBSWorld_markForWrite(m_world);
            }
        } else {
            m_world = nullptr;
            m_mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (m_world) {
            if (m_mode == kRead) {
                hknpBSWorld_unmarkForRead(m_world);
            } else {
                hknpBSWorld_unmarkForWrite(m_world);
            }
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* m_world;
    Mode m_mode;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    typedef BSTArrayHeapAllocator Storage;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        explicit AllocatorFunctor(Storage* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

    private:
        Storage* allocator;
    };
};

template <class T, class Heap>
class BSTArray : public Heap, public BSTArrayBase
{
public:
    uint32_t Add(const T& value)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != uint32_t(-1)) {
            T* element = static_cast<T*>(this->data) + index;
            if (element) {
                ::new (element) T(value);
            }
        }
        return index;
    }
};

class hknpCharacterRigidBody;
class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody* body;
        hkVector4f velocity;
        float deltaTime;
    };

    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Storage> setLinearVelocity;
    };
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& velocity, const hkSimdFloat32& deltaTime, hkBool useAcceleration);

protected:
    hkUint8 m_bodyState[0x20 - sizeof(hkReferencedObject)];
    hknpBSWorld* m_world;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    hknpBSWorld* getWorld() const { return m_world; }
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* GetDeferredCommands() const { return m_deferredCommands; }

private:
    hkUint8 m_characterState[0xb0 - sizeof(hknpCharacterRigidBody)];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* m_deferredCommands;
};

class bhkCharacterRigidBody
{
public:
    void SetLinearVelocity(const hkVector4f& velocity, float deltaTime);

private:
    hkUint8 objectState[0x10];
    hkRefPtr<hknpBSCharacterRigidBody> spCharacter;
};

// src: PC_PDB_2019 0x141e1e9b0
void bhkCharacterRigidBody::SetLinearVelocity(const hkVector4f& velocity, float deltaTime)
{
    hknpBSCharacterRigidBody* character = spCharacter;
    if (character) {
        const bhkWorldLock lock(character->getWorld());
        bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* deferred = character->GetDeferredCommands();
        if (deferred) {
            const bhkCharRigidBodyManager::SetCharRBLinVelCmd command = { character, velocity, deltaTime };
            deferred->setLinearVelocity.Add(command);
        } else {
            character->setLinearVelocity(velocity, hkSimdFloat32(deltaTime), false);
        }
    }
}
}   // namespace f4m_141e1e9b0
