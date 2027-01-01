#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6870
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::operator=   functional:679
namespace f4m_1425e6880 {
extern "C" void std_Func_class_Resetm(void* self, void* other);

struct Cls_1425e6880 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls_1425e6880* std_function_op_assign(Cls_1425e6880* self, Cls_1425e6880* other)
{
    if (self != other) {
        void* p = self->ptr18;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool flag = (p != self);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
            self->ptr18 = nullptr;
        }
        std_Func_class_Resetm(self, other);
    }
    return self;
}
}   // namespace f4m_1425e6880

// @f4 0x1425e68c0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::operator=   functional:679
namespace f4m_1425e68d0 {
extern "C" void std_Func_class_Resetm_2(void* self, void* other);

struct Cls_1425e6880 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls_1425e6880* std_function_op_assign_2(Cls_1425e6880* self, Cls_1425e6880* other)
{
    if (self != other) {
        void* p = self->ptr18;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool flag = (p != self);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
            self->ptr18 = nullptr;
        }
        std_Func_class_Resetm_2(self, other);
    }
    return self;
}
}   // namespace f4m_1425e68d0
