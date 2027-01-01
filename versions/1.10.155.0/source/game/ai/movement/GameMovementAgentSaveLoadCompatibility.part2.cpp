#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1409c2e80
// GameMovementAgentSaveLoadCompatibility::InitSDM   gamemovementagentsaveloadcompatibility.cpp:127
namespace f4m_1409c2e90 {
// src: PC_PDB_2019 0x141b41d40
class BSFixedString {
public:
    BSFixedString(const char* text);

    const char* data;  // src: Interned string pointer used by the hash.
};

class MovementAgent {
public:
    static void RegisterSaveType(unsigned char type, const BSFixedString& name);
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace MovementAgentSaveLoadCompatibility {
void InitSDM();
}

// src: The factory's fixed-capacity scatter table holds 64 key, value and chain entries.
struct MovementAgentCreator {
    const void* vtable;
};

struct MovementAgentFactoryEntry {
    BSFixedString key;
    const MovementAgentCreator* creator;
    MovementAgentFactoryEntry* next;
};

struct MovementAgentFactoryTable {
    MovementAgentFactoryEntry storage[64];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    MovementAgentFactoryEntry* end;
    MovementAgentFactoryEntry* entries;
};

struct MovementAgentFactory {
    const void* vtable;
    MovementAgentFactoryTable creators;
};

struct NoOpPreviousValueFunctor {};

MovementAgentFactory& BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_Rehash(MovementAgentFactoryTable& table);
bool BSTScatterTableKernel_SetAt(MovementAgentFactoryTable& table, MovementAgentFactoryEntry* entries, unsigned int hash,
                   const BSFixedString& name, const MovementAgentCreator* const& creator,
                   NoOpPreviousValueFunctor& previous);

void InitSDM_2_destroy_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper();
void InitSDM_2_destroy_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper();
void QClassAgentType_2_destroy_typeString();
void QClassAgentType_2_destroy_typeString_2();

extern BSFixedString DAT_145a5e380;
extern unsigned int DAT_145a5e388;
extern BSFixedString DAT_145a5e390;
extern unsigned int DAT_145a5e398;
extern MovementAgentCreator autoRegisterMovementPlannerAgentHorseControlsLoadScrapper;
extern unsigned int DAT_145a5e3a8;
extern MovementAgentCreator autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper;
extern const void* const DAT_142d108c8[];
extern const void* const DAT_142d10908[];
extern const void* const DAT_142d10948[];
extern const void* const DAT_142d10988[];

// src: Saves and restores the calling thread's allocation context.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

namespace GameMovementAgentSaveLoadCompatibility {
// src: PC_PDB_2019 0x1409c2e90
void InitSDM()
{
    ScopedMemoryContext memoryContext(76);
    MovementAgentSaveLoadCompatibility::InitSDM();

    if (!(DAT_145a5e3a8 & 1)) {
        DAT_145a5e3a8 |= 1;
        if (!(DAT_145a5e388 & 1)) {
            DAT_145a5e388 |= 1;
            new (&DAT_145a5e380) BSFixedString("Planner Horse Controls");
            atexit(QClassAgentType_2_destroy_typeString);
        }

        autoRegisterMovementPlannerAgentHorseControlsLoadScrapper.vtable = DAT_142d108c8;
        const MovementAgentCreator* creator = &autoRegisterMovementPlannerAgentHorseControlsLoadScrapper;
        MovementAgentFactoryTable& table = BSTSingletonImplicit_QInstance().creators;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(DAT_145a5e380.data), 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt(table, table.entries, hash, DAT_145a5e380, creator, previous)) {
            BSTScatterTableBase_Rehash(table);
        }

        autoRegisterMovementPlannerAgentHorseControlsLoadScrapper.vtable = DAT_142d10908;
        MovementAgent::RegisterSaveType(0x89, DAT_145a5e380);
        atexit(InitSDM_2_destroy_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper);
    }

    if (!(DAT_145a5e3a8 & 2)) {
        DAT_145a5e3a8 |= 2;
        if (!(DAT_145a5e398 & 1)) {
            DAT_145a5e398 |= 1;
            new (&DAT_145a5e390) BSFixedString("Planner Keep Offset");
            atexit(QClassAgentType_2_destroy_typeString_2);
        }

        autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper.vtable = DAT_142d10948;
        const MovementAgentCreator* creator = &autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper;
        MovementAgentFactoryTable& table = BSTSingletonImplicit_QInstance().creators;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(DAT_145a5e390.data), 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt(table, table.entries, hash, DAT_145a5e390, creator, previous)) {
            BSTScatterTableBase_Rehash(table);
        }

        autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper.vtable = DAT_142d10988;
        MovementAgent::RegisterSaveType(0x8a, DAT_145a5e390);
        atexit(InitSDM_2_destroy_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper);
    }

}
}
}   // namespace f4m_1409c2e90
