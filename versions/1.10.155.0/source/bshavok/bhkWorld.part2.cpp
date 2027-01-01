#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include "Setting.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"

// @f4 0x141d6c580
// hclBSWorld::AddClothInstances   bhkworld.cpp:3405
namespace f4m_141d6c590 {
// hclBSWorld::AddClothInstances: adds every cloth instance the world does not hold yet, under the world's write lock.

class hclClothInstance;

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
};

class hclWorld : public hkReferencedObject
{
public:
    void addClothInstance(hclClothInstance* apInstance);

    hkArray<hclClothInstance*> m_clothInstances;     // 10
};

class hclBSWorld : public hclWorld
{
public:
    void AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);

    BSReadWriteLock& QWorldLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0xa0); }
};

// src: PC_PDB_2019 0x141d6c590
void hclBSWorld::AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(QWorldLock());
    typedef BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::const_iterator It;
    for (It it = arClothInstanceA.begin(), itEnd = arClothInstanceA.end(); it != itEnd; ++it)
    {
        hclClothInstance* pInstance = *it;
        if (m_clothInstances.indexOf(pInstance) == -1)
            addClothInstance(pInstance);
    }
}
}   // namespace f4m_141d6c590

// @f4 0x141d6c830
// hknpBSWorld::ProcessDeferredCommands   bhkworld.cpp:3097
namespace f4m_141d6c840 {
struct hknpBodyId {
    int value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
    unsigned char accessState[64];
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned char collisionAndMotionData[76];
};
namespace hknpActivationBehavior {
enum Enum : int;
}
class hknpWorld : public hkReferencedObject {
  public:
    hknpWorld *bodyManagerWorld;
    class hknpMotionManager *bodyManagerMotions;
    hkArray<hknpBody> m_bodies;
    unsigned char managersAndSimulation[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                          hknpActivationBehavior::Enum activationBehavior);
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f &linearVelocity, const hkVector4f &angularVelocity);
    void setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f &position,
                         hknpActivationBehavior::Enum activationBehavior);

    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess access(m_threadSafetyCheck);
        hkBool32 valid = id.value != 0x7fffffff &&
                         static_cast<unsigned>(id.value) < static_cast<unsigned>(m_bodies.getCapacity()) &&
                         (m_bodies[id.value].m_flags & 3) != 0;
        return valid;
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    void *m_userData;
    BSReadWriteLock WorldLock;
    static void ProcessDeferredCommands();
};

struct hknpApiCommand {
    unsigned header;
    unsigned short secondaryType, dispatchFlags;
};
struct hknpBodyCommand : hknpApiCommand {
    hknpBodyId bodyId;
};
struct hknpSetBodyTransformCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkTransformf transform;
};
struct hknpSetBodyVelocityCommand : hknpBodyCommand {
    hkVector4f linearVelocity, angularVelocity;
};
struct hknpSetBodyMassCommand : hknpBodyCommand {
    float mass;
};
struct hknpSetBodyPositionCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkVector4f position;
};
namespace DeferredPhysicsWorld {
struct hknpBSScaleConvexShapeCommand : hknpBodyCommand {
    hkVector4f scale;
    hkRefPtr<hkReferencedObject> shape;
    unsigned shapeKey;
    void executeCommand(hknpWorld *world) const;
};
template <class T> struct __declspec(align(16)) Command {
    T command;
    hknpBSWorld *world;
};

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
template <class T, class Allocator> struct Queue : BSTArray<T, Allocator> {
    void *buffer() const { return this->pBuffer; }
    bool empty() const { return size == 0; }
    struct iterator : BSTArrayIteratorBase {
        T *ptr;
        iterator(T *value) : ptr(value) {}
        T &operator*() const { return *ptr; }
        bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
        iterator &operator++() {
            ++ptr;
            return *this;
        }
    };
    iterator begin() const { return empty() ? 0 : static_cast<T *>(buffer()); }
    iterator end() const { return empty() ? 0 : static_cast<T *>(buffer()) + size; }
    __forceinline void clear() {
        if (buffer()) {
            T *item = static_cast<T *>(buffer());
            for (unsigned i = 0, n = size; i < n; ++i)
                item[i].~T();
            size = 0;
        }
    }
};
extern void BSTScatterTableKernel_NoOpFunctor(hknpBSWorld *const &, hknpBSWorld *const &);
struct WorldKernel {
    struct Entry {
        hknpBSWorld *key;
        Entry *next;
    };
    unsigned kernelState, capacity, freeCount, freeIndex;
    unsigned char allocator[16];
    Entry *entries;
    struct Iterator {
        Entry *current, *limit;
        bool atEmpty() const { return current < limit && !current->next; }
        __forceinline void skip() {
            while (atEmpty())
                ++current;
        }
        Iterator &operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
        hknpBSWorld *operator*() const { return current->key; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    Iterator begin() const {
        Iterator it = {0, 0};
        if (entries) {
            it.current = entries;
            it.limit = entries + capacity;
            it.skip();
        }
        return it;
    }
    Iterator end() const {
        Entry *limit = entries ? entries + capacity : 0;
        Iterator it = {limit, limit};
        return it;
    }
    void releaseEntries() {
        Entry *entry = entries;
        for (unsigned remaining = capacity; remaining--; ++entry) {
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry->key, entry->key);
                entry->next = 0;
            }
        }
    }
    void resetFreeList() {
        freeIndex = freeCount = capacity;
    }
};
struct ThreadLocalCommands {
    Queue<Command<hknpSetBodyTransformCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyTransformCmdA;
    Queue<Command<hknpSetBodyVelocityCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyVelocityCmdA;
    Queue<Command<hknpSetBodyMassCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyMassCmdA;
    Queue<Command<hknpSetBodyPositionCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyPosCmdA;
    Queue<Command<hknpBSScaleConvexShapeCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        ScaleCvxShapeCmdA;
    unsigned __int64 tableState;
    WorldKernel CommandPhysicsWorldSet;
};
template <> inline void *Queue<ThreadLocalCommands, BSTArrayHeapAllocator>::buffer() const { return data; }
extern Queue<ThreadLocalCommands, BSTArrayHeapAllocator> DeferredPhysicsWorld_CommandA;
}
using namespace DeferredPhysicsWorld;

