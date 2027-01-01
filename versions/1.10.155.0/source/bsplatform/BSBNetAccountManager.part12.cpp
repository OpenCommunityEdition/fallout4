#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>

// @f4 0x1425b2800
// BSPlatform::BSBNetAccountManager::Initialize   bsbnetaccountmanager.cpp:62
namespace f4m_1425b2810 {
struct Holder
{
    uint8_t unknown000[8];
    uint32_t value;
    uint8_t unknown00c[4];
    void* pointer;
    void (*release)(void*);
};

void BSPlatform_BSBNetAccountManager_Initialize(Holder* holder, uint32_t value)
{
    uint32_t* valueField = &holder->value;
    *valueField = value;
    void (*release)(void*) = holder->release;
    if (release != NULL)
    {
        release(holder->pointer);
        holder->pointer = NULL;
        return;
    }
    holder->pointer = NULL;
}
}   // namespace f4m_1425b2810

// @f4 0x1425b2840
// BSPlatform::BSBNetAccountManager::Shutdown   bsbnetaccountmanager.cpp:71
namespace f4m_1425b2850 {
struct CallbackHolder_1425b2850 {
    uint64_t unk00;                 
    uint32_t unk08;                 
    uint32_t unk0C;                 
    void* context;                  
    void (*callback)(void*);        
};

void BSPlatform_BSBNetAccountManager_Shutdown(CallbackHolder_1425b2850* holder)
{
    uint32_t* flagSlot = &holder->unk08;
    *flagSlot = 0;
    CallbackHolder_1425b2850* self = holder;
    void (*callback)(void*) = self->callback;
    if (callback)
    {
        callback(self->context);
    }
    self->context = 0;
}
}   // namespace f4m_1425b2850
