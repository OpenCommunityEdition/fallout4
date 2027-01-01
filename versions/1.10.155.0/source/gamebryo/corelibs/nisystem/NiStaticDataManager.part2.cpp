#include "f4_common.h"
#include <new>

// @f4 0x141b3f9f0
// NiStaticDataManager::Init   nistaticdatamanager.cpp:37
namespace f4m_141b3fa00 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kNetImmerseContext = 0x3b };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
    MEM_CONTEXT previous;

public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

class NiAllocator;
class NiInitOptions {
    NiAllocator* allocator;
    bool ownsAllocator;

public:
    NiInitOptions();
};

class NiStaticDataManager {
public:
    static void Init(const NiInitOptions* options);
};

typedef void (*InitCallback)();
extern "C" InitCallback NiStaticDataManager_ms_pfnRootInitFunction;
extern "C" InitCallback NiStaticDataManager_ms_apfnInitFunctions[16];
extern "C" unsigned int NiStaticDataManager_ms_uiNumLibraries;
extern "C" bool NiStaticDataManager_ms_bAutoCreatedInitOptions;
extern "C" bool NiStaticDataManager_ms_bInitialized;
extern "C" const NiInitOptions* NiStaticDataManager_ms_pkInitOptions;
extern "C" void NiSystemSDM_Init(); // Initializes the core memory manager and system description.

// src: PC_PDB_2019 0x141b3fa00
void NiStaticDataManager::Init(const NiInitOptions* options)
{
    {
        AutoMemContext context(kNetImmerseContext);
        if (!options && !NiStaticDataManager_ms_pkInitOptions) {
            void* storage = MemoryManager::GetSingleton().Allocate(sizeof(NiInitOptions), 0, false);
            options = storage ? new (storage) NiInitOptions : nullptr;
            NiStaticDataManager_ms_bAutoCreatedInitOptions = true;
        } else {
            if (NiStaticDataManager_ms_pkInitOptions)
                options = NiStaticDataManager_ms_pkInitOptions;
            NiStaticDataManager_ms_bAutoCreatedInitOptions = false;
        }
        NiStaticDataManager_ms_pkInitOptions = options;
        NiSystemSDM_Init();
        if (NiStaticDataManager_ms_pfnRootInitFunction)
            NiStaticDataManager_ms_pfnRootInitFunction();
        for (unsigned int i = 0; i < NiStaticDataManager_ms_uiNumLibraries; ++i)
            NiStaticDataManager_ms_apfnInitFunctions[i]();
    }
    NiStaticDataManager_ms_bInitialized = true;
}
}   // namespace f4m_141b3fa00
