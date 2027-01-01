#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <new>

// @f4 0x14175eb00
// hknpMotionManager::MotionIterator::MotionIterator   hknpmotionmanager.cpp:29
namespace f4m_14175eb10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MotionEntry
{
    uint8_t unknown000[0x3f];
    uint8_t active;
    uint8_t unknown040[0x40];
};

struct hknpMotionManager
{
    uint8_t unknown000[8];
    MotionEntry* motions;
    uint8_t unknown010[0x1c];
    uint32_t count;
};

class MotionIterator
{
public:
    const hknpMotionManager* motionManager;
    uint32_t index;
};

MotionIterator* hknpMotionManager_MotionIterator_ctor(MotionIterator* object, const hknpMotionManager& manager)
{
    object->motionManager = &manager;
    object->index = 1;
    if (manager.count >= 1)
    {
        while (object->index <= manager.count)
        {
            int64_t slot = static_cast<int32_t>(object->index);
            if (manager.motions[slot].active != 0)
                return object;
            uint32_t next = static_cast<uint32_t>(slot + 1);
            object->index = next;
        }
    }
    object->index = 0x7fffffff;
    return object;
}
}   // namespace f4m_14175eb10

// @f4 0x14175eb60
// hknpMotionManager::hknpMotionManager   hknpmotionmanager.cpp:41
namespace f4m_14175eb70 {
struct Bounds_14175eb70
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
    uint32_t unk18;   
    uint32_t unk1c;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint32_t unk38;   
    uint32_t unk3c;   
};

Bounds_14175eb70* hknpMotionManager_ctor(Bounds_14175eb70* bounds)
{
    uint32_t zero = 0;
    bounds->unk14 = 0x80000000;
    memset(&bounds->unk08, zero, 12);
    bounds->unk1c = 0x7fffffff;
    bounds->unk20 = 0x7fffffff;
    memset(&bounds->unk28, zero, 20);
    bounds->unk3c = 0x80000000;
    return bounds;
}
}   // namespace f4m_14175eb70

