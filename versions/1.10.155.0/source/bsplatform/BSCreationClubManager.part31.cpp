#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <functional>

// @f4 0x1425c5350
// BSPlatform::BSCreationClubManager::RefreshPS4EntitlementsAsync   bscreationclubmanager.cpp:694
namespace f4m_1425c5360 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(bool flag);
};

struct Holder
{
    uint8_t unknown000[0x18];
    VirtualObject* object;
};

int64_t BSPlatform_BSCreationClubManager_RefreshPS4EntitlementsAsync(void* context, Holder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    return -1;
}
}   // namespace f4m_1425c5360
