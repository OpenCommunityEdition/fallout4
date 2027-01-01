#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1400e5580
// ModelLoader::ClearUnusedModels   modelloader.cpp:2419
namespace f4m_1400e5580 {
// src: PC_PDB_2019 0x1400e5580
// Shared/FileIO/ModelLoader.cpp

// The database flags read at 0x360; bit 1 marks the state that keeps the
// delayed-free flag set.
struct ModelDBFlags
{
    uint8_t unk0000[0x360];
    unsigned int unkFlag0 : 1;
    unsigned int bUnused : 1;
};

extern ModelDBFlags* pSaveLoadGame;
extern unsigned char* DAT_1458cd0a0;

namespace BGSCombinedCellGeometryDB
{
    void PurgeCache(bool abMemoryPass);
}

namespace BSStaticTriShapeDB
{
    void FlushReleases(bool abMemoryPass);
}

void ProcessEmbeddedRegion(unsigned char* apData, bool abMemoryPass);

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

class ModelLoader
{
public:
    uint8_t unk0000[0x1308];
    bool bHasDelayedFree;   // 0x1308

    void ClearUnusedModels(bool abMemoryPass);
};

void ModelLoader::ClearUnusedModels(bool abMemoryPass)
{
    BSMemoryContext context(0x10);

    BGSCombinedCellGeometryDB::PurgeCache(abMemoryPass);

    if (!abMemoryPass && pSaveLoadGame != 0)
    {
        bool bUnused = pSaveLoadGame->bUnused;
        if (bUnused)
        {
            bHasDelayedFree = true;
            return;
        }
    }

    ProcessEmbeddedRegion(DAT_1458cd0a0, abMemoryPass);
    BSStaticTriShapeDB::FlushReleases(abMemoryPass);
    bHasDelayedFree = false;
}
}   // namespace f4m_1400e5580
