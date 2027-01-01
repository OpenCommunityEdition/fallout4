#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <new>

// @f4 0x140f3bd40
// MovementPlannerAgentDirectControl::MovementPlannerAgentDirectControl   movementplanneragentdirectcontrol.cpp:37
namespace f4m_140f3bd50 {
class BSReadWriteLock {
public:
    BSReadWriteLock();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

    void* unk08;
    void* unk10;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {
public:
    MovementPlannerAgent();
};

class IMovementQueryState {
public:
    virtual ~IMovementQueryState();
    virtual bool CanIgnoreFaceTarget() const = 0;
};

class IMovementControllerRegisterInterface;

extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3 NiPoint3_INFINITY_POINT3;

struct __declspec(align(16)) MovementVector {
    MovementVector() : eType(0)
    {
        Vector.x = NiPoint3_ZERO.x;
        Vector.y = NiPoint3_ZERO.y;
        Vector.z = NiPoint3_ZERO.z;
    }

    NiPoint3 Vector;
    float unk0C;
    uint32_t eType;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
};

struct BSPathingFaceTarget {
    BSPathingFaceTarget() : eType(0)
    {
        // Q14: the reference stands in for NiPoint3's copy constructor, which the shared header does not declare yet.
        NiPoint3& point = Point;
        point.x = NiPoint3_INFINITY_POINT3.x;
        point.y = NiPoint3_INFINITY_POINT3.y;
        point.z = NiPoint3_INFINITY_POINT3.z;
        fAngle = 0.0f;
        unk14 = FLT_MAX;
        unk18 = FLT_MAX;
    }

    uint32_t eType;
    NiPoint3 Point;
    float fAngle;
    float unk14;
    float unk18;
    uint32_t unk1C;
};

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState {
public:
    MovementPlannerAgentDirectControl();
    virtual ~MovementPlannerAgentDirectControl();
    virtual bool CanIgnoreFaceTarget() const;

    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    MovementVector TargetVector;
    BSPathingFaceTarget Target;
};

// src: PC_PDB_2019 0x140f3bd50
MovementPlannerAgentDirectControl::MovementPlannerAgentDirectControl()
    : pRegisterInterface(0)
{
}
}   // namespace f4m_140f3bd50

// @f4 0x142aaf6f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementPlannerAgentDirectControl''   movementplanneragentdirectcontrol.cpp:29
namespace f4m_142aaf700 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_145ad3b38;
extern BSFixedString typeString;
extern void* DAT_145ad3b28;
extern const void* DAT_142d486b8;
extern const void* DAT_142d486f8;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementPlannerAgentDirectControl();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>.
// src: PC_PDB_2019 0x142aaf700
int InitMovementPlannerAgentDirectControlCreator_142aaf700() {
    {
        if ((DAT_145ad3b38 & 1) == 0) {
            DAT_145ad3b38 |= 1;
            new (&typeString) BSFixedString("Planner Direct Control");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_145ad3b28 = const_cast<void*>(static_cast<const void*>(&DAT_142d486b8));
        void* creator = &DAT_145ad3b28;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_145ad3b28 = const_cast<void*>(static_cast<const void*>(&DAT_142d486f8));
        MovementAgent::RegisterSaveType(136, typeString);
    }
    return atexit(destroy_autoRegisterMovementPlannerAgentDirectControl);
}
}   // namespace f4m_142aaf700
