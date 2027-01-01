#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def5a0
// hkbTestIdSelector::~hkbTestIdSelector
namespace f4m_141def5b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkbTestIdSelector_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141def5b0

// @f4 0x141def5e0
// hkbTestIdSelector::operator delete   hkbtestidselector.h:19
namespace f4m_141def5f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbTestIdSelector_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141def5f0

// @f4 0x141def6c0
// hkbTestIdSelector::selectCustomId   hkbtestidselector.h:36
namespace f4m_141def6d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbTestIdSelector_selectCustomId();
};

int BGSActionData::hkbTestIdSelector_selectCustomId() {
    return 0;
}
}   // namespace f4m_141def6d0
