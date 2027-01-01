#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1417734f0
// hknpEventDispatcher::getSignal   hknpeventdispatcher.cpp:92
namespace f4m_141773500 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hknpWorld;
struct hknpSolverData;
class hknpSimulationThreadContext;
struct hkContainerHeapAllocator;
class hkSlot;
struct hknpEventHandlerInput;
struct hknpEvent;

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    void operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    bool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }

    STORAGE m_storage;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyId
{
    explicit hknpBodyId(hkUint32 value) : m_serialAndIndex(value) {}

    hkUint32 m_serialAndIndex;
};

struct hknpEventType
{
    enum Enum
    {
        NUM_TYPES = 0
    };
};

template<typename P1, typename P2>
struct hkSignal2
{
    hkSlot* m_slots;
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

class hkSecondaryCommandDispatcher
{
public:
    virtual ~hkSecondaryCommandDispatcher();

    uint32_t m_memSizeAndRefCount;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    enum { INVALID_ENTRY = 0xffff };

    struct Entry
    {
        hkUint16                               m_nextEntry;
        hkEnum<hknpEventType::Enum, hkUint16>  m_eventType;
        hknpEventSignal                        m_signal;
    };

    hknpEventSignal& getSignal(hknpEventType::Enum eventType);

protected:
    Entry* allocateEntry(hknpBodyId bodyId);

    hknpWorld*                                  m_world;
    hknpSolverData*                             m_solverData;
    void*                                       m_commandWriter;
    hknpSimulationThreadContext*                m_simulationThreadContext;
    hkUint16                                    m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator>    m_entryPool;
    hkArray<hkUint16, hkContainerHeapAllocator> m_bodyToEntryMap;
};

// The global signals hang off body 0's entry chain.
// src: PC_PDB_2019 0x141773500
hknpEventSignal& hknpEventDispatcher::getSignal(hknpEventType::Enum eventType)
{
    for (hkUint16 i = m_bodyToEntryMap[0]; i != INVALID_ENTRY; i = m_entryPool[i].m_nextEntry)
    {
        if (m_entryPool[i].m_eventType == eventType)
        {
            return m_entryPool[i].m_signal;
        }
    }
    Entry* entry = allocateEntry(hknpBodyId(0));
    entry->m_eventType = eventType;
    return entry->m_signal;
}
}   // namespace f4m_141773500

// @f4 0x1417736a0
// hknpEventDispatcher::unsubscribeAllSignals   hknpeventdispatcher.cpp:109
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417736b0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?unsubscribeAllSignals@hknpEventDispatcher@@QEAAXUhknpBodyId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/Events/hknpEventDispatcher.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> class hkBlockStream;
template<class T0, class T1> struct hkSignal2;
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> class hkRelArray;
template<class T0> struct hkSignal1;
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
class hkUnionFind;
class hkcdVertex;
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
class hknpCdPairStream;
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
struct hknpCollisionPair;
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
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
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
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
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
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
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
	void reset();
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal2<hknpEventHandlerInput const &,hknpEvent const &> : public hkSignal
{
};
struct hknpEventSignal : public hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>
{
};
struct hknpEventType
{
	enum Enum {};
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
	struct Entry;
	struct Entry
	{
		unsigned short m_nextEntry;
		hkEnum<hknpEventType::Enum,unsigned short> m_eventType;
		hknpEventSignal m_signal;
	};
	void unsubscribeAllSignals(hknpBodyId id);
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned short m_firstFreeElement;
	hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
	hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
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
class hkCommand
{
public:
	enum PrimaryType {};
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
struct hknpEventHandlerInput
{
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned int m_bodiesAreReversed;
};
struct hknpEvent : public hkCommand
{
};
// src: PC_PDB_2019 0x1417736b0
void hknpEventDispatcher::unsubscribeAllSignals(hknpBodyId id)
{
    if ((unsigned int)id.value() < (unsigned int)m_bodyToEntryMap.getSize())
    {
        unsigned short entryIdx = m_bodyToEntryMap[(int)id.value()];
        if (entryIdx != 0xffff)
        {
            Entry* first = &m_entryPool[(int)entryIdx];
            int firstIdx = (int)(first - m_entryPool.begin());
            first->m_signal.reset();
            m_bodyToEntryMap[(int)id.value()] = 0xffff;
            Entry* last;
            do
            {
                last = &m_entryPool[(int)entryIdx];
                last->m_signal.reset();
                entryIdx = last->m_nextEntry;
            } while (entryIdx != 0xffff);
            last->m_nextEntry = m_firstFreeElement;
            m_firstFreeElement = (unsigned short)firstIdx;
        }
    }
}
}   // namespace f4m_1417736b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141773760
// hknpEventDispatcher::print   hknpeventdispatcher.cpp:139
namespace f4m_141773770 {
class hknpWorld;
class hkOstream;

class hkCommand
{
public:
    uint16_t m_sizePaddedTo16;
    uint16_t m_primaryType;
    uint16_t m_subType;
    uint16_t m_filterBits;
};

class hknpEvent : public hkCommand
{
};

class hknpTriggerEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739e80
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldStatusEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739aa0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldProcessedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739d60
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc100
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc2b0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBinaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee90
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyActivationEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eed50
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpLinearIntegrationClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc400
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyBreachedExpandedAabbEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eedf0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpUnaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee20
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

void hknpBodyExitedBroadPhaseEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpConstraintForceEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpConstraintForceExceededEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved0Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved1Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved2Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved3Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);

class hknpEventDispatcher
{
public:
    virtual void print(const hkCommand& command, hkOstream& stream) const;

