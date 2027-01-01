#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <algorithm>
#include <intrin.h>
#include <type_traits>
#include <windows.h>
#include <new>

// @f4 0x1414d4df0
// hknpActionManager::hknpActionManager   hknpactionmanager.cpp:38
namespace f4m_1414d4e00 {
// src: RTTI
class ActionManagerBase {
public:
    virtual ~ActionManagerBase();

protected:
    ActionManagerBase() : memSizeAndRefCount(0xffff0001u) {}

private:
    uint32_t memSizeAndRefCount; // src: reasoned from the packed reference-count initializer
};

// src: modding community
template <class T>
struct ActionArray {
    ActionArray() : data(0), size(0), capacityAndFlags(0x80000000u) {}

    T* data;
    int size;
    uint32_t capacityAndFlags;
};

// src: reasoned from the word array and bit count
struct ActionBitField {
    ActionBitField() : numBits(0) {}

    ActionArray<uint32_t> words;
    int numBits;

    void hkBitFieldBase_setSizeAndFill(int start, int size, int fillValue) throw();
};

class hknpActionManager;
class hknpAction; // src: RTTI
struct hknpStepInput; // src: RTTI
class hkVector4f; // src: RTTI
struct hknpBodyId; // src: RTTI

// src: RTTI and the signal slot names
namespace hkSignal2_subscribe { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal2_subscribe_2 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal1_subscribe { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal2_subscribe_3 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }

// src: reasoned from the world access and signal subscriptions
class hknpWorld {
public:
    struct Signal {
        void* slots;
        template <class Callback>
        void subscribe(hknpActionManager* listener, Callback callback, const char* name) throw();
    };

    struct BodyAccessLock {
        uintptr_t state;

        void hknpThreadSafetyCheck_acquireReadAccess() throw();
        void hknpThreadSafetyCheck_releaseReadAccess() throw();
    };

    std::aligned_storage<0x20, 8>::type worldBase;
    ActionArray<void> bodies;
    std::aligned_storage<0x480, 8>::type bodyAndSimulationState;
    struct Signals {
        hkSignal1_subscribe::Signal worldSignal;
        hkSignal2_subscribe_3::Signal vectorSignal;
        std::aligned_storage<0x28, 8>::type signalState;
        hkSignal2_subscribe_2::Signal bodySignal;
        std::aligned_storage<0x88, 8>::type eventSignals;
        hkSignal2_subscribe::Signal stepSignal;
    };

    Signals signals;
    std::aligned_storage<0x110, 8>::type simulationState;
    BodyAccessLock bodyAccessLock;
};

// src: RTTI and the ActionManager signal slot name
class hknpActionManager : public ActionManagerBase {
public:
    explicit hknpActionManager(hknpWorld* world);
    virtual ~hknpActionManager();

    void hknpActionManagerEx_onPreCollide(hknpWorld*, const hknpStepInput&);
    void hknpActionManagerEx_onBodyDestroyed(hknpWorld*, hknpBodyId);
    void hknpActionManagerEx_onWorldDestroyed(hknpWorld*);
    void hknpActionManagerEx_onWorldShifted(hknpWorld*, const hkVector4f&);

private:
    hknpWorld* world;
    ActionArray<hknpAction*> actions;
    ActionBitField bodyFlags;
    struct ExecutionState {
        ExecutionState() : actionState(0), stepState(0) {}
        void* actionState;
        void* stepState;
    };

    ExecutionState executionState;
};



struct ScopedReadAccess {
    hknpWorld::BodyAccessLock* lock;
    ScopedReadAccess(hknpWorld::BodyAccessLock* l) : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~ScopedReadAccess() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }
};

hknpActionManager::hknpActionManager(hknpWorld* world)
    : world(world)
{
    hknpWorld* bodyWorld = this->world;
    int bodyCapacity;
    {
        ScopedReadAccess guard(&bodyWorld->bodyAccessLock);
        bodyCapacity = static_cast<int>(bodyWorld->bodies.capacityAndFlags & 0x3fffffffu);
    }
    bodyFlags.hkBitFieldBase_setSizeAndFill(0, bodyCapacity, 0);
    hknpWorld::Signals& signals = this->world->signals;
    signals.stepSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onPreCollide, "ActionManager");
    signals.bodySignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onBodyDestroyed, "ActionManager");
    signals.worldSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onWorldDestroyed, "ActionManager");
    signals.vectorSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onWorldShifted, "ActionManager");
}
}   // namespace f4m_1414d4e00

