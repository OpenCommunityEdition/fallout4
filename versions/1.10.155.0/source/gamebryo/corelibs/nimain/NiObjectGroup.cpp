#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bc9a00
// NiObjectGroup::NiObjectGroup   niobjectgroup.cpp:22
namespace f4m_141bc9a10 {
extern "C" void* NiMalloc(uint32_t size);

struct FUN_141bc9a10_Struct {
    uint32_t unk00;
    uint32_t pad04;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

extern "C" FUN_141bc9a10_Struct* NiObjectGroup_ctor(FUN_141bc9a10_Struct* self, uint32_t size)
{
    self->unk00 = size;
    if (size != 0) {
        self->unk08 = NiMalloc(size);
    } else {
        self->unk08 = nullptr;
    }
    void* data = self->unk08;
    self->unk18 = 0;
    self->unk10 = data;
    return self;
}
}   // namespace f4m_141bc9a10

// @f4 0x141bc9a50
// NiObjectGroup::~NiObjectGroup   niobjectgroup.cpp:35
namespace f4m_141bc9a60 {
class PinnedArrayAllocator;
void NiFree(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void NiObjectGroup_dtor();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::NiObjectGroup_dtor()
{
    NiFree(allocator);
}
}   // namespace f4m_141bc9a60