    uint32_t m_memSizeAndRefCount;
    uint32_t unk0C;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141773770
void hknpEventDispatcher::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_subType)
    {
    case 0:
        static_cast<const hknpTriggerEvent&>(command).printCommand(m_world, stream);
        break;
    case 1:
        static_cast<const hknpManifoldStatusEvent&>(command).printCommand(m_world, stream);
        break;
    case 2:
        static_cast<const hknpManifoldProcessedEvent&>(command).printCommand(m_world, stream);
        break;
    case 3:
        static_cast<const hknpContactImpulseEvent&>(command).printCommand(m_world, stream);
        break;
    case 4:
        static_cast<const hknpContactImpulseClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 5:
        static_cast<const hknpBinaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 11:
        static_cast<const hknpBodyActivationEvent&>(command).printCommand(m_world, stream);
        break;
    case 12:
        hknpBodyExitedBroadPhaseEvent_printCommand(command, m_world, stream);
        break;
    case 13:
        static_cast<const hknpLinearIntegrationClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 14:
        static_cast<const hknpBodyBreachedExpandedAabbEvent&>(command).printCommand(m_world, stream);
        break;
    case 15:
        static_cast<const hknpUnaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 21:
        hknpConstraintForceEvent_printCommand(command, m_world, stream);
        break;
    case 22:
        hknpConstraintForceExceededEvent_printCommand(command, m_world, stream);
        break;
    case 23:
        hknpReserved0Event_printCommand(command, m_world, stream);
        break;
    case 24:
        hknpReserved1Event_printCommand(command, m_world, stream);
        break;
    case 25:
        hknpReserved2Event_printCommand(command, m_world, stream);
        break;
    case 26:
        hknpReserved3Event_printCommand(command, m_world, stream);
        break;
    case 32:
        // this event type has nothing to print
        return;
    }
}
}   // namespace f4m_141773770

// @f4 0x1417738e0
// hknpEventDispatcher::allocateEntry   hknpeventdispatcher.cpp:26
namespace f4m_1417738f0 {
// src: PC_PDB_2019 0x1417738f0

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    unsigned int value() const { return m_serialAndIndex; }
};

struct hknpEventSignal {
    hknpEventSignal() : m_data(0) {}
    hkUint64 m_data;
};

class hkSecondaryCommandDispatcher {
public:
    hkUint64 unk00;
    hkUint64 unk08;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher {
public:
    struct Entry {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        hknpEventSignal m_signal;
    };

    Entry* allocateEntry(hknpBodyId id);

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator> m_entryPool;
    hkArray<unsigned short, hkContainerHeapAllocator> m_bodyToEntryMap;
};

hknpEventDispatcher::Entry* hknpEventDispatcher::allocateEntry(hknpBodyId id) {
    unsigned short freeIdx = m_firstFreeElement;
    Entry* entry;
    if (freeIdx != 0xFFFF) {
        entry = &m_entryPool[freeIdx];
        m_firstFreeElement = entry->m_nextEntry;
    } else {
        freeIdx = static_cast<unsigned short>(m_entryPool.getSize());
        entry = m_entryPool.expandBy(1);
    }
    entry->m_nextEntry = m_bodyToEntryMap[id.value()];
    m_bodyToEntryMap[id.value()] = freeIdx;
    return entry;
}
}   // namespace f4m_1417738f0

