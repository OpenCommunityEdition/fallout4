#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee800
// hkbNullPhysicsInterface::operator new   hkbnullphysicsinterface.h:25
namespace f4m_141dee810 {
// src: PC_PDB_2019 0x141dee810
class hkbNullPhysicsInterface {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbNullPhysicsInterface::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee810

// @f4 0x141dee810
// hkbNullPhysicsInterface::operator delete   hkbnullphysicsinterface.h:25
namespace f4m_141dee820 {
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

void hkbNullPhysicsInterface_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dee820
