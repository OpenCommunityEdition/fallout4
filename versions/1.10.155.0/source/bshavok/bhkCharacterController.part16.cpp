#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141da3ff0
// bhkCharacterControllerShapeManager::GetCapsuleShape   bhkcharactercontroller.cpp:131
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141da4000 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
extern __declspec(thread) unsigned etMemContextS;
extern const char DAT_142e42c50[], DAT_142e42c88[];
extern const float fBS2HkScaleSC;
class MemoryContextTracker {
    unsigned previous;
public:
    MemoryContextTracker(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = previous; }
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
class BSReadLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSReadLockGuard(BSReadWriteLock *lock) : m_lock(lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSReadLockGuard() { if (m_lock) BSReadWriteLock_UnlockRead(m_lock); }
};
class BSWriteLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSWriteLockGuard(BSReadWriteLock *lock) : m_lock(lock) { BSReadWriteLock_LockForWrite(m_lock); }
    ~BSWriteLockGuard() { if (m_lock) BSReadWriteLock_UnlockWrite(m_lock); }
};
class hknpConvexShape;
class hknpCapsuleShape : public hkReferencedObject {
public:
    static hknpCapsuleShape *createCapsuleShape(const hkVector4f &, const hkVector4f &, float);
};
class bhkCharacterControllerShapeManager : public BSTSingletonSDM<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer> {
    struct ConvexKey {
        NiPoint3 Top, Bottom;
        float fRadius, fStepHeight;
        bool bShrinkConvex;
    };
    struct CapsuleKey {
        NiPoint3 VertA, VertB;
        float fRadius;
        bool operator==(const CapsuleKey &other) const {
            return VertA == other.VertA && VertB == other.VertB && fRadius == other.fRadius;
        }
    };
    ConvexKey ConvexShapeIndicesA[10];
    hkRefPtr<hknpConvexShape> ConvexShapesA[10];
    unsigned uiCurrentConvexSlot;
    CapsuleKey CapsuleShapeIndicesA[10];
    hkRefPtr<hknpCapsuleShape> CapsuleShapesA[10];
    unsigned uiCurrentCapsuleSlot;
    BSReadWriteLock Lock;
public:
    hknpCapsuleShape *GetCapsuleShape(const NiPoint3 &, const NiPoint3 &, float);
};

// src: PC_PDB_2019 0x141da4000
hknpCapsuleShape *bhkCharacterControllerShapeManager::GetCapsuleShape(const NiPoint3 &arVertA,
        const NiPoint3 &arVertB, float afRadius) {
    MemoryContextTracker context(55);
    hkMonitorStream &stream = hkMonitorStream::getInstance();
    stream.timer(DAT_142e42c50);
    CapsuleKey key = { arVertA, arVertB, afRadius };
    hknpCapsuleShape *shape = 0;
    {
        BSReadLockGuard read(&Lock);
        int found = -1;
        for (int i = 0; i < 10; ++i) {
            if (CapsuleShapeIndicesA[i] == key) { found = i; break; }
        }
        if (found != -1) {
            shape = CapsuleShapesA[found];
            shape->addReference();
        }
    }
    if (!shape) {
        hkMonitorStream &create = hkMonitorStream::getInstance();
        create.timer(DAT_142e42c88);
        hkVector4f vertA, vertB;
        vertA(0) = arVertA.x * fBS2HkScaleSC;
        vertA(1) = arVertA.y * fBS2HkScaleSC;
        vertA(2) = arVertA.z * fBS2HkScaleSC;
        vertA(3) = 0.0f;
        vertB(0) = arVertB.x * fBS2HkScaleSC;
        vertB(1) = arVertB.y * fBS2HkScaleSC;
        vertB(2) = arVertB.z * fBS2HkScaleSC;
        vertB(3) = 0.0f;
        shape = hknpCapsuleShape::createCapsuleShape(vertA, vertB, afRadius);
        create.timer(DAT_142c630d0);
        BSWriteLockGuard write(&Lock);
        CapsuleShapeIndicesA[uiCurrentCapsuleSlot] = key;
        CapsuleShapesA[uiCurrentCapsuleSlot] = shape;
        uiCurrentCapsuleSlot = (uiCurrentCapsuleSlot + 1) % 10;
    }
    stream.timer(DAT_142c630d0);
    return shape;
}
}   // namespace f4m_141da4000
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
