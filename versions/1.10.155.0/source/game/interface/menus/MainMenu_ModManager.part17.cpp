#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <functional>
#include <new>
#include <windows.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <vector>
#include <memory>
#include <type_traits>
#include <intrin.h>

// @f4 0x140b60430
// StartMenuBase::UpdateModManager_RenderLock   mainmenu_modmanager.cpp:4714
namespace f4m_140b60440 {
// src: reasoned name

void ModManager_ProcessPendingImageLoads();
void* ModManager_CleanUpTextureData();

void* StartMenuBase_UpdateModManager_RenderLock()
{
    ModManager_ProcessPendingImageLoads();
    return ModManager_CleanUpTextureData();
}
}   // namespace f4m_140b60440

// @f4 0x140b60490
// StartMenuBase::HasModPluginOrderChanged   mainmenu_modmanager.cpp:4732
namespace f4m_140b604a0 {
extern uint8_t ModManager_ChangedPluginOrder;

int StartMenuBase_HasModPluginOrderChanged() { return ModManager_ChangedPluginOrder; }
}   // namespace f4m_140b604a0

// @f4 0x140b65720
// ModManager::onLoginSuccess   mainmenu_modmanager.cpp:1281
namespace f4m_140b65730 {

extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char*);

void ModManager_onLoginSuccess()
{
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
}
}   // namespace f4m_140b65730

// @f4 0x140b65b30
// ModManager::onInitEULAAccepted   mainmenu_modmanager.cpp:1330
namespace f4m_140b65b40 {

extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char*);

void ModManager_onInitEULAAccepted()
{
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
}
}   // namespace f4m_140b65b40

// @f4 0x140b74880
// ModManager::VirtualKeyboardDone   mainmenu_modmanager.cpp:4231
namespace f4m_140b74890 {
extern unsigned int ModManager_QueuedActions;
extern char ModManager_strEnteredText[];
unsigned __int64 BSStringT_Set(void*, unsigned __int64, unsigned int);

void ModManager_VirtualKeyboardDone(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BSStringT_Set(ModManager_strEnteredText, auiArg1, 0);
	unsigned __int64 v0 = r0;
	ModManager_QueuedActions = ModManager_QueuedActions | 8;
}
}   // namespace f4m_140b74890

// @f4 0x140b78410
// ModManager::DeleteLibraryMod_ConfirmCallback::operator()   mainmenu_modmanager.cpp:3775
namespace f4m_140b78420 {
extern "C" {
    extern void ModManager_DoDeleteModFromLibrary(void* rcx);
}

extern "C" void ModManager_DeleteLibraryMod_ConfirmCallback_op_call(void* rcx, uint8_t dl)
{
    if (dl == 1)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        ModManager_DoDeleteModFromLibrary(next_rcx);
    }
}
}   // namespace f4m_140b78420

// @f4 0x140b78420
// ModManager::DeleteMod_ConfirmCallback::operator()   mainmenu_modmanager.cpp:3754
namespace f4m_140b78430 {
extern "C" {
    extern void ModManager_DoDeleteMod(void* rcx);
}

extern "C" void ModManager_DeleteMod_ConfirmCallback_op_call(void* rcx, uint8_t dl)
{
    if (dl == 1)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        ModManager_DoDeleteMod(next_rcx);
    }
}
}   // namespace f4m_140b78430

// @f4 0x140b78450
// ModManager::ReportMod_CategoryCallback::operator()   mainmenu_modmanager.cpp:2023
namespace f4m_140b78460 {
uint64_t ModManager_DoReportMod(uint64_t, uint32_t);

void ModManager_ReportMod_CategoryCallback_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 7)) {
        ModManager_DoReportMod((arg1 + 16), 0);
        return;
    }
    if (!(static_cast<uint8_t>(arg2) == 8)) {
        ModManager_DoReportMod((arg1 + 16), (static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(arg2)))) + 1));
        return;
    }
    return;
}
}   // namespace f4m_140b78460

// @f4 0x140b78970
// ModManager::AsyncModRequest::`scalar deleting destructor'
namespace f4m_140b78980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@ModManager@@)
namespace ModManager {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of ModManager::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::AsyncModRequest* object, unsigned int flags)
{
    object->ModManager::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78980

// @f4 0x140b78a90
// ModManager::CloseModManager_ConfirmCallback::`scalar deleting destructor'
namespace f4m_140b78aa0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUCloseModManager_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~CloseModManager_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::CloseModManager_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::CloseModManager_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::CloseModManager_ConfirmCallback::~CloseModManager_ConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78aa0

// @f4 0x140b78ae0
// ModManager::DeleteAllMods_ConfirmCallback::`scalar deleting destructor'
namespace f4m_140b78af0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUDeleteAllMods_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct DeleteAllMods_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~DeleteAllMods_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::DeleteAllMods_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DeleteAllMods_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::DeleteAllMods_ConfirmCallback::~DeleteAllMods_ConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78af0

// @f4 0x140b78e60
// ModManager::ModsChanged_ConfirmResetCallback::`scalar deleting destructor'
namespace f4m_140b78e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUModsChanged_ConfirmResetCallback@ModManager@@)
namespace ModManager {
    struct ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~ModsChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::ModsChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::ModsChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->ModManager::ModsChanged_ConfirmResetCallback::~ModsChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78e70

// @f4 0x140b79a00
// ModManager::DownloadedTextureData::GetUsage   mainmenu_modmanager.cpp:432
namespace f4m_140b79a10 {
// The 32-bit value the object keeps at +0x18.
struct UnkObject_140b7a1a0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
    int32_t unk14;  // +0x14
    int32_t unk18;  // +0x18
};

int32_t ModManager_DownloadedTextureData_GetUsage(UnkObject_140b7a1a0 *object)
{
    return object->unk18;
}
}   // namespace f4m_140b79a10

// @f4 0x140b79f70
// ModManager::DownloadedTextureData::SetTexture   mainmenu_modmanager.cpp:442
namespace f4m_140b79f80 {
void BSScaleformExternalTexture_SetTexture(void*);
void BSScaleformExternalTexture_QGamebryoTexture(void*);

void ModManager_DownloadedTextureData_SetTexture(void* apArg1)
{
    BSScaleformExternalTexture_SetTexture(apArg1);
    BSScaleformExternalTexture_QGamebryoTexture(apArg1);
}
}   // namespace f4m_140b79f80
