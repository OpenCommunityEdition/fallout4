#include "bssystem/bstaskletmanager.h"
#include "bssystem/win32/bswin32taskletmanager.h"

BSTaskletManager &BSTaskletManager::QInstance() {
    static BSWin32TaskletManager Instance(6);
    return Instance;
}
