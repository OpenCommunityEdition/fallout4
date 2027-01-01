#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b3a370
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementTweenerAgentFixedDelta''   movementtweeneragentfixeddelta.cpp:41
namespace f4m_142b3a380 {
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
extern uint32_t DAT_1465947b0;
extern BSFixedString typeString;
extern void* DAT_146594790;
extern const void* DAT_14302f9b8;
extern const void* DAT_14302f9f8;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementTweenerAgentFixedDelta();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>.
// src: PC_PDB_2019 0x142b3a380
int InitMovementTweenerAgentFixedDeltaCreator_142b3a380() {
    {
        if ((DAT_1465947b0 & 1) == 0) {
            DAT_1465947b0 |= 1;
            new (&typeString) BSFixedString("Fixed Delta");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_146594790 = const_cast<void*>(static_cast<const void*>(&DAT_14302f9b8));
        void* creator = &DAT_146594790;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594790 = const_cast<void*>(static_cast<const void*>(&DAT_14302f9f8));
        MovementAgent::RegisterSaveType(19, typeString);
    }
    return atexit(destroy_autoRegisterMovementTweenerAgentFixedDelta);
}
}   // namespace f4m_142b3a380

// @f4 0x142c02660
// `dynamic atexit destructor for 'fTweenerAnimDurationOffsetS''
namespace f4m_142c02670 {
// src: PC_PDB_2019 0x142b3a500: fTweenerAnimDurationOffsetS. One definition, two functions: its dynamic initializer 0x142b3a500 and its atexit
// destructor 0x142c02670.
SettingT<INISettingCollection> fTweenerAnimDurationOffsetS("fTweenerAnimDurationOffset:Pathfinding", 0.1f);
}   // namespace f4m_142c02670