// src: PC_PDB_2019 0x141d6c840
void hknpBSWorld::ProcessDeferredCommands() {
    for (auto &thread : DeferredPhysicsWorld_CommandA)
        for (auto world : thread.CommandPhysicsWorldSet)
            world->WorldLock.LockForWrite();

    for (auto &thread : DeferredPhysicsWorld_CommandA) {
        for (auto &item : thread.SetBodyTransformCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyTransform(item.command.bodyId, item.command.transform,
                                             item.command.activationBehavior);
        for (auto &item : thread.SetBodyVelocityCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyVelocity(item.command.bodyId, item.command.linearVelocity,
                                            item.command.angularVelocity);
        for (auto &item : thread.SetBodyMassCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyMass(item.command.bodyId, item.command.mass);
        for (auto &item : thread.SetBodyPosCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyPosition(item.command.bodyId, item.command.position,
                                            item.command.activationBehavior);
        for (auto &item : thread.ScaleCvxShapeCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.command.executeCommand(item.world);
        thread.SetBodyTransformCmdA.clear();
        thread.SetBodyVelocityCmdA.clear();
        thread.SetBodyMassCmdA.clear();
        thread.SetBodyPosCmdA.clear();
        thread.ScaleCvxShapeCmdA.clear();
    }
    auto it = DeferredPhysicsWorld_CommandA.begin();
    const auto last = DeferredPhysicsWorld_CommandA.end();
    while (it != last) {
        auto &thread = *it;
        WorldKernel &worlds = thread.CommandPhysicsWorldSet;
        for (auto world : worlds) {
            world->WorldLock.UnlockWrite();
            world->removeReference();
        }
        ThreadLocalCommands *next;
        if (worlds.entries) {
            worlds.releaseEntries();
            next = &thread + 1;
        } else {
            worlds.capacity = 0;
            next = &thread + 1;
        }
        worlds.resetFreeList();
        it = next;
    }
}
}   // namespace f4m_141d6c840

// @f4 0x141d6d3f0
// hknpBSWorld::clearBodyProperty   bhkworld.cpp:3284
namespace f4m_141d6d400 {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};

struct hknpBodyId
{
    unsigned int m_value;
};

class hknpBodyManager
{
public:
    void clearProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    unsigned char m_pad_0000[0x010];                        // +0x000
    hknpBodyManager m_bodyManager;                          // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    hknpThreadSafetyCheck m_threadSafetyCheck;              // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpBSWorld : public hknpWorld
{
public:
    void clearBodyProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[0x6D0];                        // +0x6D0
};

// src: PC_PDB_2019 0x141d6d400
void hknpBSWorld::clearBodyProperty(hknpBodyId bodyId, unsigned short key)
{
    WriteAccess kAccess(m_threadSafetyCheck);

    m_bodyManager.clearProperty(bodyId, key);
}
}   // namespace f4m_141d6d400

// @f4 0x141d6d520
// hknpBSWorld::setBodyStatic   bhkworld.cpp:3309
namespace f4m_141d6d530 {
struct hknpBodyId
{
    int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;

    hknpMotionId()
        : m_value(0)
    {
    }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace f4m_141d6d530

// @f4 0x141d6e1b0
// bhkWorld::bhkWorld   bhkworld.cpp:846
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d6e1c0 {
#define g_vectorfConstants g_vectorfConstants_f

class NiObject {
protected:
    NiObject();
public:
    virtual ~NiObject();
    unsigned refCount;
};
struct hknpWorldCinfo;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
struct StepListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    StepListenerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};
class BSReadWriteLock {
public:
    unsigned writerThread;
    volatile unsigned lock;
    BSReadWriteLock();
};
class bhkCharProxyManager {
public:
    bhkCharProxyManager();
    char managerData[0x70];
};
class bhkCharRigidBodyManager {
public:
    bhkCharRigidBodyManager();
    char managerData[0x70];
};
class hclWorld : public hkReferencedObject {
public:
    struct Options { bool enableOnTheFlyNotifications; Options(); };
    hclWorld(const Options &options);
    char worldData[0xa0 - sizeof(hkReferencedObject)];
};
class hclBSWorld : public hclWorld {
public:
    virtual ~hclBSWorld();
    BSReadWriteLock lock;
    hclBSWorld(const Options &options) : hclWorld(options) {}
    static void *operator new(size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)); }
};
class hknpBSWorld : public hkReferencedObject {
public:
    char worldState[0x330 - sizeof(hkReferencedObject)];
    float tau;
    char solverData[12];
    hkSimdFloat32 damping;
};
class bhkWorld : public NiObject {
public:
    hkRefPtr<hkReferencedObject> spTaskQueue;
    StepListenerArray StepListenerA;
    hkRefPtr<hkReferencedObject> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock, CharRigidBodyManagerLock, StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char *pClothStepBuffer;
    int iClothStepBufferSize, eAdditionMode;
    void *pTrapListener;
    float fOriginalTau, fOriginalDamping;
    bool bGlobalWindActivated, bAdded, bEnabled;
    bhkWorld(const hknpWorldCinfo &arhknpWInfo);
    virtual ~bhkWorld();
    virtual void Init(const hknpWorldCinfo &arhknpWInfo);
};
extern unsigned bhkWorld_iCount;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x33; }
    ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x141d6e1c0
bhkWorld::bhkWorld(const hknpWorldCinfo &arhknpWInfo)
  : Origin(hkVector4f::getConstant<HK_QUADREAL_0>()), eAdditionMode(2), pTrapListener(0),
    bGlobalWindActivated(true), bAdded(false), bEnabled(false) {
    ++bhkWorld_iCount;
    MemoryContext context;
    hclWorld::Options options;
    options.enableOnTheFlyNotifications = true;
    spClothWorld.setAndDontIncrementRefCount(new hclBSWorld(options));
    pClothStepBuffer = 0;
    iClothStepBufferSize = 0;
    Init(arhknpWInfo);
    fOriginalTau = spWorldNP->tau;
    fOriginalDamping = spWorldNP->damping.getReal();
}
}   // namespace f4m_141d6e1c0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d6e830
// bhkWorld::GetGravity   bhkworld.cpp:2775
namespace f4m_141d6e840 {
// Returns the gravity vector of the physics world, under a read mark of the world.

// src: Havok (class name)
class hkVector4f {
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b10930
    void LockForRead();
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10bf0
    void UnlockRead();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t unk00;
    uint32_t unk04;
};

// src: Havok (class name)
class hknpThreadSafetyCheck {
public:
    // src: PC_PDB_2019 0x1414b2500
    void acquireReadAccess();
    // src: PC_PDB_2019 0x1414b2640
    void releaseReadAccess();

    uint64_t unk00;
    uint64_t unk08;
};

// src: Havok (class name)
class hknpWorld {
public:
    const hkVector4f& getGravity() const
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    hkVector4f m_gravity;  // src: reasoned name
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpBSWorld : public hknpWorld {
public:
    // src: reasoned name (0x141d6d8d0 where not inlined)
    void MarkForRead() { worldLock.LockForRead(); }
    // src: reasoned name (0x141d6d890 where not inlined)
    void MarkForWrite() { worldLock.LockForWrite(); }
    // src: reasoned name (0x141d6d8f0 where not inlined)
    void UnmarkForRead() { worldLock.UnlockRead(); }
    // src: reasoned name (0x141d6d8b0 where not inlined)
    void UnmarkForWrite() { worldLock.UnlockWrite(); }

    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    BSReadWriteLock worldLock;  // src: reasoned name
};

// Set while the current thread must not take world marks.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 (class name)
class bhkWorld {
public:
    // src: PC_PDB_2019 0x141d6e840
    const hkVector4f& GetGravity() const;

    void* vtable00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* worldNP;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class bhkAutoWorldMark {
public:
    enum MarkType {
        kRead,   // src: reasoned name
        kWrite,  // src: reasoned name
        kNone    // src: reasoned name
    };

    // src: PC_PDB_2019 0x140064d40 where not inlined
    bhkAutoWorldMark(const bhkWorld* world, MarkType type) : markType(type)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                markedWorld = world->worldNP;
                if (markedWorld) {
                    if (markType == kRead) {
                        markedWorld->MarkForRead();
                    } else {
                        markedWorld->MarkForWrite();
                    }
                }
            } else {
                markedWorld = 0;
            }
        } else {
            markedWorld = 0;
            markType = kNone;
        }
    }

    // src: PC_PDB_2019 0x1400586c0 where not inlined
    ~bhkAutoWorldMark()
    {
        if (markedWorld) {
            if (markType == kRead) {
                markedWorld->UnmarkForRead();
            } else {
                markedWorld->UnmarkForWrite();
            }
            markedWorld = 0;
            markType = kNone;
        }
    }

    hknpBSWorld* markedWorld;  // src: reasoned name
    MarkType markType;         // src: reasoned name
};

// The gravity used when there is no physics world.
extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 0x141d6e840
const hkVector4f& bhkWorld::GetGravity() const
{
    bhkAutoWorldMark mark(this, bhkAutoWorldMark::kRead);
    if (worldNP) {
        return worldNP->getGravity();
    }
    return DAT_143828470;
}
}   // namespace f4m_141d6e840

// @f4 0x141d6e900
// bhkWorld::AddTrapListener   bhkworld.cpp:2785
namespace f4m_141d6e910 {
class hknpWorld;
struct hknpBodyId
{
    uint32_t value;
};
class bhkTrapListener;
class bhkWorld;

extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

template <class T0, class T1>
class hkSignal2
{
public:
    struct Slot;
    template <class TListener, class TFunc>
    Slot* subscribe(TListener* apListener, TFunc aFunc, const char* apName);

private:
    void* m_data;
};

class hknpWorld
{
public:
    uint8_t unk_000[0x4d8];
    hkSignal2<hknpWorld*, hknpBodyId> bodyAddedSignal;
    hkSignal2<hknpWorld*, hknpBodyId> bodyRemovedSignal;
    uint8_t unk_4e8[0x1f0];
    BSReadWriteLock lock;
};

class bhkTrapListener
{
public:
    uint8_t unk_00[8];
    bhkWorld* world;

    void bhkTrapListener_onBodyAddedSignal(hknpWorld* apWorld, hknpBodyId aBodyId);
    void bhkTrapListener_onBodyRemovedSignal(hknpWorld* apWorld, hknpBodyId aBodyId);
};

class bhkWorld
{
public:
    uint8_t unk_000[0x60];
    hknpWorld* world;
    uint8_t unk_068[0xf8];
    bhkTrapListener* trapListener;

    void AddTrapListener(bhkTrapListener* apListener);
};

struct ScopedWorldWriteLock
{
    hknpWorld* target;
    int mode;

    ScopedWorldWriteLock(hknpWorld* apWorld) : target(apWorld), mode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            target->lock.LockForWrite();
        }
        else
        {
            target = 0;
            mode = 2;
        }
    }

    ~ScopedWorldWriteLock()
    {
        if (target)
        {
            if (mode == 0)
                target->lock.UnlockRead();
            else
                target->lock.UnlockWrite();
        }
    }
};