// @f4 0x1417739c0
// hknpEventDispatcher::freeEntry   hknpeventdispatcher.cpp:46
namespace f4m_1417739d0 {
struct hknpBodyId
{
    uint32_t m_value;
    uint32_t value() const { return m_value; }
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T& operator[](int i) { return m_data[i]; }
    T* begin() { return m_data; }
};

class hkSecondaryCommandDispatcher
{
public:
    virtual void Slot0();
    uint64_t pad08;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t pad04;
        uint64_t m_signal;
    };

    void freeEntry(hknpBodyId id, Entry& entry);

    void* m_world;                      // 0x10
    void* m_solverData;                 // 0x18
    void* m_commandWriter;              // 0x20
    void* m_simulationThreadContext;    // 0x28
    uint16_t m_firstFreeElement;        // 0x30
    hkArray<Entry> m_entryPool;         // 0x38
    hkArray<uint16_t> m_bodyToEntryMap; // 0x48
};

// src: PC_PDB_2019 0x1417739d0
void hknpEventDispatcher::freeEntry(hknpBodyId id, Entry& entry)
{
    int entryIndex = (int)(&entry - m_entryPool.begin());
    uint16_t prev = 0xffff;
    uint16_t* head = &m_bodyToEntryMap[id.value()];
    uint16_t cur = *head;
    while (cur != 0xffff)
    {
        if (cur == entryIndex)
            break;
        prev = cur;
        cur = m_entryPool[cur].m_nextEntry;
    }
    if (prev == 0xffff)
        *head = entry.m_nextEntry;
    else
        m_entryPool[prev].m_nextEntry = entry.m_nextEntry;
    entry.m_nextEntry = m_firstFreeElement;
    m_firstFreeElement = (uint16_t)entryIndex;
}
}   // namespace f4m_1417739d0

// @f4 0x141773a90
// hkArrayUtil::destruct<hknpEventDispatcher::Entry>   hkarrayutil.inl:66
namespace f4m_141773aa0 {
void hkSignal_destroy(void* entry);

struct Object_141773aa0 {
    char unk00[0x10];
};

struct Table_141773aa0 {
    uint64_t unk00;
    Object_141773aa0 entries[1];
};

void hkArrayUtil_destruct(Table_141773aa0* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkSignal_destroy(&table->entries[index]);
    }
}
}   // namespace f4m_141773aa0

// @f4 0x141773b50
// hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator>::~hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141773b60 {
// src: PC_PDB_2019 0x141773b60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_member;

		~Entry() { m_member.destroy(); }
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141773b60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141773b60

// @f4 0x141773c10
// hknpEventDispatcher::~hknpEventDispatcher
namespace f4m_141773c20 {
class hkSignal
{
public:
    ~hkSignal() { destroy(); }
    void destroy();

private:
    struct Slot;
    Slot* m_slots;
};

extern const void* const DAT_142c4a7c0[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
class CommandStreamWriter;

class hknpEventDispatcher
{
public:
    void hknpEventDispatcher_dtor();

private:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t m_bodyId;
        hkSignal m_signal;
    };

    const void* const* m_dispatchOperations;
    uint64_t m_commandTypeMask;
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    CommandStreamWriter* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    uint16_t m_firstFreeElement;
    hkArrayBase<Entry> m_entryPool;
    hkArrayBase<uint16_t> m_bodyToEntryMap;
};

// src: PC_PDB_2019 0x141773c20
void hknpEventDispatcher::hknpEventDispatcher_dtor()
{
    m_bodyToEntryMap._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_entryPool._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_dispatchOperations = DAT_142c4a7c0;
}
}   // namespace f4m_141773c20

// @f4 0x141773cf0
// hknpEventDispatcher::Entry::operator delete   hknpeventdispatcher.h:127
namespace f4m_141773d00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpEventDispatcher_Entry_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141773d00

// @f4 0x141773d30
// hknpEventDispatcher::operator delete   hknpeventdispatcher.h:82
namespace f4m_141773d40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpEventDispatcher_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141773d40

// @f4 0x141773da0
// hknpEventDispatcher::Entry::`scalar deleting destructor'
namespace f4m_141773db0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkSignal_destroy(void* arg);

struct Object_141773db0
{
    void* vtable;
};

struct Vtable_141773db0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

