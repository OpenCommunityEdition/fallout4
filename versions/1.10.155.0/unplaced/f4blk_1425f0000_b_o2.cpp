#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>


// 1.10.163: 0x1425fb470
namespace f4m_1425fb470 {
void FUN_1425ab7e0(void* __restrict apArg1) throw();
void FUN_1425fb470(void* apArg1)
{
    if (*(void**)((char*)apArg1 + 0x1c7f0) != nullptr)
        return;

    auto t2 = (char*)apArg1;
    apArg1 = t2 + 0x1c7d8;
    *(void**)((char*)apArg1 + 24) = nullptr;
    auto t3 = (char*)apArg1;
    t3[0x20] = 0;
    auto t1 = (char*)apArg1;
    *(void**)((char*)apArg1 + 8) = (*(void**)(t1));
    FUN_1425ab7e0(apArg1);
}
}   // namespace f4m_1425fb470

// 1.10.163: 0x1425fb4a0
namespace f4m_1425fb4a0 {
struct Obj {
    char m_pad_0x0[0x15d8];
    void* m_value;
};

void FUN_1425fb4a0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1425fb4a0

// 1.10.163: 0x1425fb4b0
namespace f4m_1425fb4b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1aac8];
    unsigned char m1aac8; // +0x1aac8
};

void FUN_1425ed960(void*);

void FUN_1425fb4b0(Object* apArg1)
{
    FUN_1425ed960(&apArg1->m1aac8);
}
}   // namespace f4m_1425fb4b0

// 1.10.163: 0x1425fb4c0
namespace f4m_1425fb4c0 {
void FUN_1425f5610();

void FUN_1425fb4c0(void)
{
    FUN_1425f5610();
    return;
}
}   // namespace f4m_1425fb4c0

// 1.10.163: 0x1425fb630
namespace f4m_1425fb630 {
struct State_1425fb630 { unsigned char unknown[0x910]; unsigned active; };
struct Owner_1425fb630 { unsigned char unknown[0x1a950]; State_1425fb630 state; };
void FUN_1426427e0(State_1425fb630*);

void FUN_1425fb630(Owner_1425fb630* self)
{
    self->state.active = 1;
    FUN_1426427e0(&self->state);
}
}   // namespace f4m_1425fb630

// 1.10.163: 0x1425fb910
namespace f4m_1425fb910 {
// Same code as 0x140185cb0 (matched). Original name unknown.

struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1425fb910(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_1425fb910

// 1.10.163: 0x1425fb960
namespace f4m_1425fb960 {
extern void (*DAT_1466a3998)(void* memory);   // the library's free function

struct CompressorBuffer
{
    void* memory;
    uint64_t size;
};

// Frees the memory of one of the compressor's buffers (run for each entry when the array goes out of scope).
void FUN_1425fb960(CompressorBuffer* buffer)
{
    if (buffer->memory)
        DAT_1466a3998(buffer->memory);
}
}   // namespace f4m_1425fb960

// 1.10.163: 0x1425fbac0
namespace f4m_1425fbac0 {
struct HandlePair
{
    unsigned __int64 m_uiHandle;
    unsigned __int64 m_uiContext;
};
extern HandlePair DAT_1466a3990;
extern unsigned char DAT_1466a3988;
void FUN_1425fbac0(void)
{
    HandlePair kZero;
    kZero.m_uiHandle = 0;
    kZero.m_uiContext = 0;
    DAT_1466a3990 = kZero;
    DAT_1466a3988 = (unsigned char)kZero.m_uiHandle;
}
}   // namespace f4m_1425fbac0

// 1.10.163: 0x1425fbae0
namespace f4m_1425fbae0 {
// Answers the block's secondary link.
void* FUN_1425fbae0(void** block)
{
    return block[1];
}
}   // namespace f4m_1425fbae0

// 1.10.163: 0x1425fbaf0
namespace f4m_1425fbaf0 {
// mov eax, dword ptr [rip -> DAT_1466a39a0]. // src: reasoned name

extern "C" { extern int DAT_1466a39a0; }

int FUN_1425fbaf0(void)
{
    return DAT_1466a39a0;
}
}   // namespace f4m_1425fbaf0