// src: PC_PDB_2019 0x141d6e910
void bhkWorld::AddTrapListener(bhkTrapListener* apListener)
{
    if (this->world)
    {
        ScopedWorldWriteLock lock(this->world);
        this->world->bodyAddedSignal.subscribe(apListener, &bhkTrapListener::bhkTrapListener_onBodyAddedSignal, "bhkTrapListener");
        this->world->bodyRemovedSignal.subscribe(apListener, &bhkTrapListener::bhkTrapListener_onBodyRemovedSignal, "bhkTrapListener");
    }

    this->trapListener = apListener;
    if (apListener)
        apListener->world = this;
}
}   // namespace f4m_141d6e910

// @f4 0x141d70b20
// bhkWorld::AddObjectsAndMoveController   bhkworld.cpp:1760
namespace f4m_141d70b30 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class NiObjectNET;
class NiAVObject;
class bhkWorld;
class bhkNPCollisionObject;

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    char pad[0x18];
    int iFlags;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

private:
    unsigned int uiOwner;
    unsigned int uiCount;
};

class hknpBSWorld
{
public:
    char pad[0x6d8];
    BSReadWriteLock WorldLock;
};

class bhkWorld
{
public:
    bool AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot);

    char pad[0x60];
    hknpBSWorld* spWorldNP;
};

struct NPCollisionObjectVTable
{
    void* pInheritedMethods[46];
    void (*AddToWorld)(bhkNPCollisionObject*, bhkWorld&);
};

class bhkNPCollisionObject
{
public:
    void AddToWorld(bhkWorld& arWorld)
    {
        pVTable->AddToWorld(this, arWorld);
    }

private:
    const NPCollisionObjectVTable* pVTable;
};

class BSMemoryContextScope
{
public:
    explicit BSMemoryContextScope(uint32_t auiContext) : uiOldContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContextScope() { etMemContextS = uiOldContext; }

private:
    uint32_t uiOldContext;
};

class bhkWorldWriteLocker
{
public:
    explicit bhkWorldWriteLocker(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->WorldLock.LockForWrite();
        }
        else
        {
            pWorld = 0;
            eMode = None;
        }
    }

    ~bhkWorldWriteLocker()
    {
        if (pWorld)
        {
            if (eMode == Read)
                pWorld->WorldLock.UnlockRead();
            else
                pWorld->WorldLock.UnlockWrite();
        }
    }

private:
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

private:
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

        T& operator*() const { return *pCurrent; }
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> CollisionObjectArena;

struct MoveControllerVisitor
{
    CollisionObjectArena& colObjA;
    bhkWorld* pWorld;
    unsigned int& objectGroup;
    bool& firstColObject;
    NiAVObject*& pRoot;
};

extern "C" int BSVisit_TraverseScenegraphNPCollision(NiAVObject* apRoot, const MoveControllerVisitor& arVisitor);

// src: PC_PDB_2019 0x141d70b30
bool bhkWorld::AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot)
{
    BSMemoryContextScope context(0x36);
    if (apObject && apRoot)
    {
        BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(apRoot));
        const int iAdd = pFlags ? pFlags->iFlags & 2 : 0;
        if (iAdd)
        {
            bhkWorldWriteLocker worldLock(spWorldNP);
            bool firstColObject = true;
            unsigned int objectGroup = 0;
            CollisionObjectArena colObjA;
            MoveControllerVisitor visitor = { colObjA, this, objectGroup, firstColObject, apRoot };
            BSVisit_TraverseScenegraphNPCollision(apRoot, visitor);

            for (bhkNPCollisionObject* pCollision : colObjA)
                pCollision->AddToWorld(*this);
        }
    }
    return false;
}
}   // namespace f4m_141d70b30

