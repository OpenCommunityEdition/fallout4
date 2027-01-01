#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142aaf3e0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentStairsHelper''   movementhandleragentstairshelper.cpp:31
namespace f4m_142aaf3f0 {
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
extern uint32_t DAT_145ad3af8;
extern BSFixedString typeString;
extern void* DAT_145ad3ac0;
extern const void* DAT_142d483e8;
extern const void* DAT_142d48428;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerAgentStairsHelper();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>.
// src: PC_PDB_2019 0x142aaf3f0
int InitMovementHandlerAgentStairsHelperCreator_142aaf3f0() {
    {
        if ((DAT_145ad3af8 & 1) == 0) {
            DAT_145ad3af8 |= 1;
            new (&typeString) BSFixedString("Stairs Helper");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_145ad3ac0 = const_cast<void*>(static_cast<const void*>(&DAT_142d483e8));
        void* creator = &DAT_145ad3ac0;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_145ad3ac0 = const_cast<void*>(static_cast<const void*>(&DAT_142d48428));
        MovementAgent::RegisterSaveType(135, typeString);
    }
    return atexit(destroy_autoRegisterMovementHandlerAgentStairsHelper);
}
}   // namespace f4m_142aaf3f0

// @f4 0x142be5450
// `dynamic atexit destructor for 'fMinStairSpeedSC''
namespace f4m_142be5460 {
// src: PC_PDB_2019 0x142aaf550: fMinStairSpeedSC. One definition, two functions: its dynamic initializer 0x142aaf550 and its atexit
// destructor 0x142be5460.
SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);
}   // namespace f4m_142be5460
