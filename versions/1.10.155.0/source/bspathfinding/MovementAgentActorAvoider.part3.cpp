#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x142543bf0
// MovementAgentActorAvoider::~MovementAgentActorAvoider   movementagentactoravoider.cpp:175
namespace f4m_142543c00 {
// MovementAgentActorAvoider_dtor: 240 bytes.
// Real name (PC_PDB_2019): MovementAgentActorAvoider::~MovementAgentActorAvoider
// Declaration: virtual MovementAgentActorAvoider::~MovementAgentActorAvoider()
// Decorated: ??1MovementAgentActorAvoider@@UEAA@XZ
// Original source file: BSPathfinding/MovementAgentActorAvoider.cpp
// Tag it: // src: PC_PDB_2019 0x142543c00   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142543c00` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// IPipelineStageInterface destructors (two folded copies, not bound yet).
void IMovementInterface_dtor(void* object);
void IPipelineStageInterface_dtor(void* object);

extern char IMovementQueryActorAvoidance_TypeString[];   // agent registration key

// src: PC_PDB_2019 (BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>)
class AvoidActorInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~AvoidActorInfoArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 (BSPathingRequest, BSIntrusiveRefCounted at +08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>)
class BSPathingRequestPtr
{
public:
    ~BSPathingRequestPtr()
    {
        BSPathingRequest* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    BSPathingRequest* pObject;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterAgent0();
    virtual void RegisterAgent1();
    virtual void RegisterAgent2();
    virtual void UnregisterAgent(const void* apKey);   // slot 4
};

// src: PC_PDB_2019 (MovementAgent)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pUnk08;
    void* pUnk10;
};

// src: RTTI (IMovementPlannerAgent)
class __declspec(novtable) IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent() { IPipelineStageInterface_dtor(this); }
};

// src: RTTI (IMovementPathManagerAgent)
class __declspec(novtable) IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent() { IPipelineStageInterface_dtor(this); }
};

// src: RTTI (IMovementQueryActorAvoidance)
class IMovementQueryActorAvoidance
{
public:
    virtual ~IMovementQueryActorAvoidance() { IMovementInterface_dtor(this); }
};

// src: PC_PDB_2019 (MovementAgentActorAvoider)
class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    virtual ~MovementAgentActorAvoider();

    unsigned int MyID;                                          // 30
    IMovementControllerRegisterInterface* pRegisterInterface;   // 38
    BSPathingRequestPtr spRequest;                              // 40
    AvoidActorInfoArray AvoidActorsA;                           // 48
    int Priority;                                               // 60
    int eState;                                                 // 68
};

// src: PC_PDB_2019 0x142543c00
MovementAgentActorAvoider::~MovementAgentActorAvoider()
{
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterAgent(IMovementQueryActorAvoidance_TypeString);
        pRegisterInterface = 0;
    }
}
}   // namespace f4m_142543c00

// @f4 0x142b3d880
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementAgentActorAvoider''   movementagentactoravoider.cpp:64
namespace f4m_142b3d890 {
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
extern uint32_t DAT_146594d58;
extern BSFixedString TypeString;
extern void* DAT_146594d40;
extern const void* DAT_1430344b8;
extern const void* DAT_1430344f8;
void QClassAgentType_2_destroy_TypeString();
void destroy_autoRegisterMovementAgentActorAvoider();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>.
// src: PC_PDB_2019 0x142b3d890
int InitMovementAgentActorAvoiderCreator_142b3d890() {
    {
        if ((DAT_146594d58 & 1) == 0) {
            DAT_146594d58 |= 1;
            new (&TypeString) BSFixedString("Actor Avoider");
            atexit(QClassAgentType_2_destroy_TypeString);
        }
        DAT_146594d40 = const_cast<void*>(static_cast<const void*>(&DAT_1430344b8));
        void* creator = &DAT_146594d40;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, TypeString, creator);
        DAT_146594d40 = const_cast<void*>(static_cast<const void*>(&DAT_1430344f8));
        MovementAgent::RegisterSaveType(11, TypeString);
    }
    return atexit(destroy_autoRegisterMovementAgentActorAvoider);
}
}   // namespace f4m_142b3d890

// @f4 0x142c036b0
// `dynamic atexit destructor for 'fAvoidNodeCostSC''
namespace f4m_142c036c0 {
// src: PC_PDB_2019 0x142b3da10: fAvoidNodeCostSC. One definition, two functions: its dynamic initializer 0x142b3da10 and its atexit
// destructor 0x142c036c0.
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);
}   // namespace f4m_142c036c0