// @f4 0x141d71c40
// bhkWorld::AddObject   bhkworld.cpp:2408
namespace f4m_141d71c50 {
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;  // set while this thread already holds the physics world
extern bool bhkWorld_bInitGroupDuringAdd;

class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockRead();
  void UnlockWrite();
  unsigned int uiWriterThread;
  volatile long iLock;
};

class CFilter {
public:
  ~CFilter() {}
  unsigned int GetSystemGroup() const { return filter >> 16; }
  unsigned int GetLayer() const { return filter & 0x7f; }
  void SetSystemGroup(unsigned int auiGroup) { filter = (auiGroup << 16) | (filter & 0xffff); }
  unsigned int filter;
};

class bhkCollisionFilter {
public:
  char pad00[0x1c];
  unsigned int uiNextFreeSystemGroup;
  char pad20[0xa0 - 0x20];
  unsigned int LayerSystemGroupA[128];
  unsigned int GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (uiNextFreeSystemGroup == 0)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};
extern bhkCollisionFilter *DAT_1458e0ad8;

class hknpBSWorld {
public:
  char pad[0x6d8];
  BSReadWriteLock WorldLock;
};

class bhkWorld;
class bhkNPCollisionObject;

namespace bhkWorldNS {
class IObjectFilter {
public:
  virtual bool Accept(bhkNPCollisionObject *apCollision);
};
struct ObjectRecData {
  bhkWorld *pWorld;
  void *pUnk08;
  unsigned int bAdded : 1;
  unsigned int uiPad14;
  unsigned int uiSystemGroup;
  unsigned int uiPad1c;
  int iCount;
  unsigned int uiPad24;
  void *pUnk28;
  IObjectFilter *pFilter;
};
}

class bhkWorld : public NiObject {
public:
  char pad10[0x60 - 0x10];
  hknpBSWorld *spWorldNP;
  char pad68[0x180 - 0x68];
  static void AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
};

class bhkWorldLock {
public:
  enum { READ, WRITE, NONE };
  bhkWorldLock(bhkWorld *apWorld) : pWorld(0), eType(WRITE) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (apWorld) {
        pWorld = apWorld->spWorldNP;
        if (pWorld)
          pWorld->WorldLock.LockForWrite();
      }
    } else {
      eType = NONE;
    }
  }
  ~bhkWorldLock() {
    if (pWorld) {
      if (eType == READ)
        pWorld->WorldLock.UnlockRead();
      else
        pWorld->WorldLock.UnlockWrite();
    }
  }
  hknpBSWorld *pWorld;
  int eType;
};

template <class T, class Owner> class NiTFlags {
public:
  void SetBit(T aMask, bool abVal) {
    if (abVal)
      uFlags |= aMask;
    else
      uFlags &= ~aMask;
  }
  T uFlags;
};

class bhkNPCollisionObject {
public:
  virtual ~bhkNPCollisionObject();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v0a();
  virtual void v0b();
  virtual void v0c();
  virtual void v0d();
  virtual void v0e();
  virtual void v0f();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v1a();
  virtual void v1b();
  virtual void v1c();
  virtual void v1d();
  virtual void v1e();
  virtual void v1f();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v2a();
  virtual void v2b();
  virtual void LockMotionImpl();
  virtual void CreateInstance(bhkWorld &arWorld);
  virtual void AddToWorld(bhkWorld &arWorld);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(CFilter aFilterInfo);
  CFilter GetCollisionFilterInfo() const;
  unsigned int uiRefCount;
  char pad0c[0x18 - 0x0c];
  NiTFlags<unsigned short, bhkNPCollisionObject> flags;
  void SetKeyframed(bool abKeyframed) {
    flags.SetBit(4, abKeyframed);
    if (abKeyframed)
      flags.SetBit(8, true);
  }
};

// src: PC_PDB_2019 0x141d71c50
void bhkWorld::AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
  apCollision->SetKeyframed(arData.bAdded);
  bool bnotify = !arData.pFilter || arData.pFilter->Accept(apCollision);
  if (bnotify) {
    hknpBSWorld *pworldNP = arData.pWorld ? arData.pWorld->spWorldNP : 0;
    bhkWorldLock lock(arData.pWorld);
    if (pworldNP) {
      apCollision->CreateInstance(*arData.pWorld);
      apCollision->AddToWorld(*arData.pWorld);
      if (bhkWorld_bInitGroupDuringAdd) {
        CFilter ifilter = apCollision->GetCollisionFilterInfo();
        unsigned int uiGroup = ifilter.GetSystemGroup();
        if (!arData.uiSystemGroup) {
          if (!uiGroup) {
            uiGroup = DAT_1458e0ad8->LayerSystemGroupA[ifilter.GetLayer()];
            if (!uiGroup)
              uiGroup = DAT_1458e0ad8->GetNewSystemGroup();
          }
          arData.uiSystemGroup = uiGroup;
        }
        ifilter.SetSystemGroup(arData.uiSystemGroup);
        apCollision->SetCollisionFilterInfo(ifilter);
      }
    }
  }
  arData.bAdded = 0;
  ++arData.iCount;
}
}   // namespace f4m_141d71c50

// @f4 0x141d72080
// bhkWorld::AddPhysicsStepListener   bhkworld.cpp:2684
namespace f4m_141d72090 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Holds a write lock for the length of a scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    int GetItemIndex(const T& aItem)
    {
        int iIndex = -1;
        for (uint32_t i = 0; i < this->size && iIndex == -1; ++i)
        {
            if (QData()[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }

    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        const uint32_t uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        new (&QData()[uiIndex]) T(aItem);
        return uiIndex;
    }
};

class bhkIWorldStepListener;

class bhkWorld {
public:
    void AddPhysicsStepListener(bhkIWorldStepListener& arListener);

    unsigned char unknown0[0x18];
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;   // 0x18
    unsigned char unknown30[0x18];
    BSReadWriteLock StepListenerALock;                                        // 0x48
};

// src: PC_PDB_2019 0x141d72090
// Adds a listener to the physics step, once, under the listener list's write lock (memory context 51).
void bhkWorld::AddPhysicsStepListener(bhkIWorldStepListener& arListener)
{
    MemoryContextScope kContext(51);
    BSAutoWriteLock kLock(StepListenerALock);
    bhkIWorldStepListener* pListener = &arListener;
    if (StepListenerA.GetItemIndex(pListener) == -1)
        StepListenerA.Add(pListener);
}
}   // namespace f4m_141d72090

