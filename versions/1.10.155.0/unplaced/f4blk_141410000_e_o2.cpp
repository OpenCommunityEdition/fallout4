#include "f4_common.h"
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x14141ea10
namespace f4m_14141ea10 {
void FUN_141420460(char*, uint16_t, char*);
void FUN_140089b00(char*, char*);
void FUN_1403f71a0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14141ea10(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        FUN_140089b00(value5, value4);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            FUN_1403f71a0(value8);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    FUN_141420460(value3, value2, arg1);
}
}   // namespace f4m_14141ea10

// 1.10.163: 0x14141ead0
namespace f4m_14141ead0 {
struct Reference14141ead0 {
    char pad000[0x100];
    void* extraList;  // 100
};

// The functor's arguments: a value and a pointer to the object to refresh.
struct Arguments14141ead0 {
    void* value;          // 00
    void** target;        // 08
};

// Store the value in the extra list (with update).
void FUN_1400899e0(void* extraList, void* value, bool update);
// Refresh the object.
void FUN_1403f71a0(void* object);
// Report the missing reference on the VM stack.
void FUN_1414205e0(void* vm, uint16_t stackId, Arguments14141ead0* arguments);

struct Functor14141ead0 {
    Reference14141ead0* reference;  // 00
    void* vm;                       // 08
    uint16_t stackId;               // 10

    void FUN_14141ead0(Arguments14141ead0* arguments);
};

// Apply the value to the reference and refresh the target, or report the missing reference.
void Functor14141ead0::FUN_14141ead0(Arguments14141ead0* arguments)
{
    if (reference != NULL)
    {
        FUN_1400899e0(reference->extraList, arguments->value, true);
        void* object = *arguments->target;
        if (object != NULL)
        {
            FUN_1403f71a0(object);
        }
        return;
    }
    FUN_1414205e0(vm, stackId, arguments);
}
}   // namespace f4m_14141ead0

// 1.10.163: 0x14141eb30
namespace f4m_14141eb30 {
void FUN_141420660(char*, uint16_t, char*);
void FUN_1400983b0(char*, uint32_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14141eb30(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        FUN_1400983b0(value5, 0x20, value4);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            char* value9 = *reinterpret_cast<char**>(value8);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value8))[13](value8, 0x80000000);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    FUN_141420660(value3, value2, arg1);
}
}   // namespace f4m_14141eb30

// 1.10.163: 0x14141eb90
namespace f4m_14141eb90 {
void FUN_1414206e0(char*, uint16_t, char*);
void FUN_1400899e0(char*, char*, uint32_t);
void FUN_1403f71a0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14141eb90(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        FUN_1400899e0(value5, value4, 0);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            FUN_1403f71a0(value8);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    FUN_1414206e0(value3, value2, arg1);
}
}   // namespace f4m_14141eb90
