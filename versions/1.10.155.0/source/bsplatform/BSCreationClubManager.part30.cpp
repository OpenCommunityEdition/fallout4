#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "MemoryManager.h"
#include <functional>
#include <chrono>
#include <new>
#include "BSTArray.h"

// @f4 0x1425c7b10
// BSPlatform::BSCreationClubManager::UpdateCreation   bscreationclubmanager.cpp:1791
namespace f4m_1425c7b20 {
extern unsigned char DAT_143048d78[];

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
__int64 BSPlatform_BSCreationClubManager_UpdateCreationAsync(__int64, __int64, __int64);
void BSPlatform_BSBethesdaPlatform_FlushRequest(__int64, __int64);

int BSPlatform_BSCreationClubManager_UpdateCreation(__int64 a0, __int64 a1)
{
    __int64 lframe[4];
    __int64 parent;
    __int64 acct;
    __int64 request;
    int eresult;

    try
    {
        eresult = 4;
        parent = *(__int64*)a0;
        if (parent != 0)
        {
            if (*(unsigned char*)(parent + 0xa) != 0)
            {
                acct = *(__int64*)(a0 + 8);
                if (acct != 0)
                {
                    if (BSPlatform_BSBNetAccountManager_IsLoggedIn((const void*)acct, true))
                    {
                        lframe[0] = (__int64)DAT_143048d78;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = BSPlatform_BSCreationClubManager_UpdateCreationAsync(a0, a1, (__int64)&lframe[0]);
                        if (request != -1)
                        {
                            BSPlatform_BSBethesdaPlatform_FlushRequest(*(__int64*)a0, request);
                            return eresult;
                        }
                        return 2;
                    }
                }
            }
        }
        return 7;
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace f4m_1425c7b20
