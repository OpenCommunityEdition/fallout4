#include "f4_common.h"
#include <new>
#include <vector>
#include <type_traits>


// 1.10.163: 0x14268b180
namespace f4m_14268b180 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void FUN_14268b180(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_14268b180

// 1.10.163: 0x14268b1e0
namespace f4m_14268b1e0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void FUN_14268b1e0(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_14268b1e0