struct ThreadState_141773db0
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
    Object_141773db0* allocator;
};

void* hknpEventDispatcher_Entry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkSignal_destroy((uint8_t*)object + 8);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object_141773db0* allocator = ((ThreadState_141773db0*)tls)->allocator;
        Vtable_141773db0* vtable = (Vtable_141773db0*)allocator->vtable;
        vtable->deallocate(allocator, object, 0x10);
    }

    return object;
}
}   // namespace f4m_141773db0

// @f4 0x141773df0
// hknpEventDispatcher::`scalar deleting destructor'
namespace f4m_141773e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpEventDispatcher_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141773e00(hkObj* self, uint32_t flags) {
    hknpEventDispatcher_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141773e00

// @f4 0x141773e50
// hkArrayBase<hknpEventDispatcher::Entry>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141773e60 {
// src: PC_PDB_2019 0x141773e60
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_signal;
	
		~Entry() { m_signal.destroy(); }
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141773e60
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hknpEventDispatcher::Entry>;
}   // namespace f4m_141773e60

// @f4 0x141773ee0
// hkArrayBase<hknpEventDispatcher::Entry>::_expandBy   hkarray.inl:351
namespace f4m_141773ef0 {
class hkMemoryAllocator;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hknpEventDispatcher::Entry* _expandBy(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141773ef0
template <>
hknpEventDispatcher::Entry* hkArrayBase<hknpEventDispatcher::Entry>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace f4m_141773ef0

// @f4 0x141773f70
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::_fire   hksignalslots.hxx:124
namespace f4m_141773f80 {
struct ListNode_141773f80;

struct ListNodeVtbl_141773f80 {
    void* (*unk00)(ListNode_141773f80* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_141773f80* self, void* a, void* b);
};

struct ListNode_141773f80 {
    ListNodeVtbl_141773f80* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_141773f80* node = (ListNode_141773f80*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_141773f80*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_141773f80

// @f4 0x141774040
// hkArrayBase<hknpEventDispatcher::Entry>::_reserve   hkarray.inl:76
namespace f4m_141774050 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141774050 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141774050
template <>
hkResult hkArrayBase<Elem_141774050>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141774050)));
    }
    return hkResult(0);
}
}   // namespace f4m_141774050

// @f4 0x1417740d0
// hkArrayBase<hknpEventDispatcher::Entry>::clear   hkarray.inl:90
namespace f4m_1417740e0 {
// src: PC_PDB_2019 0x0x1417740e0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x1417740e0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem_1417740e0
{
	char m_pad[8];
	hkSignal m_signal;

	~Elem_1417740e0()
	{
		m_signal.destroy();
	}
};

template <typename T>
class hkArrayBase_1417740e0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase_1417740e0<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase_1417740e0<Elem_1417740e0>;
}   // namespace f4m_1417740e0

// @f4 0x141774130
// hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141774140 {
// src: PC_PDB_2019 0x141774140
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

class Elem_141774140
{
public:
	char m_head[8];
	hkSignal m_member;

	~Elem_141774140() { m_member.destroy(); }
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141774140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141774140, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141774140

// @f4 0x1417741c0
// hknpEventDispatcher::exec   hknpeventdispatcher.inl:11
namespace f4m_1417741d0 {
// src: PC_PDB_2019 0x1417741d0
struct hknpEvent {
    unsigned short m_sizePaddedTo16;
    unsigned short m_filterBits;
    unsigned short m_type;
    unsigned short m_pad6;
    unsigned int m_bodyIds[2];
};

struct hkCommand : public hknpEvent {};

struct hknpEventHandlerInput {
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    int m_bodyIndex;
};

template <typename A, typename B>
class hkSignal2 {
public:
    void fire(A a, B b);
    void* m_slots;
};

template <>
void hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>::fire(const hknpEventHandlerInput& a, const hknpEvent& b);

struct hknpEventDispatcher {
    struct Entry {
        unsigned short m_next;
        unsigned short m_eventType;
        unsigned int m_pad4;
        hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> m_signal;
    };

    virtual void exec(const hkCommand& command);

