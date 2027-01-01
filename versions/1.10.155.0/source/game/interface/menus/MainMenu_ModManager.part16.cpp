#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140b78400
// ModManager::DeleteAllMods_ConfirmCallback::operator()   mainmenu_modmanager.cpp:3973
namespace f4m_140b78410 {
void ModManager_DoDeleteAllMods(void* a_object);

// Runs ModManager_DoDeleteAllMods on the object only when the event code is 1.
void ModManager_DeleteAllMods_ConfirmCallback_op_call(void* a_object, char a_code)
{
	if (a_code == 1)
		ModManager_DoDeleteAllMods(a_object);
}
}   // namespace f4m_140b78410