// @f4 0x14175ecd0
// hknpMotionManager::initialize   hknpmotionmanager.cpp:48
#pragma push_macro("g_vectorfConstants")
namespace f4m_14175ece0 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpBodyManager;
struct hknpMotionId
    : hkHandle<unsigned int, 0x7fffffff, struct hknpMotionIdDiscriminant> {
  explicit hknpMotionId(unsigned int value) { m_value = value; }
};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 65535,
               struct hknpMotionPropertiesIdBaseDiscriminant> {
  typedef hkHandle<unsigned short, 65535,
                   struct hknpMotionPropertiesIdBaseDiscriminant>
      Base;
  explicit hknpMotionPropertiesId(int v) : Base(v) {}
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  unsigned m_firstAttachedBodyId, m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpSpaceSplitter {
public:
  void *m_vtable;
  hkArray<unsigned> m_linksSortedForMultithreadedSolving;
  unsigned m_type;
  int m_numGridCells;
};
class hknpMotionManager {
public:
  struct CellData {
    hkArray<hknpMotionId> m_solverIdToMotionId;
  };
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  hkBool m_motionBufferIsUserOwned;
  unsigned m_firstFreeMotionId, m_firstMarkedMotionId, m_numAllocatedMotions,
      m_numMarkedMotions, m_peakMotionIndex;
  hkArray<CellData> m_activeMotionGrid;
  hkBool m_isLocked;
  hkBool relocateMotionBuffer(hknpMotion *, unsigned);
  void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);
};
// src: PC_PDB_2019 0x14175ece0
void hknpMotionManager::initialize(hknpMotion *userMotionBuffer, int capacity,
                                   hknpBodyManager *bodyManager,
                                   hknpSpaceSplitter &splitter) {
  m_bodyManager = bodyManager;
  relocateMotionBuffer(userMotionBuffer, capacity);
  hknpMotion &motion = m_motions[0];
  hkString::memClear16(&motion, sizeof(motion) / 16);
  motion.m_orientation.setIdentity();
  motion.m_cellIndex = 255;
  motion.m_motionPropertiesId = hknpMotionPropertiesId(0);
  m_motions[0].m_spaceSplitterWeight = 1;
  int cells = splitter.m_numGridCells;
  m_activeMotionGrid.setSize(cells);
  for (int i = 0; i < cells; ++i) {
    hkArray<hknpMotionId> &ids = m_activeMotionGrid[i].m_solverIdToMotionId;
    ids.reserve(4 * capacity / cells);
    ids.pushBack(hknpMotionId(0));
  }
  m_firstFreeMotionId = 1;
  m_numAllocatedMotions = 1;
  m_numMarkedMotions = 0;
  m_peakMotionIndex = 0;
  m_isLocked = false;
}
}   // namespace f4m_14175ece0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14175f270
// hknpMotionManager::initializeMotion   hknpmotionmanager.cpp:374
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14175f280 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?initializeMotion@hknpMotionManager@@QEBAXPEIAVhknpMotion@@AEBUhknpMotionCinfo@@AEBVhknpSpaceSplitter@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Motion/hknpMotionManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpDeactivationManager;
class hknpDynamicSpaceSplitter;
class hknpEventDispatcher;
class hknpGridSpaceSplitter;
class hknpInternalCommandProcessor;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpStepInput;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	void initializeMotion(hknpMotion * __restrict motion, hknpMotionCinfo const & motionCinfo, hknpSpaceSplitter const & spaceSplitter) const;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpSolverIdDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
	struct Link;
	hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
	hkPadSpu<unsigned int> m_type;
	hkPadSpu<int> m_numGridCells;
	hkPadSpu<int> m_numLinks;
};
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(hkVector4f const & pos, int * cellOut) const;
	int m_totalPopulation;
	int m_populationCount[16];
	hkVector4f m_clusterCenters[16];
};
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(hkVector4f const & pos, int * cellOut) const;
	hkVector4f m_origin;
	hkSimdFloat32 m_shiftAxis0;
	hkSimdFloat32 m_shiftAxis1;
	hkVector4f m_axis0;
	hkVector4f m_axis1;
	hkPadSpu<int> m_numSplits;
	hkPadSpu<int> m_splitMask;
};
void hknpMotionManager::initializeMotion(hknpMotion * __restrict motion, hknpMotionCinfo const & motionCinfo, hknpSpaceSplitter const & spaceSplitter) const
{
    motion->m_centerOfMassAndMassFactor.setXYZ(motionCinfo.m_centerOfMassWorld);
    motion->m_orientation = motionCinfo.m_orientation;
    hkVector4f inertia;
    inertia = motionCinfo.m_inverseInertiaLocal;
    inertia.setW(motionCinfo.m_inverseMass);
    inertia.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(motion->m_inverseInertia);
    hkSimdFloat32 massFactor; massFactor.setFromFloat(motionCinfo.m_massFactor);
    motion->m_centerOfMassAndMassFactor.setW(massFactor);
    motion->m_maxLinearAccelerationDistancePerStep.set<true>(motionCinfo.m_maxLinearAccelerationDistancePerStep);
    hknpMotionPropertiesId propsId = motionCinfo.m_motionPropertiesId;
    if (propsId.value() == 0xffff)
        propsId = hknpMotionPropertiesId(1);
    motion->m_motionPropertiesId = propsId;
    hkVector4f angVel;
    angVel.setRotatedInverseDir(motion->m_orientation, motionCinfo.m_angularVelocity);
    unsigned int type = spaceSplitter.m_type;
    motion->m_linearVelocity.setXYZ_0(motionCinfo.m_linearVelocity);
    motion->m_angularVelocity.setXYZ_0(angVel);
    motion->m_maxRotationToPreventTunneling.set<true>(motionCinfo.m_maxRotationToPreventTunneling);
    motion->m_previousStepLinearVelocity.setZero();
    motion->m_previousStepAngularVelocity.setZero();
    motion->m_linearVelocityCage[0].setZero(); motion->m_linearVelocityCage[1].setZero(); motion->m_linearVelocityCage[2].setZero(); motion->m_integrationFactor.setZero();
    motion->m_firstAttachedBodyId = hknpBodyId(0x7fffffff);
    int cellIdx = 0;
    int cell = 0;
    if (type)
    {
        if (type == 1)
        {
            ((const hknpDynamicSpaceSplitter&)spaceSplitter).getCellIdxImpl(motion->m_centerOfMassAndMassFactor, &cellIdx);
            cell = cellIdx;
        }
        else if (type == 2)
        {
            ((const hknpGridSpaceSplitter&)spaceSplitter).getCellIdxImpl(motion->m_centerOfMassAndMassFactor, &cellIdx);
            cell = cellIdx;
        }
    }
    motion->m_cellIndex = (hkUint8)cell;
    motion->m_solverId = hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>(0x7fffffff);
    motion->m_spaceSplitterWeight = 1;
}








}   // namespace f4m_14175f280
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175f3f0
// hknpMotionManager::markMotionForDeletion   hknpmotionmanager.cpp:289
#pragma push_macro("g_vectorfConstants")
namespace f4m_14175f400 {
#define g_vectorfConstants g_vectorfConstants_f
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId:hkHandle<unsigned,0x7fffffff,hknpMotionIdBaseDiscriminant>{};
struct hknpSolverIdDiscriminant;
struct MotionPropertiesIdTag; struct hknpMotionPropertiesId:hkHandle<unsigned short,0xffff,MotionPropertiesIdTag>{hknpMotionPropertiesId(){} explicit hknpMotionPropertiesId(unsigned short v):hkHandle(v){}};
struct hknpMotion {
 hknpMotionId m_nextFreeId;unsigned field04;unsigned __int64 field08;
 hkQuaternionf m_orientation;unsigned __int64 field20;unsigned field28;
 hkHandle<unsigned,0x7fffffff,hknpSolverIdDiscriminant> m_solverId;
 unsigned __int64 field30;hknpMotionPropertiesId m_motionPropertiesId;unsigned short field3a,field3c;
 unsigned char m_cellIndex,m_spaceSplitterWeight;
 hkVector4f m_linearVelocity,m_angularVelocity,m_previousStepLinearVelocity,m_previousStepAngularVelocity;
};
class hknpBodyManager;
class hknpMotionManager {public:
 hknpBodyManager* m_bodyManager;hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
 hkBool m_motionBufferIsUserOwned;hknpMotionId m_firstFreeMotionId,m_firstMarkedMotionId;
 unsigned m_numAllocatedMotions,m_numMarkedMotions,m_peakMotionIndex;
 void markMotionForDeletion(hknpMotionId);
};
// src: PC_PDB_2019 0x14175f400
void hknpMotionManager::markMotionForDeletion(hknpMotionId id){
 hknpMotion& motion=m_motions[int(id.value())];
 hkString::memSet16(&motion,&hkVector4f::getZero(),sizeof(hknpMotion)/16);
 const hkQuaternionf identity=hkQuaternionf::getIdentity();
 motion.m_cellIndex=0xff;motion.m_spaceSplitterWeight=0;
 motion.m_orientation=identity;
 motion.m_motionPropertiesId=hknpMotionPropertiesId(0);
 motion.m_solverId=hkHandle<unsigned,0x7fffffff,hknpSolverIdDiscriminant>::invalid();
 motion.m_nextFreeId=m_firstMarkedMotionId;
 m_firstMarkedMotionId=id;
 ++m_numMarkedMotions;
}
}   // namespace f4m_14175f400
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14175f470
// hknpMotionManager::deleteMarkedMotions   hknpmotionmanager.cpp:308
namespace f4m_14175f480 {
struct MotionIdTag;typedef hkHandle<int,0x7fffffff,MotionIdTag> hknpMotionId; struct hknpMotion {hknpMotionId m_nextFreeId;unsigned field04;unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78;};
class hknpBodyManager;
class hknpMotionManager {public:hknpBodyManager* m_bodyManager;hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;hkBool m_motionBufferIsUserOwned;hknpMotionId m_firstFreeMotionId,m_firstMarkedMotionId;unsigned m_numAllocatedMotions,m_numMarkedMotions,m_peakMotionIndex;int deleteMarkedMotions();};
// src: PC_PDB_2019 0x14175f480
int hknpMotionManager::deleteMarkedMotions(){hknpMotionId index=m_firstMarkedMotionId;unsigned count=m_numMarkedMotions;if(index.isValid()){hknpMotionId next=m_motions[index.value()].m_nextFreeId;while(next.isValid()){index=next;next=m_motions[index.value()].m_nextFreeId;}m_motions[index.value()].m_nextFreeId=m_firstFreeMotionId;m_firstFreeMotionId=m_firstMarkedMotionId;m_firstMarkedMotionId=hknpMotionId::invalid();m_numAllocatedMotions-=m_numMarkedMotions;m_numMarkedMotions=0;}return count;}
}   // namespace f4m_14175f480