// @f4 0x1414d5430
// hknpActionManager::removeAction   hknpactionmanager.cpp:115
namespace f4m_1414d5440 {
class hknpWorld;
class hknpActionManager;
class hkSlot;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

class hknpAction : public hkReferencedObject
{
public:
    enum Result
    {
        RESULT_OK
    };

    virtual Result applyAction(hknpWorld* world, float deltaTime) = 0;   // 20
    virtual void removeBody(hknpBodyId bodyId);                          // 28
    virtual void Unk30() = 0;                                            // 30: pure, name not known
    virtual void onActionAdded(hknpActionManager* manager);              // 38
    virtual void onActionRemoved(hknpActionManager* manager);            // 40
};

class hkSignal
{
protected:
    hkSlot* m_slots;   // 00
};

template <typename P0>
class hkSignal1 : public hkSignal
{
public:
    void fire(P0 p0);
};

class hknpActionManager : public hkReferencedObject
{
public:
    struct Signals
    {
        hkSignal1<hknpAction*> m_actionAdded;     // 40  src: reasoned name
        hkSignal1<hknpAction*> m_actionRemoved;   // 48  src: reasoned name
    };

    hkResult removeAction(hknpAction* action);

    hknpWorld* m_world;                                               // 10
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> m_actions;   // 18
    hkUint64 unk28;                                                   // 28: m_bodies (hkBitField), not used here
    hkUint64 unk30;                                                   // 30
    hkUint64 unk38;                                                   // 38
    Signals m_signals;                                                // 40
};

// src: PC_PDB_2019 0x1414d5440
hkResult hknpActionManager::removeAction(hknpAction* action)
{
    // indexOf compares against a temporary hkRefPtr, which takes and drops a reference around the search.
    int index = m_actions.indexOf(action);
    if (index != -1)
    {
        m_signals.m_actionRemoved.fire(action);
        m_actions[index]->onActionRemoved(this);
        m_actions.removeAt(index);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1414d5440

// @f4 0x1414d55b0
// hknpActionManager::isActionAdded   hknpactionmanager.cpp:128
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414d55c0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?isActionAdded@hknpActionManager@@QEBA_NPEAVhknpAction@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Actions/hknpActionManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpAction *> : public hkSignal
{
};
class hknpActionManager : public hkReferencedObject
{
public:
	struct ActionAddedSignal;
	struct ActionRemovedSignal;
	struct Signals;
	struct ActionAddedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct ActionRemovedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct Signals
	{
		hknpActionManager::ActionAddedSignal m_actionAdded;
		hknpActionManager::ActionRemovedSignal m_actionRemoved;
	};
	bool isActionAdded(hknpAction * action) const;
	hknpWorld* m_world;
	hkArray<hkRefPtr<hknpAction>,hkContainerHeapAllocator> m_actions;
	hkBitField m_bodies;
	hknpActionManager::Signals m_signals;
};
class hknpAction : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
bool hknpActionManager::isActionAdded(hknpAction* action) const
{
    return m_actions.indexOf(action) != -1;
}
}   // namespace f4m_1414d55c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414d5670
// hknpActionManager::applyActions   hknpactionmanager.cpp:133
namespace f4m_1414d5680 {
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* tag;
        hkUint32 time;
    };

    // Field names inferred from buffer allocation and timer writes.
    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* tag)
    {
        if (current < limit)
        {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(current);
            entry->tag = tag;
            entry->time = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(entry + 1);
        }
    }
};

class hknpActionManager;
class hknpWorld;
struct hknpBodyId;

class hknpAction : public hkReferencedObject
{
public:
    enum Result { Remove = 1 }; // enumerator name inferred
    virtual void getBodies(const hknpBodyId*&, int&) const = 0;
    virtual void removeBody(hknpBodyId);
    virtual Result applyAction(hknpWorld*, float) = 0;
    virtual void onActionAdded(hknpActionManager*);
    virtual void onActionRemoved(hknpActionManager*);
};

template<class T>
class hkSignal1
{
    hkUlong taggedHead; // inferred from signal traversal
public:
    void fire(T);
};

