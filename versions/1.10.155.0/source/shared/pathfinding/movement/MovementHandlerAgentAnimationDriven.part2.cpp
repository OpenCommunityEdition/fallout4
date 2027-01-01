#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x140282200
// BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140282210 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class IMovementControllerRegisterInterface;
class MovementController;
struct MovementAgent {
    const void* vtable;
    unsigned refCount;
    MovementController* movementController;
};
struct IMovementHandlerAgent {
    const void* vtable;
};
struct MovementHandlerAgent : MovementAgent, IMovementHandlerAgent {};
extern void MovementHandlerAgent_ctor(MovementHandlerAgent*);
extern const void* const DAT_142c68fa8[];
extern const void* const DAT_142c69020[];

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
    struct StateData {
        unsigned flags;
        float vectors[4][3];
        void MovementHandlerAgentAnimationDriven_StateData_ctor();
    };
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned hRefr;
public:
    MovementHandlerAgentAnimationDriven()
    {
        MovementHandlerAgent_ctor(this);
        MovementAgent::vtable = DAT_142c68fa8;
        IMovementHandlerAgent::vtable = DAT_142c69020;
        State.MovementHandlerAgentAnimationDriven_StateData_ctor();
        pRegisterInterface = 0;
        hRefr = 0;
    }
};

template<class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x140282210
MovementAgent* BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>::Create() const
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(MovementHandlerAgentAnimationDriven), 0, false);
    return new (storage) MovementHandlerAgentAnimationDriven;
}
}   // namespace f4m_140282210

// @f4 0x1429be7f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentAnimationDriven''   movementhandleragentanimationdriven.cpp:33
namespace f4m_1429be800 {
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
extern uint32_t DAT_1458e1488;
extern BSFixedString typeString;
extern void* DAT_1458e1478;
extern const void* DAT_142c69088;
extern const void* DAT_142c690c8;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerAgentAnimationDriven();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>.
// src: PC_PDB_2019 0x1429be800
int InitMovementHandlerAgentAnimationDrivenCreator_1429be800() {
    {
        if ((DAT_1458e1488 & 1) == 0) {
            DAT_1458e1488 |= 1;
            new (&typeString) BSFixedString("Animation Driven Handler Agent");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_1458e1478 = const_cast<void*>(static_cast<const void*>(&DAT_142c69088));
        void* creator = &DAT_1458e1478;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_1458e1478 = const_cast<void*>(static_cast<const void*>(&DAT_142c690c8));
        MovementAgent::RegisterSaveType(130, typeString);
    }
    return atexit(destroy_autoRegisterMovementHandlerAgentAnimationDriven);
}
}   // namespace f4m_1429be800
