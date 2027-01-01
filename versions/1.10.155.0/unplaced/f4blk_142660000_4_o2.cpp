#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <string.h>


// 1.10.163: 0x1426649e0
namespace f4m_1426649e0 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

static inline void ReleaseBuffer(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}

struct Object
{
    ArrayBuffer firstBuffer;
    uint8_t unknown018[0x30];
    ArrayBuffer secondBuffer;
};

void FUN_1426649e0(void* context, Object* object)
{
    if (object != NULL)
    {
        ReleaseBuffer(&object->secondBuffer);
        ReleaseBuffer(&object->firstBuffer);
    }
}
}   // namespace f4m_1426649e0

// 1.10.163: 0x142664a40
namespace f4m_142664a40 {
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

extern "C" void FUN_142664a40(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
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
}   // namespace f4m_142664a40

// 1.10.163: 0x142664e20
namespace f4m_142664e20 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_142664e20(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_142664e20