class hkBitField
{
    hkArray<hkUint32> words;
    int bitCount; // inferred: count after the word array
};

class hknpActionManager : public hkReferencedObject
{
public:
    void applyActions(float deltaTime);

private:
    struct Signals
    {
        hkSignal1<hknpAction*> actionAdded;
        hkSignal1<hknpAction*> actionRemoved;
    };

    hknpWorld* m_world;
    hkArray<hkRefPtr<hknpAction> > m_actions;
    hkBitField m_bodies;
    Signals m_signals;
};

// src: PC_PDB_2019 0x1414d5680
void hknpActionManager::applyActions(float deltaTime)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    stream->recordTimer("TtApplyActions");
    if (m_world)
    {
        for (int i = 0; i < m_actions.getSize(); ++i)
        {
            if (m_actions[i]->applyAction(m_world, deltaTime) == hknpAction::Remove)
            {
                m_signals.actionRemoved.fire(m_actions[i]);
                m_actions[i]->onActionRemoved(this);
                m_actions.removeAtAndCopy(i);
                --i;
            }
        }
    }
    stream->recordTimer("Et");
}
}   // namespace f4m_1414d5680

// @f4 0x1414d5820
// `anonymous namespace'::hknpActionManagerEx::unsubscribeFromWorld   hknpactionmanager.cpp:65
namespace f4m_1414d5830 {
// src: PC_PDB_2019 0x1414d5830

struct hkSlot;

struct hkSignal {
    void* m_slots;  // hkPtrAndInt<hkSlot, unsigned int, 3>
    void unsubscribeAll(void* listener);  // src: PC_PDB_2019 0x1416a5250
};

struct hkSignal1 : hkSignal {};
struct hkSignal2 : hkSignal {};

struct hknpWorldSignals {
    hkSignal1 m_worldDestroyed;   // +0x00
    hkSignal2 m_worldShifted;     // +0x08
    char pad_010[0x38 - 0x10];
    hkSignal2 m_bodyDestroyed;    // +0x38
    char pad_040[0xc8 - 0x40];
    hkSignal2 m_preCollide;       // +0xc8
};

struct hknpWorld {
    char pad_000[0x4b0];
    hknpWorldSignals m_signals;   // +0x4b0
};

struct hkBaseObject {
    virtual ~hkBaseObject();
};

struct hkReferencedObject : hkBaseObject {
    unsigned int m_memSizeAndRefCount;  // +0x08
};

struct hknpActionManager : hkReferencedObject {
    hknpWorld* m_world;  // +0x10
};

namespace {

class hknpActionManagerEx : public hknpActionManager {
public:
    void unsubscribeFromWorld();  // src: PC_PDB_2019 0x1414d5830
};

void hknpActionManagerEx::unsubscribeFromWorld() {
    hknpWorld* world = m_world;
    if (world) {
        hknpWorldSignals* signals = &world->m_signals;
        signals->m_preCollide.unsubscribeAll(this);
        signals->m_bodyDestroyed.unsubscribeAll(this);
        signals->m_worldDestroyed.unsubscribeAll(this);
        signals->m_worldShifted.unsubscribeAll(this);
        m_world = nullptr;
    }
}

}  // namespace
}   // namespace f4m_1414d5830

// @f4 0x1414d5890
// `anonymous namespace'::hknpActionManagerEx::onPreCollide   hknpactionmanager.cpp:152
namespace f4m_1414d58a0 {
class hknpActionManager { public: void applyActions(float); };

void hknpActionManagerEx_onPreCollide_2(hknpActionManager* manager, void*, const float* step)
{
    manager->applyActions(*step);
}
}   // namespace f4m_1414d58a0

// @f4 0x1414d58a0
// `anonymous namespace'::hknpActionManagerEx::onBodyDestroyed   hknpactionmanager.cpp:158
namespace f4m_1414d58b0 {
struct hknpWorld
{
};

struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpAction
{
    void* m_vtable;
};

struct hknpActionManagerEx
{
    char pad00[0x18];
    hknpAction** m_actions;
    int m_actionCount;
    char pad24[4];
    uint32_t* m_bits;
    char pad30[8];
    uint32_t m_capacity;