// @f4 0x14175f4f0
// hknpMotionManager::rebuildFreeList   hknpmotionmanager.cpp:345
namespace f4m_14175f500 {
// src: PC_PDB_2019 0x14175f500

struct hknpMotionId
{
    int m_value;
    hknpMotionId() {}
    hknpMotionId(int v) : m_value(v) {}
    hknpMotionId& operator=(int v) { m_value = v; return *this; }
    hknpMotionId& operator=(const hknpMotionId& other) { m_value = other.m_value; return *this; }
    operator int() const { return m_value; }
};

struct hknpMotion
{
    hknpMotionId m_link;
    unsigned char m_motionState[124];
};

class hknpMotionManager
{
public:
    void* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;

    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    class CellData;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;

    void rebuildFreeList();
};

namespace hkAlgorithm
{
    template <typename T> class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a.m_value < b.m_value; }
    };
    template <typename T, typename LESS>
    void __cdecl quickSortRecursive(T* elems, int first, int last, LESS less);
    template <typename T, typename LESS>
    inline void quickSort(T* values, int count, LESS comparator) {
        if (count > 1) quickSortRecursive(values, 0, count - 1, comparator);
    }
}

void hknpMotionManager::rebuildFreeList()
{
    int numFreeSlots = m_motions.getCapacity() - m_numAllocatedMotions;
    hknpMotionId* freeIds = hkAllocateStack<hknpMotionId>(numFreeSlots);

    int numFree = 0;
    hknpMotionId id = m_firstFreeMotionId;
    if (id.m_value != 0x7fffffff) {
        hknpMotionId* out = freeIds;
        do {
            hknpMotionId* entry = out++;
            ++numFree;
            *entry = id;
            id = m_motions[id.m_value].m_link;
        } while (id.m_value != 0x7fffffff);
    }
    hkAlgorithm::quickSort(freeIds, numFree, hkAlgorithm::less<hknpMotionId>());

    m_firstFreeMotionId.m_value = 0x7fffffff;
    for (int i = numFree - 1; i >= 0; --i)
    {
        hknpMotionId current = freeIds[i];
        hknpMotion& motion = m_motions[current.m_value];
        motion.m_link = m_firstFreeMotionId;
        m_firstFreeMotionId = current;
    }

    hkDeallocateStack<hknpMotionId>(freeIds, numFreeSlots);
}
}   // namespace f4m_14175f500