    void* m_pad8;
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    void* m_pad30;
    Entry* m_entries;
    unsigned int m_entriesSize;
    unsigned int m_entriesCap;
    unsigned short* m_bodyHeads;
    unsigned int m_bodyHeadsSize;
};

void hknpEventDispatcher::exec(const hkCommand& command) {
    hknpEventHandlerInput input;
    input.m_a = m_a;
    input.m_b = m_b;
    input.m_c = m_c;
    input.m_d = m_d;
    input.m_bodyIndex = 0;

    unsigned short idx = m_bodyHeads[0];
    while (idx != 0xffff) {
        Entry& e = m_entries[idx];
        if (command.m_type == e.m_eventType) {
            e.m_signal.fire(input, command);
        }
        idx = m_entries[idx].m_next;
    }

    unsigned short type = command.m_type;
    if (type < 10) {
        for (int i = 0; i < 2; ++i) {
            int bodyId = static_cast<int>(command.m_bodyIds[i]);
            if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                input.m_bodyIndex = i;
                unsigned short bidx = m_bodyHeads[bodyId];
                while (bidx != 0xffff) {
                    Entry& e = m_entries[bidx];
                    if (command.m_type == e.m_eventType) {
                        e.m_signal.fire(input, command);
                    }
                    bidx = m_entries[bidx].m_next;
                }
            }
        }
    } else if ((unsigned short)(type - 11) <= 8) {
        int bodyId = static_cast<int>(command.m_bodyIds[0]);
        if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
            input.m_bodyIndex = 0;
            unsigned short bidx = m_bodyHeads[bodyId];
            while (bidx != 0xffff) {
                Entry& e = m_entries[bidx];
                if (command.m_type == e.m_eventType) {
                    e.m_signal.fire(input, command);
                }
                bidx = m_entries[bidx].m_next;
            }
        }
    }
}
}   // namespace f4m_1417741d0

// @f4 0x141774370
// hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_141774380 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hknpEventDispatcher::Entry* expandBy(int n);
};

// src: PC_PDB_2019 0x141774380
template <>
hknpEventDispatcher::Entry* hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::expandBy(int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace f4m_141774380

// @f4 0x141774410
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::fire   hksignalslots.hxx:120
namespace f4m_141774420 {
struct ListNode_141774420;

struct ListNodeVtbl_141774420 {
    void* (*unk00)(ListNode_141774420* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_141774420* self, void* a, void* b);
};

struct ListNode_141774420 {
    ListNodeVtbl_141774420* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_141774420* node = (ListNode_141774420*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_141774420*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_141774420

// @f4 0x1417744e0
// hknpEventDispatcher::flushRemainingEvents   hknpeventdispatcher.inl:71
namespace f4m_1417744f0 {
// src: PC_PDB_2019 (hknpEventDispatcher), 88 bytes
class hknpEventDispatcher {
public:
    virtual void flushRemainingEvents();
};

// The base dispatcher has no queued events of its own.
// src: PC_PDB_2019 0x1417744f0
void hknpEventDispatcher::flushRemainingEvents()
{
}
}   // namespace f4m_1417744f0

// @f4 0x1417744f0
// hkArrayBase<hknpEventDispatcher::Entry>::getCapacity   hkarray.inl:47
namespace f4m_141774500 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141774500

// @f4 0x141774500
// hkArrayBase<hknpEventDispatcher::Entry>::getSize   hkarray.inl:41
namespace f4m_141774510 {
// src: PC_PDB_2019 0x141774510  int hkArrayBase<hknpEventDispatcher::Entry>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_141774510

// @f4 0x141774510
// hknpEvent::isBinaryEvent   hknpevents.h:46
namespace f4m_141774520 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


bool hknpEvent_isBinaryEvent(Object* apArg1)
{
    return (apArg1->m4 < 0xa);
}
}   // namespace f4m_141774520

// @f4 0x141774520
// hknpEvent::isUnaryEvent   hknpevents.h:43
namespace f4m_141774530 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


bool hknpEvent_isUnaryEvent(Object* apArg1)
{
    return (((unsigned short)(apArg1->m4 - 0xb)) <= 8);
}
}   // namespace f4m_141774530

// @f4 0x141774530
// hknpEmptyEvent::printCommand   hknpevents.h:101
namespace f4m_141774540 {
// src: PC_PDB_2019 0x141774540
extern "C" void hknpEmptyEvent_printCommand()
{
}
}   // namespace f4m_141774540

// @f4 0x141774540
// hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141774550 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141774550 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141774550 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141774550
template <>
hkResult hkArray<Elem_141774550, Alloc_141774550>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141774550::get(), this, newCap, static_cast<int>(sizeof(Elem_141774550)));
    }
    return hkResult(0);
}
}   // namespace f4m_141774550