// @f4 0x141d72180
// bhkWorld::RemovePhysicsStepListener   bhkworld.cpp:2694
namespace f4m_141d72190 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum MEM_CONTEXT { kHavokContext = 0x33 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& value) const
    {
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t index = notFound;
        for (uint32_t i = 0; i < size && index == notFound; ++i) {
            if (static_cast<const T*>(data)[i] == value) {
                index = i;
            }
        }
        return index;
    }

    void Remove(uint32_t index)
    {
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class bhkIWorldStepListener;

class bhkWorld {
public:
    bool RemovePhysicsStepListener(bhkIWorldStepListener& listener);

private:
    unsigned char m_baseAndTaskQueue[0x18];
    BSTArray<bhkIWorldStepListener*> StepListenerA;
    void* spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
};

// src: PC_PDB_2019 0x141d72190
bool bhkWorld::RemovePhysicsStepListener(bhkIWorldStepListener& listener)
{
    AutoMemContext context(kHavokContext);
    bool removed = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(StepListenerALock);
    const uint32_t index = StepListenerA.Find(&listener);
    if (index != static_cast<uint32_t>(-1)) {
        StepListenerA.Remove(index);
        removed = true;
    }
    return removed;
}
}   // namespace f4m_141d72190

// @f4 0x141d72500
// bhkWorld::AddPhysicsSystem   bhkworld.cpp:2802
namespace f4m_141d72510 {
// The thread is inside a Havok world step (the world is already locked for it).
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

class hknpWorld
{
public:
    enum AdditionMode { DO_NOT_ADD_BODIES, ADD_BODIES_NOW, ADD_BODIES_LATER };
    enum AdditionFlagsEnum { ADD_AS_ACTIVE = 1 };
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

template <typename BITS, typename STORAGE>
class hkFlags
{
public:
    hkFlags(STORAGE s) : m_storage(s) {}
    STORAGE m_storage;
};

class hknpPhysicsSystem
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> flags,
                    hknpActivationMode::Enum activationMode);
};

class hknpBSWorld : public hknpWorld
{
public:
    char unk00[0x6d8];
    BSReadWriteLock worldLock;   // 6d8
};

// Scoped lock on a Havok world; does nothing while the thread is inside the world's step.
struct hknpBSWorldLock
{
    enum { kRead, kWrite, kNone };

    hknpBSWorldLock(hknpBSWorld* w, int m) : world(w), mode(m)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                if (mode == kRead)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            world = 0;
            mode = kNone;
        }
    }
    ~hknpBSWorldLock()
    {
        if (world)
        {
            if (mode == kRead)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

    hknpBSWorld* world;
    int mode;
};

class bhkWorld
{
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);

    char unk00[0x60];
    hknpBSWorld* pWorld;   // 60
    char unk68[0x15c - 0x68];
    hknpWorld::AdditionMode additionMode;   // 15c
};

// src: symbol map (?AddPhysicsSystem@bhkWorld@@QEAAXAEAVhknpPhysicsSystem@@_N@Z)
void bhkWorld::AddPhysicsSystem(hknpPhysicsSystem& system, bool activate)
{
    hknpBSWorldLock lock(pWorld, hknpBSWorldLock::kWrite);
    if (!activate)
        system.addToWorld(additionMode, hknpWorld::ADD_AS_ACTIVE, hknpActivationMode::KEEP_DEACTIVATED);
    else
        system.addToWorld(additionMode, 0, hknpActivationMode::ACTIVATE);
}
}   // namespace f4m_141d72510

// @f4 0x141d72760
// bhkWorld::CreateRagdollInstance   bhkworld.cpp:2821
namespace f4m_141d72770 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hknpWorld {
public:
    enum AdditionMode { ADD_BODY_NOW = 0 };
    enum AdditionFlagsEnum { NO_ADDITION_FLAGS = 0 };
};

class hknpBSWorld : public hknpWorld {
public:
    BSReadWriteLock& GetWorldLock()
    {
        return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0x6d8);
    }

    static bool IsLockingDisabled()
    {
        return bhkAutoWorldMark_UseEmptyMarks;
    }
};

class hknpRagdollData;
class hknpPhysicsSystem {
public:
    enum Flags { ADD_TO_WORLD_AND_ACTIVATE = 5 };
};

class hknpRagdoll {
public:
    hknpRagdoll(const hknpRagdollData* data, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
                hknpPhysicsSystem::Flags flags);

    static hknpRagdoll* Allocate()
    {
        const int objectSize = 88;
        return static_cast<hknpRagdoll*>(static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockAlloc(objectSize));
    }
};

class bhkWorld {
    hknpBSWorld* GetWorldNP() const
    {
        return *reinterpret_cast<hknpBSWorld* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }

public:
    hknpRagdoll* CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf);
};

// src: PC_PDB_2019 0x141d72770
hknpRagdoll* bhkWorld::CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf)
{
    hknpBSWorld* world = GetWorldNP();
    enum LockMode { kRead, kWrite, kNone };
    LockMode lockMode = kWrite;
    if (!hknpBSWorld::IsLockingDisabled()) {
        if (world)
            world->GetWorldLock().LockForWrite();
    } else {
        world = nullptr;
        lockMode = kNone;
    }

    hknpRagdoll* result = nullptr;
    if (hknpRagdoll* storage = hknpRagdoll::Allocate()) {
        result = ::new (storage) hknpRagdoll(&arPhysicsSystem, GetWorldNP(), arInitialTransf,
                                             hknpWorld::ADD_BODY_NOW, hknpWorld::NO_ADDITION_FLAGS,
                                             hknpPhysicsSystem::ADD_TO_WORLD_AND_ACTIVATE);
    }
    if (world) {
        if (lockMode == kRead)
            world->GetWorldLock().UnlockRead();
        else
            world->GetWorldLock().UnlockWrite();
    }
    return result;
}
}   // namespace f4m_141d72770

// @f4 0x141d732a0
// BSClothJobs::SolveClothJob   bhkworld.cpp:547
namespace f4m_141d732b0 {
extern unsigned long hkMonitorStream_m_instance;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class hkMonitorStream {
public:
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    hkUint32 m_time0;
    hkUint32 m_time1;
    __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
  };
  struct TimerBeginObjectNameCommand : TimerCommand {
    const char *m_objectName;
  };
  __forceinline hkBool32 memoryAvailable() const {
    return m_end < m_capacityMinus16;
  }
  __forceinline char *getEnd() { return m_end; }
  __forceinline void setEnd(char *ptr) { m_end = ptr; }
  static __forceinline hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  static __forceinline hkMonitorStream *getInstancePtr() {
    return static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }

  char *m_start;
  char *m_end;
  char *m_capacity;
  char *m_capacityMinus16;
};

__forceinline void TimerIntern(hkMonitorStream &stream, const char *name) {
  if (stream.memoryAvailable()) {
    hkMonitorStream::TimerCommand *__restrict h =
        reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
    h->m_commandAndMonitor = name;
    h->setTime();
    stream.setEnd(reinterpret_cast<char *>(h + 1));
  }
}
__forceinline void TimerBegin(const char *name) {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, name);
}
__forceinline void TimerEnd() {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, "Et");
}

