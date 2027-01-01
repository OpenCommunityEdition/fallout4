#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140b60350
// StartMenuBase::UpdateModManager   mainmenu_modmanager.cpp:4685
namespace f4m_140b60360 {
struct Value_140b60360;
void Value_ObjectInterface_ObjectAddRef(void* interface, Value_140b60360* value, void* data) throw();

struct Value_140b60360 {
    bool Managed() const throw() { return (type >> 6) & 1; }
    Value_140b60360(const Value_140b60360& other) throw() : interface(0), type(other.type), data(other.data), auxiliary(other.auxiliary)
    {
        if (Managed()) {
            interface = other.interface;
            Value_ObjectInterface_ObjectAddRef(interface, this, data);
        }
    }
    void* interface;
    uint32_t type;
    void* data;
    void* auxiliary;
};

struct Menu_140b60360 {
    char pad00[0x20];
    Value_140b60360 root;

    void StartMenuBase_UpdateModManager();
};

extern uint32_t DAT_145a67a48;
extern bool ModManager_IsDownloadingEULA;
extern uint64_t DAT_145b5b6d8;
extern float DAT_142c4b194;
extern float DAT_14377fec0;
extern float ModManager_EULATimeStamp;

void ModManager_HandleAsyncCallbackResults() throw();
void ModManager_HandleQueuedActions(Value_140b60360* value) throw();
void ModManager_ReturnToLoginAfterFailure(uint32_t a, uint32_t b) throw();

void Menu_140b60360::StartMenuBase_UpdateModManager()
{
    if ((DAT_145a67a48 & 0x8f) != 10)
        return;
    ModManager_HandleAsyncCallbackResults();
    {
        Value_140b60360 copy(root);
        ModManager_HandleQueuedActions(&copy);
    }
    if (!ModManager_IsDownloadingEULA)
        return;
    float elapsed = (float)DAT_145b5b6d8 * DAT_142c4b194 - ModManager_EULATimeStamp;
    if (elapsed >= DAT_14377fec0) {
        ModManager_IsDownloadingEULA = false;
        ModManager_EULATimeStamp = 0.0f;
        ModManager_ReturnToLoginAfterFailure(12, 0x15);
    }
}
}   // namespace f4m_140b60360
