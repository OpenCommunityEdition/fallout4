#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x142637db0
namespace f4m_142637db0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142637db0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142637db0

// 1.10.163: 0x142637f10
namespace f4m_142637f10 {
void FUN_142637f10(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142637f10

// 1.10.163: 0x142637f20
namespace f4m_142637f20 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142637f20(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142637f20

// 1.10.163: 0x142637f30
namespace f4m_142637f30 {
// Address of entry a_index in a run of 72-byte entries that starts 0x20 bytes into the owner.
void* FUN_142637f30(void* a_owner, unsigned __int64 a_index)
{
	return static_cast<char*>(a_owner) + 0x20 + a_index * 72;
}
}   // namespace f4m_142637f30

// 1.10.163: 0x142637f40
namespace f4m_142637f40 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142637f40_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange_142637f40(_142637f40_Item* unused, _142637f40_Item* first, _142637f40_Item* last) {
    for (_142637f40_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142637f40

// 1.10.163: 0x142637fb0
namespace f4m_142637fb0 {
extern "C" void* DAT_1465a34c0;

struct Cls_142637fb0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_142637fb0(Cls_142637fb0* self)
{
    uint8_t* it = self->begin;
    if (it != nullptr) {
        uint8_t* end = self->end;
        while (it != end) {
            if (it != nullptr) {
                void* p = *reinterpret_cast<void**>(it);
                if (p != nullptr) {
                    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
                    *reinterpret_cast<void**>(it) = nullptr;
                    *reinterpret_cast<void**>(it + 8) = nullptr;
                    *reinterpret_cast<void**>(it + 0x10) = nullptr;
                }
            }
            it += 0x48;
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_142637fb0
