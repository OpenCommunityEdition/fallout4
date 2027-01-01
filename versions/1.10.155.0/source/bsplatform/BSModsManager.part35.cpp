// @f4 0x142585c10
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)><std::_Bind<1,void,std::_Pmf_wr   functional:673
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>

// src: PC_PDB_2019 0x142585c20
// std::function<void (BSPlatform::BNetResult, unsigned __int64, char const*)>'s constructor from the
// std::_Bind the mods manager hands it: the bound callable is larger than std::function's small-object
// buffer, so it is allocated with the engine's operator new and the object points at it.

extern uint32_t DAT_1438cce00;    // MemoryManager's init fence
extern uint8_t DAT_1438cc980[];   // MemoryManager's buffer

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);                           // MemoryManager::UpdateInitState
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);  // MemoryManager::Allocate

// The engine's operator new: every allocation goes through MemoryManager.
inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* p = MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    if (!p)
        std::_Xbad_alloc();
    return p;
}

namespace BSPlatform {
enum BNetResult { kNetOk = 0 };

class BSModsManager {
public:
    void OnDownloadFinished(BNetResult result, unsigned __int64 id, char const* data, BNetResult* out);
    void SetDownloadCallback(std::function<void (BNetResult, unsigned __int64, char const*)>& callback)
    {
        BNetResult result = kNetOk;
        callback = std::function<void (BNetResult, unsigned __int64, char const*)>(
            std::bind(&BSModsManager::OnDownloadFinished, this, std::placeholders::_1, std::placeholders::_2,
                      std::placeholders::_3, &result));
    }
};
}

// The callback slot the mods manager installs at start-up.
void (BSPlatform::BSModsManager::*g_setDownloadCallback)(
    std::function<void (BSPlatform::BNetResult, unsigned __int64, char const*)>&) =
    &BSPlatform::BSModsManager::SetDownloadCallback;