    void onBodyDestroyed(hknpWorld* world, hknpBodyId bodyId);
};

extern void FUN_1414d58b0_ActionCallback(hknpAction* action, uint32_t bodyId);

// src: PC_PDB_2019 0x1414d58b0
void hknpActionManagerEx::onBodyDestroyed(hknpWorld* world, hknpBodyId bodyId)
{
    if (bodyId.m_value >= m_capacity)
        return;

    uint32_t* wordPtr = m_bits + (static_cast<int>(bodyId.m_value) >> 5);
    uint32_t bitIndex = bodyId.m_value & 0x1f;
    if (((*wordPtr >> bitIndex) & 0xff & 1) == 0)
        return;

    for (int index = 0; index < m_actionCount; index++)
    {
        hknpAction* action = m_actions[index];
        void** vtbl = (void**)action->m_vtable;
        ((void (*)(hknpAction*, uint32_t))vtbl[5])(action, bodyId.m_value);
    }

    uint32_t* clearPtr = m_bits + (static_cast<int>(bodyId.m_value) >> 5);
    uint32_t clearBit = bodyId.m_value & 0x1f;
    *clearPtr &= ~(1u << clearBit);
}
}   // namespace f4m_1414d58b0

// @f4 0x1414d5940
// `anonymous namespace'::hknpActionManagerEx::onWorldDestroyed   hknpactionmanager.cpp:172
namespace f4m_1414d5950 {
// Same code as 0x14019c020 (matched). Original name unknown.
void hknpActionManagerEx_unsubscribeFromWorld();

void hknpActionManagerEx_onWorldDestroyed_2(void)
{
    hknpActionManagerEx_unsubscribeFromWorld();
    return;
}
}   // namespace f4m_1414d5950

// @f4 0x1414d5950
// `anonymous namespace'::hknpActionManagerEx::onWorldShifted   hknpactionmanager.cpp:178
namespace f4m_1414d5960 {
struct ChildVisitor_1414d5960 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(void* arg);
};

struct ChildNode_1414d5960 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ChildVisitor_1414d5960** children;
    int childCount;
};

struct ChildOwner_1414d5960 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ChildNode_1414d5960* node;
};

void hknpActionManagerEx_onWorldShifted_2(ChildNode_1414d5960* node, uint64_t unused, void* arg)
{
    for (int i = 0; i < node->childCount; ++i) {
        ChildVisitor_1414d5960* child = node->children[i];
        child->unk48(arg);
    }
}
}   // namespace f4m_1414d5960

// @f4 0x1414d5c40
// hkAlgorithm::quickSortRecursive<unsigned int,hkAlgorithm::less<unsigned int> >   hksort.inl:92
namespace f4m_1414d5c50 {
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
    // src: PC_PDB_2019 0x1414d5c50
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

    template void quickSortRecursive<unsigned int, less<unsigned int> >(unsigned int* pArr, int d, int h, less<unsigned int> cmpLess);
}
}   // namespace f4m_1414d5c50

