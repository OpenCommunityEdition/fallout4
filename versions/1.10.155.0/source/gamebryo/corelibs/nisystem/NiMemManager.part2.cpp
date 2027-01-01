#include "f4_common.h"
#include <new>

// @f4 0x141b3f350
// NiMemManager::_SDMInit   nimemmanager.cpp:30
namespace f4m_141b3f360 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* state);
    friend class NiMemManager;
};

extern char DAT_1438cc980;              // cbuffer: the memory manager storage
extern uint32_t DAT_1438cce00;          // uiinitFence

class NiAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Initialize();
};

class NiInitOptions {
public:
    NiAllocator* GetAllocator() const;
};

class NiMemManager {
public:
    NiMemManager() : m_pkAllocator(0) {}
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void _SDMInit();

    NiAllocator* m_pkAllocator;
};

extern NiMemManager* NiMemManager_ms_pkMemManager;     // NiMemManager_ms_pkMemManager
extern NiInitOptions* NiStaticDataManager_ms_pkInitOptions;    // NiStaticDataManager_ms_pkInitOptions

// src: PC_PDB_2019 0x141b3f360
void NiMemManager::_SDMInit()
{
    NiMemManager_ms_pkMemManager = new NiMemManager;
    NiMemManager_ms_pkMemManager->m_pkAllocator = NiStaticDataManager_ms_pkInitOptions->GetAllocator();
    NiMemManager_ms_pkMemManager->m_pkAllocator->Initialize();
}
}   // namespace f4m_141b3f360