// @f4 0x14175f740
// hknpMotionManager::calcNumActiveMotions   hknpmotionmanager.cpp:260
namespace f4m_14175f750 {
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

class hknpMotionManager {
public:
    int calcNumActiveMotions() const;

private:
    struct CellData {
        hkArray<hknpMotionId> m_solverIdToMotionId;
    };

    unsigned char m_motionStorageState[0x30];
    hkArray<CellData> m_cellData;
};

// src: PC_PDB_2019 0x14175f750
int hknpMotionManager::calcNumActiveMotions() const
{
    int numActiveMotions = 0;
    for (int cellIndex = 0; cellIndex < m_cellData.getSize(); ++cellIndex) {
        numActiveMotions += m_cellData[cellIndex].m_solverIdToMotionId.getSize() - 1;
    }
    return numActiveMotions;
}
}   // namespace f4m_14175f750

// @f4 0x14175f830
// hknpMotionManager::buildSolverIdToMotionIdMap   hknpmotionmanager.cpp:469
namespace f4m_14175f840 {
// Building the solver id to motion id map: every grid cell with more than one active motion gets a range of solver
// ids padded to a multiple of four; slot 0 of each range and the padding hold the invalid motion id (0).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hknpBodyManager;

struct hknpMotionId
{
    hkUint32 m_value;
};

struct hknpIdxRange
{
    hknpIdxRange(int start, int numElements) : m_start(start), m_numElements(numElements) {}