class hkTimeFunctionHelper {
public:
  __forceinline hkTimeFunctionHelper(hkMonitorStream *stream, const char *name)
      : m_stream(stream) {
    TimerIntern(*stream, name);
  }
  __forceinline ~hkTimeFunctionHelper() { TimerIntern(*m_stream, "Et"); }
  hkMonitorStream *m_stream;
};

class hclOperator;
class hclWorld {
public:
  bool _reusingBuffers() const;
  void *_getNextAvailableBuffer();
};
class hclSimClothData {
public:
  struct OverridableSimulationInfo {
    char settings[0x1e];
    hkBool m_transferMotionEnabled;
  };
  struct TransferMotionData {
    int m_transformSetIndex;
    int m_transformIndex;
  };
  char simData[0x150];
  TransferMotionData m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
  const hclSimClothData *m_simClothData;
  hkArray<hkVector4f> m_particlePositions;
  hkArray<hkVector4f> m_previousPositions;
  char simulationState[0x120 - 0x38];
  hkTransformf m_worldFromModel;
};
class hclClothState {
public:
  char stateData[0x18];
  hkArray<int> m_operators;
};
class hclClothData : public hkReferencedObject {
public:
  hkStringPtr m_name;
  char simAndBufferData[0x48 - 0x18];
  hkArray<hclOperator *> m_operators;
  hkArray<hclClothState *> m_clothStateDatas;
};
class hclTransformSet : public hkReferencedObject {
public:
  hkArray<hkMatrix4f> m_transforms;
};
class hclOperatorExecutionData;
class hclClothInstance : public hkReferencedObject {
public:
  void setCurrentState(unsigned int state);
  void _preExecuteCloth(hclOperatorExecutionData &executionData);
  void _postExecuteCloth(hclOperatorExecutionData &executionData);
  const hclClothData *m_clothData;
  int m_currentState;
  hkArray<hclSimClothInstance *> m_simClothInstances;
  hkArray<void *> m_bufferSets;
  hkArray<hclTransformSet *> m_transformSets;
};
class hclOperatorExecutionData {
public:
  void *m_userData;
  hclWorld *m_world;
  hclClothInstance *m_clothInstance;
  void *m_buffer;
};
class hclOperatorDispatcher {
public:
  static void _dispatchCpu(const hclOperator *op,
                           const hclOperatorExecutionData &executionData);
};
class hclCharacterUtils {
public:
  static void resetPreviousTransferMotionTransform(
      hclClothInstance *clothInstance, hclSimClothInstance *simClothInstance);
  static void transferMotionPrevBufferOnly(
      hclSimClothInstance *simClothInstance, hkQsTransformf &previousLocation,
      hkQsTransformf &newLocation, float blendAmountTranslation,
      float blendAmountRotation);
};
extern void hkQsTransformf_setFromTransform(hkQsTransformf *self, const hkTransformf &transform);
extern hkUint64 hkStopwatch_getTickCounter();
extern hkUint64 hkStopwatch_getTicksPerSecond();
extern float hkStopwatch_divide64(hkUint64 a, hkUint64 b);

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
  void BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder,
                  float afFrameDelta, float afStepLength,
                  unsigned int auiNumSteps);
  bool QClothSupportsLOD() const;
  void ResetPrediction();
  char boneAndPoseState[0x194 - 0x20];
  int eTargetLodLevel;
  int AnimateStateIndex;
  int SimulateStateIndex;
  int TransitionToSimulateStage;
  float fFrameDelta;
  float fStepLength;
  float fPreviousFrameRemainder;
  float fCurrentFrameRemainder;
  bool bFirstFrame;
  bool bFirstStep;
  bool bFirstStepInSimulate;
  bool bSettleOnTransitionToSim;
};
} // namespace BSClothUtils

struct ClothJobData {
  char jobState[0x10];
  hclOperatorExecutionData executionData;
  unsigned outputCount;
  float fElapsedTime;
  char rest[8];
};
extern ClothJobData *BSClothJobs_ClothJobA;
extern unsigned DAT_143851fb8;
extern float bhkWorld_fStepTimeS;

namespace BSClothJobs {
// src: PC_PDB_2019 0x141d732b0
void SolveClothJob(void *apData) {
  hkTimeFunctionHelper jobTimer(hkMonitorStream::getInstancePtr(),
                                "TtSolveClothJob");
  MemoryContext context(0x3a);
  ClothJobData &data = BSClothJobs_ClothJobA[static_cast<int>(reinterpret_cast<hkLong>(apData))];
  unsigned uiNumSteps = 1;
  const hclClothData *clothData = data.executionData.m_clothInstance->m_clothData;
  int state = data.executionData.m_clothInstance->m_currentState;
  const hclClothState *clothState = clothData->m_clothStateDatas[state];
  BSClothUtils::BSTransformSet *transformSet =
      static_cast<BSClothUtils::BSTransformSet *>(
          data.executionData.m_clothInstance->m_transformSets[0]);
  if (transformSet->bSettleOnTransitionToSim &&
      transformSet->eTargetLodLevel == 1 &&
      transformSet->TransitionToSimulateStage != 0 &&
      transformSet->bFirstFrame && transformSet->bFirstStep) {
    uiNumSteps = DAT_143851fb8;
    transformSet->BeginFrame(0.0f, 0.0f, uiNumSteps * bhkWorld_fStepTimeS,
                             bhkWorld_fStepTimeS, uiNumSteps);
  }
  for (unsigned step = 0; step < uiNumSteps; ++step) {
    {
      hkTimeFunctionHelper switchTimer(hkMonitorStream::getInstancePtr(),
                                       "TtSwitchClothState");
      int targetLod = transformSet->eTargetLodLevel;
      if (transformSet->QClothSupportsLOD()) {
        if (targetLod == 0) {
          if (state == transformSet->SimulateStateIndex) {
            state = transformSet->AnimateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->ResetPrediction();
          }
          transformSet->TransitionToSimulateStage = 0;
        } else if (state == transformSet->AnimateStateIndex) {
          if (transformSet->TransitionToSimulateStage == -1) {
            transformSet->TransitionToSimulateStage = 0;
          } else if (transformSet->TransitionToSimulateStage == 0) {
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              simCloth->m_previousPositions = simCloth->m_particlePositions;
              hclCharacterUtils::resetPreviousTransferMotionTransform(
                  clothInstance, simCloth);
            }
            transformSet->TransitionToSimulateStage = 1;
          } else {
            transformSet->bFirstStepInSimulate = true;
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              if (simCloth->getSimulationInfo().m_transferMotionEnabled) {
                const hclSimClothData *simClothData = simCloth->m_simClothData;
                hclTransformSet *set = clothInstance->m_transformSets
                    [simClothData->m_transferMotionData.m_transformSetIndex];
                hkQsTransformf currentWorldFromModel;
                currentWorldFromModel.set4x4ColumnMajor(
                    &set->m_transforms[simClothData->m_transferMotionData
                                           .m_transformIndex](0, 0));
                hkQsTransformf previousWorldFromModel;
                hkQsTransformf_setFromTransform(&previousWorldFromModel,
                              simCloth->m_worldFromModel);
                hclCharacterUtils::transferMotionPrevBufferOnly(
                    simCloth, previousWorldFromModel, currentWorldFromModel,
                    1.0f, 1.0f);
              }
            }
            state = transformSet->SimulateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->TransitionToSimulateStage = 0;
          }
        }
      }
    }
    if (data.executionData.m_world->_reusingBuffers()) {
      data.executionData.m_buffer =
          data.executionData.m_world->_getNextAvailableBuffer();
      if (!data.executionData.m_buffer)
        continue;
    }
    hkUint64 startTicks = hkStopwatch_getTickCounter();
    if (hkMonitorStream::getInstance().memoryAvailable()) {
      hkMonitorStream::TimerBeginObjectNameCommand *__restrict h =
          reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(
              hkMonitorStream::getInstance().getEnd());
      h->m_commandAndMonitor = "Ot";
      h->m_objectName =
          data.executionData.m_clothInstance->m_clothData->m_name.cString();
      h->setTime();
      hkMonitorStream::getInstance().setEnd(reinterpret_cast<char *>(h + 1));
    }
    data.executionData.m_clothInstance->_preExecuteCloth(data.executionData);
    TimerBegin("TtExecute Operators");
    for (const int *it = clothState->m_operators.begin(),
                   *itEnd = clothState->m_operators.end();
         it != itEnd; ++it)
      hclOperatorDispatcher::_dispatchCpu(clothData->m_operators[*it],
                                          data.executionData);
    TimerEnd();
    hkUint64 elapsedTicks = hkStopwatch_getTickCounter() - startTicks;
    data.fElapsedTime = hkStopwatch_divide64(elapsedTicks, hkStopwatch_getTicksPerSecond());
    data.executionData.m_clothInstance->_postExecuteCloth(data.executionData);
    TimerEnd();
  }
}
} // namespace BSClothJobs
}   // namespace f4m_141d732b0

