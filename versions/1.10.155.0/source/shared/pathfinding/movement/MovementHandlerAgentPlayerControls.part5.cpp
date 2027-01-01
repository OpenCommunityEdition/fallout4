#include "f4_common.h"
#include <new>

// @f4 0x1429bed40
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentPlayerControls''   movementhandleragentplayercontrols.cpp:99
namespace f4m_1429bed50 {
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
extern uint32_t DAT_1458e1b38;
extern BSFixedString typeString;
extern void* DAT_1458e1b28;
extern const void* DAT_142c695d8;
extern const void* DAT_142c69618;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerAgentPlayerControls();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>.
// src: PC_PDB_2019 0x1429bed50
int InitMovementHandlerAgentPlayerControlsCreator_1429bed50() {
    {
        if ((DAT_1458e1b38 & 1) == 0) {
            DAT_1458e1b38 |= 1;
            new (&typeString) BSFixedString("Player Controls");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_1458e1b28 = const_cast<void*>(static_cast<const void*>(&DAT_142c695d8));
        void* creator = &DAT_1458e1b28;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_1458e1b28 = const_cast<void*>(static_cast<const void*>(&DAT_142c69618));
        MovementAgent::RegisterSaveType(128, typeString);
    }
    return atexit(destroy_autoRegisterMovementHandlerAgentPlayerControls);
}
}   // namespace f4m_1429bed50
