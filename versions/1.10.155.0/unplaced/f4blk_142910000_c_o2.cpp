#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <process.h>


// 1.10.163: 0x14291c620
namespace f4m_14291c620 {
extern void (*DAT_142c17528)(void);

void FUN_14291c620(void)
{
    DAT_142c17528();
    return;
}
}   // namespace f4m_14291c620

// 1.10.163: 0x14291c6b0
namespace f4m_14291c6b0 {
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long index);

namespace Umbra {

// Thread: a thread and its thread-local storage slots.
class Thread {
public:
    static void freeTls(int index);  // src: modding community (Buffout 4 PDB)
};

// Frees a thread-local storage slot; -1 means none was allocated.
void Thread::freeTls(int index)
{
    if (index != -1) {
        TlsFree(index);
    }
}

}  // namespace Umbra
}   // namespace f4m_14291c6b0

// 1.10.163: 0x14291c930
namespace f4m_14291c930 {
extern "C" void FUN_14291cd20(void* self, uint32_t flags);
extern "C" void* FUN_1428e39d0();
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

struct Cls_14291c930 {
    void* unk00;
    void* unk08;
};

struct Inner_14291c930 {
    uint8_t unk00[0x28];
    void* unk28;
    void* unk30;
};

extern "C" void FUN_14291c930(Cls_14291c930* self)
{
    if (self == nullptr) {
        return;
    }
    Inner_14291c930* inner = static_cast<Inner_14291c930*>(self->unk08);
    if (inner != nullptr) {
        FUN_14291cd20(inner, 0xFFFFFFFFU);
        void* cs = inner->unk30;
        if (cs != nullptr) {
            DeleteCriticalSection(cs);
            void** vtbl = *reinterpret_cast<void***>(inner->unk28);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[2])(inner->unk28, inner->unk30);
        }
        void** vtbl2 = *reinterpret_cast<void***>(self->unk00);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(self->unk00, self->unk08);
    }
    void* mgr = FUN_1428e39d0();
    void** vtbl3 = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[2])(mgr, self);
}
}   // namespace f4m_14291c930

// 1.10.163: 0x14291cb80
namespace f4m_14291cb80 {
class Task_14291cbe0 {
public:
    virtual void Unk00();
    virtual int Run(void* argument);  // slot 1
};
struct Job_14291cbe0 {
    char pad00[8];
    int32_t result;          // 08
    char pad0c[4];
    Task_14291cbe0* task;    // 10
    void* argument;          // 18
    int32_t state;           // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// Runs the job's task (slot 1) with its argument, marking it running (1) and then done (2) under its lock.
int FUN_14291cb80(Job_14291cbe0* job)
{
    EnterCriticalSection(job->lock);
    job->state = 1;
    LeaveCriticalSection(job->lock);
    job->result = job->task->Run(job->argument);
    EnterCriticalSection(job->lock);
    job->state = 2;
    LeaveCriticalSection(job->lock);
    return 0;
}
}   // namespace f4m_14291cb80

// 1.10.163: 0x14291ce00
namespace f4m_14291ce00 {
extern const uint32_t DAT_1430a1620[256];

// CRC-32 of the buffer.
uint32_t FUN_14291ce00(const void* buffer, size_t length) {
    const uint8_t* data = static_cast<const uint8_t*>(buffer);
    uint32_t crc = 0xffffffff;
    while (length--) {
        crc = DAT_1430a1620[(static_cast<uint64_t>(*data++) ^ crc) & 0xff] ^ (crc >> 8);
    }
    return ~crc;
}
}   // namespace f4m_14291ce00

// 1.10.163: 0x14291ce50
namespace f4m_14291ce50 {
extern const unsigned int DAT_1430a1620[256];

namespace Umbra
{
// src: PDB 1.10.155 0x14291ce50 (Umbra::crc32Hash)
unsigned int crc32Hash(const unsigned int* data, size_t size)
{
    unsigned int crc = 0xffffffff;
    for (; size; size -= 4)
    {
        unsigned int word = *data++;
        for (int i = 0; i < 4; i++)
        {
            crc = DAT_1430a1620[(crc ^ word) & 0xff] ^ (crc >> 8);
            word >>= 8;
        }
    }
    return ~crc;
}
}
}   // namespace f4m_14291ce50

// 1.10.163: 0x14291cfa0
namespace f4m_14291cfa0 {
// Builds the final padded block(s) of a 64-byte-block hash: the trailing bytes, a 0x80 marker, zero fill and the
// message length in bits as a big-endian 64-bit value. Returns the number of 64-byte blocks written.
size_t FUN_14291cfa0(const uint8_t* data, size_t length, uint8_t* out)
{
    size_t remaining = length & 0x3f;
    size_t extraBlock = remaining + 9 > 0x40;
    size_t blocks = extraBlock + 1;
    size_t padding = blocks * 0x40 - remaining - 9;
    const uint8_t* tail = data + (length & ~static_cast<size_t>(0x3f));
    while (remaining)
    {
        *out++ = *tail++;
        --remaining;
    }
    *out++ = 0x80;
    for (size_t i = 0; i < padding; ++i)
        *out++ = 0;
    uint64_t bits = length * 8;
    *out++ = static_cast<uint8_t>(bits >> 56);
    *out++ = static_cast<uint8_t>(bits >> 48);
    *out++ = static_cast<uint8_t>(bits >> 40);
    *out++ = static_cast<uint8_t>(bits >> 32);
    *out++ = static_cast<uint8_t>(bits >> 24);
    *out++ = static_cast<uint8_t>(bits >> 16);
    *out++ = static_cast<uint8_t>(bits >> 8);
    *out = static_cast<uint8_t>(bits);
    return blocks;
}
}   // namespace f4m_14291cfa0
