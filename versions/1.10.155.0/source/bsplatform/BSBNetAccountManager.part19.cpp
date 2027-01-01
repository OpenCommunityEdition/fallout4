#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <utility>

// @f4 0x1425b42f0
// BSPlatform::BSBNetAccountManager::LinkPS4Async   bsbnetaccountmanager.cpp:918
namespace f4m_1425b4300 {
struct FunctionStorage
{
    typedef std::_Get_function_impl<void()>::type::_Ptrt Callable;

    uintptr_t inlineStorage[3];
    Callable* implementation;

    ~FunctionStorage()
    {
        Clear();
    }

    void Clear()
    {
        if (implementation)
        {
            implementation->_Delete_this(static_cast<void*>(implementation) != inlineStorage);
            implementation = 0;
        }
    }
};

struct CallbackOwner;

intptr_t BSPlatform_BSBNetAccountManager_LinkPS4Async(CallbackOwner* owner, FunctionStorage* callback)
{
    callback->Clear();
    callback->~FunctionStorage();
    return -1;
}
}   // namespace f4m_1425b4300
