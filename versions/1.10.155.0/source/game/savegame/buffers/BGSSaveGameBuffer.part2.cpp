#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140d0a100
// BGSSaveGameBuffer::ExpandBuffer   bgssavegamebuffer.cpp:302
namespace f4m_140d0a110 {
// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS;

// MemoryManager's singleton storage and its init fence (data_names: cbuffer, uiinitFence).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// The save/load manager; only the flag read here is used.
struct SaveLoadState_140d0a110
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
    bool unk3C;
};
extern SaveLoadState_140d0a110* pSaveLoadManager;

class BGSSaveLoadBuffer
{
public:
    void AllocateBuffer(unsigned int auiSize);

    char* pBuffer;  // 00
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void ExpandBuffer(unsigned int auiMinSize);

    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14
};

enum MEM_CONTEXT
{
    MC_SAVELOAD_140d0a110 = 0x58
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

inline MemoryManager& GetMemoryManager_140d0a110()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x140d0a110
void BGSSaveGameBuffer::ExpandBuffer(unsigned int auiMinSize)
{
    if (auiMinSize > iBufferSize)
    {
        AutoMemContext context(MC_SAVELOAD_140d0a110, true, 0, 0);

        unsigned int uiOldSize = iBufferSize;
        BGSSaveLoadBuffer kOldBuffer = Buffer;
        if (uiOldSize < auiMinSize)
        {
            unsigned int uiNewSize = uiOldSize;
            do
            {
                unsigned int uiGrowth;
                if (uiNewSize > 0x4000)
                    uiGrowth = 0x4000;
                else
                    uiGrowth = (uiNewSize < 0x400) ? 0x400 : uiNewSize;
                uiNewSize += uiGrowth;
            } while (uiNewSize < auiMinSize);
            iBufferSize = uiNewSize;
        }

        if (!pSaveLoadManager->unk3C)
        {
            Buffer.AllocateBuffer(iBufferSize);
            if (kOldBuffer.pBuffer)
                memcpy(Buffer.pBuffer, kOldBuffer.pBuffer, uiOldSize);
            GetMemoryManager_140d0a110().Deallocate(kOldBuffer.pBuffer, false);
        }
    }
}
}   // namespace f4m_140d0a110
