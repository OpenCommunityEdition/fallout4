#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b3a0f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementTweenerArbiter''   movementtweenerarbiter.cpp:73
namespace f4m_142b3a100 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementArbiter {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x318];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_146594760;
extern BSFixedString typeString;
extern void* DAT_146594750;
extern const void* DAT_14302f7e0;
extern const void* DAT_14302f820;
void QClassArbiterType_2_destroy_typeString();
void destroy_autoRegisterMovementTweenerArbiter();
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

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementTweenerArbiter>.
// src: PC_PDB_2019 0x142b3a100
int InitMovementTweenerArbiterCreator_142b3a100() {
    {
        if ((DAT_146594760 & 1) == 0) {
            DAT_146594760 |= 1;
            new (&typeString) BSFixedString("Tweener Arbiter");
            atexit(QClassArbiterType_2_destroy_typeString);
        }
        DAT_146594750 = const_cast<void*>(static_cast<const void*>(&DAT_14302f7e0));
        void* creator = &DAT_146594750;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594750 = const_cast<void*>(static_cast<const void*>(&DAT_14302f820));
        MovementArbiter::RegisterSaveType(4, typeString);
    }
    return atexit(destroy_autoRegisterMovementTweenerArbiter);
}
}   // namespace f4m_142b3a100