// @f4 0x1414d5d10
// hkSignal1<hknpWorld *>::subscribe<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *)>   hksignalslots.hxx:97
namespace f4m_1414d5d20 {
// weak twin of 0x1414c7710 (L0207): only the derived MemberSlot vftable differs. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dbb958[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dbb958);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_1414d5d20

// @f4 0x1414d5da0
// hkSignal2<hknpWorld *,hknpStepInput const &>::subscribe<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>   hksignalslots.hxx:97
namespace f4m_1414d5db0 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld *,hknpStepInput const &>::subscribe<`anonymous namespace'::hknpActionManagerEx, void (__cdecl hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142dbb8f8[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142dbb8f8;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_1414d5db0

// @f4 0x1414d5e30
// hkSignal2<hknpWorld *,hkVector4f const &>::subscribe<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hkVector4f const &)>   hksignalslots.hxx:97
namespace f4m_1414d5e40 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dbb998[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal2_subscribe_3(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dbb998);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_1414d5e40

// @f4 0x1414d5ec0
// hkSignal2<hknpWorld *,hknpBodyId>::subscribe<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:97
namespace f4m_1414d5ed0 {
// src: PC_PDB_2019 0x1414d5ed0
// hkSignal2<hknpWorld * __ptr64,hknpBodyId>::subscribe<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld * __ptr64,hknpBodyId) __ptr64>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142dbb918[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_2(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142dbb918;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_1414d5ed0

// @f4 0x1414d6310
// hknpActionManager::Signals::~Signals
namespace f4m_1414d6320 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void hkSignal_destroy(Object* obj);

void hknpActionManager_Signals_dtor(Object* obj)
{
    hkSignal_destroy(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    hkSignal_destroy(obj);
}
}   // namespace f4m_1414d6320

// @f4 0x1414d6360
// hkSignal1<hknpWorld *>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *)>::operator new   hksignalslots.hxx:51
namespace f4m_1414d6370 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_1414d6370

// @f4 0x1414d6390
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>::operator new   hksignalslots.hxx:51
namespace f4m_1414d63a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_1414d63a0

// @f4 0x1414d63c0
// hkSignal2<hknpWorld *,hkVector4f const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hkVector4f const &)>::operator new   hksignalslots.hxx:51
namespace f4m_1414d63d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_1414d63d0

// @f4 0x1414d63f0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpBodyId)>::operator new   hksignalslots.hxx:51
namespace f4m_1414d6400 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new_3()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_1414d6400

// @f4 0x1414d6420
// hkSignal1<hknpWorld *>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *)>::operator delete   hksignalslots.hxx:51
namespace f4m_1414d6430 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1414d6430

// @f4 0x1414d6460
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>::operator del   hksignalslots.hxx:51
namespace f4m_1414d6470 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1414d6470

// @f4 0x1414d64a0
// hkSignal2<hknpWorld *,hkVector4f const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hkVector4f const &)>::operator delete   hksignalslots.hxx:51
namespace f4m_1414d64b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1414d64b0

// @f4 0x1414d64e0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpBodyId)>::operator delete   hksignalslots.hxx:51
namespace f4m_1414d64f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1414d64f0

// @f4 0x1414d6530
// hkSignal1<hknpWorld *>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_1414d6540 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1414d6540

// @f4 0x1414d6570
// hkSignal2<hknpWorld *,hknpStepInput const &>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_1414d6580 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1414d6580

// @f4 0x1414d65b0
// hkSignal2<hknpWorld *,hkVector4f const &>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_1414d65c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1414d65c0

// @f4 0x1414d6680
// hkSignal1<hknpWorld *>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *)>::`scalar deleting destructor'
namespace f4m_1414d6690 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpActionManagerEx; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpActionManagerEx(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1414d6690

// @f4 0x1414d66c0
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>::`scalar dele
namespace f4m_1414d66d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1414d66d0

// @f4 0x1414d6700
// hkSignal2<hknpWorld *,hkVector4f const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hkVector4f const &)>::`scalar deleting d
namespace f4m_1414d6710 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_destructor_2(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1414d6710

// @f4 0x1414d6740
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpBodyId)>::`scalar deleting destructor'
namespace f4m_1414d6750 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_destructor_3(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1414d6750

// @f4 0x1414d67f0
// hkSignal1<hknpWorld *>::Slot::`scalar deleting destructor'
namespace f4m_1414d6800 {
extern const void* DAT_142c86ac8[];
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// src: RTTI hkSlot identifies the deleting destructor.
void* DeleteHavokSlot(void* slot, unsigned int flags)
{
    *static_cast<const void**>(slot) = DAT_142c86ac8;
    if (flags & 1) {
        void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
        typedef void (*FreeSized)(void*, void*, unsigned int);
        ((FreeSized)(*static_cast<void***>(allocator))[2])(allocator, slot, 24);
    }
    return slot;
}
}   // namespace f4m_1414d6800

// @f4 0x1414d6830
// hkSignal2<hknpWorld *,hknpStepInput const &>::Slot::`scalar deleting destructor'
namespace f4m_1414d6840 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpStepInputConstSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpStepInputConstSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1414d6840

// @f4 0x1414d6870
// hkSignal2<hknpWorld *,hkVector4f const &>::Slot::`scalar deleting destructor'
namespace f4m_1414d6880 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHkVector4fConstSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHkVector4fConstSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1414d6880

// @f4 0x1414d68b0
// hknpActionManager::`scalar deleting destructor'
namespace f4m_1414d68c0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct TlsContext_1414d68c0
{
    uint64_t unk00;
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
    void* unk58;
};

struct TlsManager_1414d68c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t value);
};

struct Object_1414d68c0
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

void hknpActionManager_dtor(Object_1414d68c0* object);

