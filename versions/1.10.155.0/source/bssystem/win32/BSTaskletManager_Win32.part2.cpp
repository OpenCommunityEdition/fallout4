#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x141b673a0
// BSTaskletManager::QInstance   bstaskletmanager_win32.cpp:13
namespace f4m_141b673b0 {
extern int DAT_145c05e60;
extern unsigned char Instance_f[];
void BSWin32TaskletManager_ctor(void*, int);
void atexit_f(void (*)());
void QInstance_2_destroy_Instance();

void* BSTaskletManager_QInstance()
{
    if ((DAT_145c05e60 & 1) == 0)
    {
        DAT_145c05e60 = DAT_145c05e60 | 1;
        BSWin32TaskletManager_ctor(Instance_f, 6);
        atexit_f(QInstance_2_destroy_Instance);
    }
    return Instance_f;
}
}   // namespace f4m_141b673b0

// @f4 0x142bfdee0
// `BSTaskletManager::QInstance'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142bfdef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Instance_f;
void BSWin32TaskletManager_dtor(void *object);

void QInstance_2_destroy_Instance() { BSWin32TaskletManager_dtor(&Instance_f); }
}   // namespace f4m_142bfdef0