// @f4 0x141d758e0
// `anonymous namespace'::StepHelper<<lambda_d99e8107859e4ddb6c2c7ca313fbcadf> >   bhkworld.cpp:482
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d758f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct hknpStepInput;
class hknpSolverData;

class hknpWorld
{
public:
    void generateCollideTasks(const hknpStepInput& stepInput, struct hkTaskGraph* taskGraph, hknpSolverData*& solverData);
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_numSubTasks;
        int m_flags;
    };

    struct Dependency
    {
        int m_parent;
        int m_child;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void(__cdecl* apFunc)(void*), void* apData, const char* apName);
        void Submit(JobList* apNext, bool abWait);
        void Reset();
    };
}

struct bhkTaskSchedule_141d758f0;
void bhkTaskSchedule_ctor(bhkTaskSchedule_141d758f0* apThis, hkTaskGraph* apGraph);
void MemoryManager_AutoScrapBuffer_dtor(bhkTaskSchedule_141d758f0* apThis);
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);

struct bhkTaskSchedule_141d758f0
{
    uint64_t m_scrap[4];
    uint32_t m_maxThreads;
    uint32_t m_jobCount;
    uint32_t m_semaphoreCount;

    bhkTaskSchedule_141d758f0(hkTaskGraph& arGraph)
    {
        bhkTaskSchedule_ctor(this, &arGraph);
    }

    ~bhkTaskSchedule_141d758f0()
    {
        MemoryManager_AutoScrapBuffer_dtor(this);
    }
};

struct bhkMultithreadedSystem_141d758f0
{
    uint64_t m_unk[7];
    void* m_eventHandle;
};

extern void* DAT_146542cb0;
extern bhkMultithreadedSystem_141d758f0* DAT_1459db6b0;
extern void ProcessTaskScheduleFn(void*);

struct StepFunctor_141d758f0
{
    hknpWorld* m_world;
    const hknpStepInput* m_stepInput;
    hknpSolverData** m_solverData;

    void operator()(hkTaskGraph& arGraph) const
    {
        m_world->generateCollideTasks(*m_stepInput, &arGraph, *m_solverData);
    }
};

// src: PC_PDB_2019 0x141d758f0
void StepHelper_f(hkTaskGraph& arGraph, BSJobs::JobList* apJobList, unsigned int aTotalThreads, bool abThread, const StepFunctor_141d758f0& aFunctor)
{
    bool bDone;
    do
    {
        aFunctor(arGraph);
        int taskCount = arGraph.m_tasks.getSize();
        bDone = (taskCount == 0);
        if (!bDone)
        {
            if (taskCount == 1 && arGraph.m_tasks[0].m_numSubTasks == 1)
            {
                arGraph.m_tasks[0].m_task->process();
            }
            else
            {
                bhkTaskSchedule_141d758f0 schedule(arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t numThreads = schedule.m_maxThreads;
                if (aTotalThreads < numThreads)
                {
                    numThreads = aTotalThreads;
                }
                uint32_t numJobs = abThread ? numThreads : 0;
                schedule.m_jobCount = numJobs;
                if (numJobs != 0)
                {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102u)
                    {
                    }
                    ReleaseSemaphore(DAT_146542cb0, static_cast<long>(schedule.m_semaphoreCount), 0);
                }
                for (uint32_t i = 0; i < numThreads; ++i)
                {
                    apJobList->AddJob(ProcessTaskScheduleFn, &schedule, 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(DAT_1459db6b0->m_eventHandle, 0xFFFFFFFFu, 0);
            }
        }
        arGraph.m_tasks.clear();
        arGraph.m_dependencies.clear();
    } while (!bDone);
}
}   // namespace f4m_141d758f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d77060
// bhkBlockStreamAllocator<2048>::bhkBlockStreamAllocator<2048>   bhkmemory.h:188
namespace f4m_141d77070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkMemoryRouter
{
public:
    static void* alignedAlloc(hkMemoryAllocator& b, int nbytes, int align);
};

// The router's heap allocator pointer sits at +0x58.
inline hkMemoryAllocator& GetThreadHeap()
{
    void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return **reinterpret_cast<hkMemoryAllocator**>(static_cast<uint8_t*>(router) + 0x58);
}

class hkBlockStreamBase
{
public:
    struct Block
    {
        uint8_t data[0x1000];
    };
};

namespace BSTLocklessQueue
{
template <class T, unsigned int SIZE, unsigned int FLAGS>
class PtrMultiProdCons
{
public:
    static void* operator new(size_t size) { return hkMemoryRouter::alignedAlloc(GetThreadHeap(), static_cast<int>(size), 0x80); }
    static void operator delete(void* p);

    PtrMultiProdCons()
    {
        memset(entries, 0, sizeof(entries));
        head = 0;
        pending = 0;
        tail = 0;
        committed = 0;
    }

    void Add(T* item);

    T* entries[SIZE];
    __declspec(align(128)) volatile int head;
    __declspec(align(128)) volatile int tail;
    __declspec(align(128)) volatile int pending;
    __declspec(align(128)) volatile int committed;
};
}

struct BSNonReentrantSpinLock
{
    BSNonReentrantSpinLock() : lock(0) {}

    int lock;
};

class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual ~hkBlockStreamAllocator();
    virtual void blockAllocBatch(hkBlockStreamBase::Block** blocksOut, int nblocks);
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual void releaseUnusedBlocks();
};

