#include "f4_common.h"
#include <memory>
#include <new>


// 1.10.163: 0x142624830
namespace f4m_142624830 {
extern "C" void* DAT_1465a34c0;

struct Cls_142621780 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void FUN_142624830(Cls_142621780* self, Cls_142621780* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace f4m_142624830

// 1.10.163: 0x1426248e0
namespace f4m_1426248e0 {
// A buffer of three pointers: start, end and capacity.
struct Buffer {
    void* begin;
    void* end;
    void* limit;
};

// Something that owns two buffers.
struct Owner {
    Buffer first;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Buffer second;
};

// Releases memory obtained from the engine's allocator.
extern void (*DAT_1465a34c0)(void* memory);

// Frees both buffers of the owner (the second one first) and clears their pointers.
void FUN_1426248e0(void* unused, Owner* owner)
{
    if (owner) {
        if (owner->second.begin) {
            DAT_1465a34c0(owner->second.begin);
            owner->second.begin = 0;
            owner->second.end = 0;
            owner->second.limit = 0;
        }
        if (owner->first.begin) {
            DAT_1465a34c0(owner->first.begin);
            owner->first.begin = 0;
            owner->first.end = 0;
            owner->first.limit = 0;
        }
    }
}
}   // namespace f4m_1426248e0
