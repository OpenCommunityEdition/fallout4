#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140b783b0
// ModManager::CloseModManager_ConfirmCallback::operator()   mainmenu_modmanager.cpp:4245
namespace f4m_140b783c0 {
struct MovieObjectInterface;

struct MovieValue {
    MovieObjectInterface* interface;
    uint32_t type;
    void* object;
};

extern MovieValue ModManager_ManagerObj;

bool Value_ObjectInterface_Invoke(MovieObjectInterface* interface, void* object, MovieValue* result,
    const char* name, const MovieValue* args, size_t count, bool displayObject);

struct CloseModManagerConfirmCallback {
    void ModManager_CloseModManager_ConfirmCallback_op_call(uint8_t choice);
};

void CloseModManagerConfirmCallback::ModManager_CloseModManager_ConfirmCallback_op_call(uint8_t choice)
{
    if (choice == 1)
    {
        const bool displayObject = (ModManager_ManagerObj.type & 0x8f) == 10;
        Value_ObjectInterface_Invoke(ModManager_ManagerObj.interface, ModManager_ManagerObj.object, 0,
            "onConfirmCloseManager", 0, 0, displayObject);
    }
}
}   // namespace f4m_140b783c0