template <int N>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> BlockQueue;

    bhkBlockStreamAllocator();
    virtual ~bhkBlockStreamAllocator();
    virtual void blockAllocBatch(hkBlockStreamBase::Block** blocksOut, int nblocks);
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual void releaseUnusedBlocks();

    BlockQueue* pBlockQueue;
    hkBlockStreamBase::Block* pRootBlocks;
    hkBlockStreamBase::Block* pFreeRootBlocks;
    BSNonReentrantSpinLock FreeRootBlocksProtect;
    volatile int iAllocatedBytes;
    volatile int iMaxAllocatedBytes;
    volatile int iNonRootsOnQueue;
};

// src: PC_PDB_2019 0x141d77070
template <>
bhkBlockStreamAllocator<2048>::bhkBlockStreamAllocator()
    : pRootBlocks(0), pFreeRootBlocks(0), iAllocatedBytes(0), iMaxAllocatedBytes(0), iNonRootsOnQueue(0)
{
    pBlockQueue = new BlockQueue();
    pRootBlocks = static_cast<hkBlockStreamBase::Block*>(
        hkMemoryRouter::alignedAlloc(GetThreadHeap(), 2048 * static_cast<int>(sizeof(hkBlockStreamBase::Block)), 0x80));
    for (int i = 0; i < 2048; ++i)
    {
        pBlockQueue->Add(&pRootBlocks[i]);
    }
}
}   // namespace f4m_141d77070

// @f4 0x141d78860
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds
namespace f4m_141d78870 {
// Destroys the three deferred-command arrays of one thread: each array gives its block back to its allocator, then
// its base and its allocator are destroyed (the last of them called in tail position).

// The heap block of a BSTArray over a 16-byte aligned allocator.  src: PDB 1.10.155 (type and member layout)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void*    pBuffer;
    uint32_t iAllocSize;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase* allocator);   // BSTAlignedHeapArrayAllocatorBase::Deallocate (src: PDB 1.10.155)
void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator);   // its destructor (src: PDB 1.10.155)
void BSTArrayBase_dtor(BSTArrayBase* base);                            // BSTArrayBase's destructor (src: PDB 1.10.155)

// A BSTArray over the aligned allocator; only its teardown is modelled.
struct AlignedHeapArray
{
    ~AlignedHeapArray()
    {
        if (allocator.pBuffer)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155 (class names, member names and layout)
class bhkCharRigidBodyManager
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        AlignedHeapArray SetCharRBLinVelCmdA;
        AlignedHeapArray AddConstraintImmCmdA;
        AlignedHeapArray HandleBumpedCharacterCmdA;
    };
};

// src: PDB 1.10.155 (function name)
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds()
{
}
}   // namespace f4m_141d78870

// @f4 0x141d7a2d0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a2e0 {
// src: PDB 1.10.155

extern "C" void DeferredPhysicsWorld_Command_ctor(void* dst, void* src);

struct DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand {};
    template <class T>
    struct Command {
        uint8_t unk00[0x40];
        __forceinline Command(Command&& o) { DeferredPhysicsWorld_Command_ctor(this, &o); }
    };
};

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };
};

extern "C" void* DAT_142c6b140[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_141d7a2e0 {
    void* vftable;
    BSTAlignedHeapArrayAllocator<16>::Allocator* allocator;
    __forceinline LocalFunctor_141d7a2e0(BSTAlignedHeapArrayAllocator<16>::Allocator* a) : vftable(DAT_142c6b140), allocator(a) {}
    __forceinline ~LocalFunctor_141d7a2e0() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_141d7a2e0(T&& item);
};

template <>
uint32_t BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add_141d7a2e0(
    DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&& item) {
    uint32_t idx;
    {
        LocalFunctor_141d7a2e0 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>));
    }
    ::new (static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>*>(data) + idx) DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>(
        static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&&>(item));
    return idx;
}
}   // namespace f4m_141d7a2e0

// @f4 0x141d7e1b0
// hknpWorld::setBodyKeyframed   hknpworld.inl:420
namespace f4m_141d7e1c0 {
struct hknpBodyId {
    hkUint32 m_value;
};

class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_stateAndCriticalSection[0x38];
};

class hknpWorldWriteAccess {
public:
    explicit hknpWorldWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWorldWriteAccess() { m_check.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject {
public:
    enum RebuildCachesMode : int;

    void setBodyMass(hknpBodyId bodyId, float mass);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode rebuildCaches);

private:
    unsigned char precedingThreadSafetyCheck[0x690 - sizeof(hkReferencedObject)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d7e1c0
void hknpWorld::setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode)
{
    const hknpWorldWriteAccess writeAccess(m_threadSafetyCheck);
    setBodyMass(bodyId, 0.0f);
}
}   // namespace f4m_141d7e1c0

// @f4 0x141d7e200
// hknpWorld::setBodyStatic   hknpworld.inl:411
namespace f4m_141d7e210 {
struct hknpBodyId
{
    int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;

    hknpMotionId()
        : m_value(0)
    {
    }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
};

class hknpBSWorld : public hknpWorld
{
public:
    void hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace f4m_141d7e210

// @f4 0x142bffda0
// `dynamic atexit destructor for 'fHavokWindMultiplier''
namespace f4m_142bffdb0 {
// src: PC_PDB_2019 0x142af7720: fHavokWindMultiplier. One definition, two functions: its dynamic initializer 0x142af7720 and its atexit
// destructor 0x142bffdb0.
SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);
}   // namespace f4m_142bffdb0

// @f4 0x142bffde0
// `dynamic atexit destructor for 'fMaxRandomDelay''
namespace f4m_142bffdf0 {
// src: PC_PDB_2019 0x142af7790: fMaxRandomDelay. One definition, two functions: its dynamic initializer 0x142af7790 and its atexit
// destructor 0x142bffdf0.
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);
}   // namespace f4m_142bffdf0

// @f4 0x142bffe20
// `dynamic atexit destructor for 'fMaxWindActionTimingDifference''
namespace f4m_142bffe30 {
// src: PC_PDB_2019 0x142af7800: fMaxWindActionTimingDifference. One definition, two functions: its dynamic initializer 0x142af7800 and its atexit
// destructor 0x142bffe30.
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
}   // namespace f4m_142bffe30