    int m_start;
    int m_numElements;
};

template <class T>
class hknpGrid
{
public:
    hkArray<T, ContainerHeap> m_entries;
};

struct hknpMotion
{
    hkUint8 m_data[128];
};

class hknpMotionManager
{
public:
    struct CellData
    {
        hkArray<hknpMotionId, ContainerHeap> m_solverIdToMotionId;
    };

    int calcNumActiveMotions() const;
    void buildSolverIdToMotionIdMap(hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverIdOut,
                                    hkArray<hknpMotionId, hkContainerHeapAllocator>& solverIdToMotionIdOut);

    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, ContainerHeap> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    hkUint32 m_numAllocatedMotions;
    hkUint32 m_numMarkedMotions;
    hkUint32 m_peakMotionIndex;
    hkArray<CellData, ContainerHeap> m_activeMotionGrid;
    hkBool m_isLocked;
};

// src: PC_PDB_2019 0x14175f840
void hknpMotionManager::buildSolverIdToMotionIdMap(hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverIdOut,
                                                   hkArray<hknpMotionId, hkContainerHeapAllocator>& solverIdToMotionIdOut)
{
    const int numCells = m_activeMotionGrid.getSize();
    // reserve() through the array's own allocator type would name hkContainerHeapAllocator::s_alloc (not in the symbol
    // map); the base reserve with the allocator's placeholder is the same call.
    solverIdToMotionIdOut._reserve(hkContainerHeapAllocator_s_alloc, calcNumActiveMotions() + 4 * numCells);

    int solverId = 0;
    for (int cellIdx = 0; cellIdx < numCells; cellIdx++)
    {
        const CellData& cell = m_activeMotionGrid[cellIdx];
        const int numMotions = cell.m_solverIdToMotionId.getSize();
        if (numMotions > 1)
        {
            cellIdxToGlobalSolverIdOut.m_entries[cellIdx] = hknpIdxRange(solverId, numMotions);
            const int numPadded = (numMotions + 3) & ~3;
            hknpMotionId* dst = solverIdToMotionIdOut.expandByUnchecked(numPadded);
            dst[0].m_value = 0;
            int i = 1;
            for (; i < numMotions; i++)
                dst[i] = cell.m_solverIdToMotionId[i];
            for (; i < numPadded; i++)
                dst[i].m_value = 0;
            solverId += numPadded;
        }
        else
        {
            cellIdxToGlobalSolverIdOut.m_entries[cellIdx] = hknpIdxRange(solverId, 0);
        }
    }
}
}   // namespace f4m_14175f840

// @f4 0x14175fd00
// hknpMotionManager::addActiveMotion   hknpmotionmanager.cpp:418
namespace f4m_14175fd10 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hknpMotionId {
    uint32_t m_value;
};

struct hknpMotion {
    uint8_t pad00[0x2c];
    hknpMotionId m_solverId;
    uint8_t pad30[0x0e];
    uint8_t m_cellIndex;
    uint8_t pad3f[0x1f];
};

struct hkIntArray {
    uint32_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
};

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);

class hknpMotionManager {
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    uint8_t pad00[0x30];
    hkIntArray* m_activeMotionGrid;
    uint8_t pad38[0x28];
};

// src: PC_PDB_2019 0x14175fd10
void hknpMotionManager::addActiveMotion(hknpMotion& motion, hknpMotionId motionId)
{
    hkIntArray* cell = &m_activeMotionGrid[motion.m_cellIndex];
    motion.m_solverId.m_value = cell->m_size;

    if (cell->m_size == (int)(cell->m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, cell, 4);
    }

    uint32_t* slot = &cell->m_data[cell->m_size];
    if (slot != 0)
    {
        *slot = motionId.m_value;
    }
    ++cell->m_size;
}
}   // namespace f4m_14175fd10