Object_1414d68c0* hknpActionManager_scalar_deleting_destructor(Object_1414d68c0* object, int flag)
{
    hknpActionManager_dtor(object);

    if (flag & 1)
    {
        uint32_t value = 0x50;
        uint16_t field = object->unk0a;
        if (field != 0xffff)
            value = field;

        TlsContext_1414d68c0* ctx = (TlsContext_1414d68c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsManager_1414d68c0* manager = *(TlsManager_1414d68c0**)&ctx->unk58;
        manager->unk10(object, value);
    }

    return object;
}
}   // namespace f4m_1414d68c0

// @f4 0x1414d69e0
// hkSignal1<hknpAction *>::_fire   hksignalslots.hxx:124
namespace f4m_1414d69f0 {
// hkSignal1_fire: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void unknown008();
    virtual void unknown010(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void hkSignal1_fire(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::hkSignal1_fire(void* argument)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->unknown010(argument);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace f4m_1414d69f0

// @f4 0x1414d6b40
// hkSignal1<hknpWorld *>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *)>::call   hksignalslots.hxx:58
namespace f4m_1414d6b50 {
struct Object_1414d6b50
{
    void hkSignal1_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414d6b50::hkSignal1_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_1414d6b50

// @f4 0x1414d6b50
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>::call   hksignalslots.hxx:58
namespace f4m_1414d6b60 {
struct Object_1414d6b60
{
    void hkSignal2_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414d6b60::hkSignal2_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_1414d6b60

// @f4 0x1414d6b60
// hkSignal2<hknpWorld *,hkVector4f const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hkVector4f const &)>::call   hksignalslots.hxx:58
namespace f4m_1414d6b70 {
struct Object_1414d6b70
{
    void hkSignal2_MemberSlot_call_2();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414d6b70::hkSignal2_MemberSlot_call_2()
{
    callback(context);
}
}   // namespace f4m_1414d6b70

// @f4 0x1414d6b70
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpBodyId)>::call   hksignalslots.hxx:58
namespace f4m_1414d6b80 {
// hkSignal2_MemberSlot_call_3: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void hkSignal2_MemberSlot_call_3(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

namespace
{
class __single_inheritance hknpActionManagerEx;  // src: RTTI (a class in an anonymous namespace)
}

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<hknpActionManagerEx, void (hknpActionManagerEx::*)(hknpWorld*, hknpBodyId)>::hkSignal2_MemberSlot_call_3(hknpWorld* p0, hknpBodyId p1);
}   // namespace f4m_1414d6b80

// @f4 0x1414d6d40
// hkSignal1<hknpAction *>::fire   hksignalslots.hxx:120
namespace f4m_1414d6d50 {
// hkSignal1_fire_2: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void unknown008();
    virtual void unknown010(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void hkSignal1_fire_2(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::hkSignal1_fire_2(void* argument)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->unknown010(argument);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace f4m_1414d6d50

// @f4 0x1414d6e10
// hknpWorld::getBodyCapacity   hknpworld.inl:64
namespace f4m_1414d6e20 {
// Prepares the sub-object.  src: reasoned name
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* aSub);

// Finishes the sub-object.  src: reasoned name
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* aSub);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x2c];
    unsigned int m_u2c;   // 0x2c
    char pad030[0x660];
    char m_sub690[0x08];  // 0x690
};

// Rebuilds the sub-object and returns the masked flags.
// src: reasoned name
unsigned int hknpWorld_getBodyCapacity(Self* self)
{
    struct SubHandle { void* m_pSub; };
    SubHandle handle;
    handle.m_pSub = (char*)self + 0x690;
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    unsigned int flags = self->m_u2c & 0x3fffffff;
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);
    return flags;
}
}   // namespace f4m_1414d6e20

// @f4 0x1414d6eb0
// hkSignal1<hknpWorld *>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1414d6ec0 {
int hkSignal1_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d6ec0

// @f4 0x1414d6ed0
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1414d6ee0 {
int hkSignal2_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d6ee0

// @f4 0x1414d6ef0
// hkSignal2<hknpWorld *,hkVector4f const &>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hkVector4f const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1414d6f00 {
int hkSignal2_MemberSlot_matchMethod_2(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d6f00

// @f4 0x1414d6f10
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld *,hknpBodyId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1414d6f20 {
int hkSignal2_MemberSlot_matchMethod_3(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d6f20
