#include "f4_common.h"
#include <new>

// @f4 0x142b3f4b0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentStorePlannerOutput''   movementhandleragentstoreplanneroutput.cpp:20
namespace f4m_142b3f4c0 {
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
extern uint32_t DAT_146594f68;
extern BSFixedString typeString;
extern void* DAT_146594f58;
extern const void* DAT_143035920;
extern const void* DAT_143035960;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerAgentStorePlannerOutput();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>.
// src: PC_PDB_2019 0x142b3f4c0
int InitMovementHandlerAgentStorePlannerOutputCreator_142b3f4c0() {
    {
        if ((DAT_146594f68 & 1) == 0) {
            DAT_146594f68 |= 1;
            new (&typeString) BSFixedString("Store Planner Output");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_146594f58 = const_cast<void*>(static_cast<const void*>(&DAT_143035920));
        void* creator = &DAT_146594f58;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594f58 = const_cast<void*>(static_cast<const void*>(&DAT_143035960));
        MovementAgent::RegisterSaveType(21, typeString);
    }
    return atexit(destroy_autoRegisterMovementHandlerAgentStorePlannerOutput);
}
}   // namespace f4m_142b3f4c0
