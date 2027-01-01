#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142aaefd0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentSprintActionTrigger''   movementhandleragentsprintactiontrigger.cpp:35
namespace f4m_142aaefe0 {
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
extern uint32_t DAT_145ad3a98;
extern BSFixedString typeString;
extern void* DAT_145ad3a60;
extern const void* DAT_142d48170;
extern const void* DAT_142d481b0;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerAgentSprintActionTrigger();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>.
// src: PC_PDB_2019 0x142aaefe0
int InitMovementHandlerAgentSprintActionTriggerCreator_142aaefe0() {
    {
        if ((DAT_145ad3a98 & 1) == 0) {
            DAT_145ad3a98 |= 1;
            new (&typeString) BSFixedString("Sprint Action Trigger");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_145ad3a60 = const_cast<void*>(static_cast<const void*>(&DAT_142d48170));
        void* creator = &DAT_145ad3a60;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_145ad3a60 = const_cast<void*>(static_cast<const void*>(&DAT_142d481b0));
        MovementAgent::RegisterSaveType(134, typeString);
    }
    return atexit(destroy_autoRegisterMovementHandlerAgentSprintActionTrigger);
}
}   // namespace f4m_142aaefe0

// @f4 0x142be52e0
// `dynamic atexit destructor for 'fSprintAccelerationMultSC''
namespace f4m_142be52f0 {
// src: PC_PDB_2019 0x142aaf180: fSprintAccelerationMultSC. One definition, two functions: its dynamic initializer 0x142aaf180 and its atexit
// destructor 0x142be52f0.
SettingT<INISettingCollection> fSprintAccelerationMultSC("fSprintAccelerationMult:Pathfinding", 10.0f);
}   // namespace f4m_142be52f0

// @f4 0x142be5320
// `dynamic atexit destructor for 'fSprintAngleToPathThresholdSC''
namespace f4m_142be5330 {
// src: PC_PDB_2019 0x142aaf1f0: fSprintAngleToPathThresholdSC. One definition, two functions: its dynamic initializer 0x142aaf1f0 and its atexit
// destructor 0x142be5330.
SettingT<INISettingCollection> fSprintAngleToPathThresholdSC("fSprintAngleToPathThreshold:Pathfinding", 5.0f);
}   // namespace f4m_142be5330

// @f4 0x142be5360
// `dynamic atexit destructor for 'fSprintDistToPathThresholdRadiusMultSC''
namespace f4m_142be5370 {
// src: PC_PDB_2019 0x142aaf260: fSprintDistToPathThresholdRadiusMultSC. One definition, two functions: its dynamic initializer 0x142aaf260 and its atexit
// destructor 0x142be5370.
SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC("fSprintDistToPathThresholdRadiusMult:Pathfinding", 0.5f);
}   // namespace f4m_142be5370