// @f4 0x14175fd70
// hknpMotionManager::removeActiveMotion   hknpmotionmanager.cpp:436
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14175fd80 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeActiveMotion@hknpMotionManager@@QEAAXAEAVhknpMotion@@UhknpMotionId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Motion/hknpMotionManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpStepInput;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	struct CellData
	{
		hkArray<hknpMotionId,hkContainerHeapAllocator> m_solverIdToMotionId;
	};
	void removeActiveMotion(hknpMotion & motion, hknpMotionId motionId);
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpSolverIdDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
void hknpMotionManager::removeActiveMotion(hknpMotion& motion, hknpMotionId motionId)
{
    hknpMotionManager::CellData& cell = m_activeMotionGrid[(int)motion.m_cellIndex];
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> solverId = motion.m_solverId;
    int last = cell.m_solverIdToMotionId.getSize() - 1;
    if (solverId.value() < (unsigned int)last)
    {
        hknpMotionId lastMotionId = cell.m_solverIdToMotionId[last];
        m_motions[(int)lastMotionId.value()].m_solverId = solverId;
        cell.m_solverIdToMotionId[(int)solverId.value()] = lastMotionId;
    }
    motion.m_solverId = hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>(0x7fffffff);
    cell.m_solverIdToMotionId.popBack();
}
}   // namespace f4m_14175fd80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175fde0
// hknpMotionManager::checkConsistency   hknpmotionmanager.cpp:569
namespace f4m_14175fdf0 {
class hknpMotionManager
{
public:
    void checkConsistency() const;
};

// src: PC_PDB_2019 0x14175fdf0
void hknpMotionManager::checkConsistency() const
{
}
}   // namespace f4m_14175fdf0

// @f4 0x14175fdf0
// hkMath::min2<unsigned int,unsigned int>   hkssemathfuncs.inl:856
namespace f4m_14175fe00 {
int hkMath_min2(int apArg1, int apArg2)
{
    return ((unsigned int)apArg1 < (unsigned int)apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14175fe00

// @f4 0x14175fe00
// hkMath::max2<unsigned int,unsigned int>   hkssemathfuncs.inl:823
namespace f4m_14175fe10 {
// Returns the larger of two unsigned values.
unsigned int hkMath_max2(unsigned int a, unsigned int b)
{
    if (a > b) {
        b = a;
    }
    return b;
}
}   // namespace f4m_14175fe10

// @f4 0x14175fe10
// hkArrayUtil::construct<hknpMotionManager::CellData>   hkarrayutil.inl:15
namespace f4m_14175fe20 {
void hkArrayUtil_construct(uint64_t *argument1,int argument2)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  if (0 < argument2) {
    do {
      if (argument1 != (uint64_t *)0x0) {
        *argument1 = 0;
        *(uint32_t *)(argument1 + 1) = 0;
        *(uint32_t *)((int64_t)argument1 + 0xc) = 0x80000000;
      }
      argument1 = argument1 + 2;
      value1 = value1 + -1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_14175fe20

// @f4 0x141760040
// hkAlgorithm::quickSortRecursive<hknpMotionId,hkAlgorithm::less<hknpMotionId> >   hksort.inl:92
namespace f4m_141760050 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }

    TYPE m_value;
};

struct hknpMotionIdBaseDiscriminant;

struct hknpMotionId : public hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141760050
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hknpMotionId, less<hknpMotionId> >(hknpMotionId* pArr, int d, int h, less<hknpMotionId> cmpLess);
}
}   // namespace f4m_141760050

// @f4 0x1417607a0
// hkArrayBase<hknpMotionManager::CellData>::_setSize   hkarray.inl:310
namespace f4m_1417607b0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1417607b0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_1417607b0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1417607b0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1417607b0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1417607b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417607b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1417607b0 {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult_1417607b0* out, hkMemoryAllocator_1417607b0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1417607b0 {
    CellData_1417607b0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize(hkMemoryAllocator_1417607b0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1417607b0 res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1417607b0));
        }
        int numDestruct = m_size - n;
        CellData_1417607b0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1417607b0();
        }
        int numConstruct = n - m_size;
        CellData_1417607b0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1417607b0();
        }
        m_size = n;
    }
};

void call_1417607b0(hkArrayBase_1417607b0* a, hkMemoryAllocator_1417607b0& alloc, int n) {
    a->hkArrayBase_setSize(alloc, n);
}
}   // namespace f4m_1417607b0

// @f4 0x141760db0
// hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141760dc0 {
void hkArray_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141760dc0
