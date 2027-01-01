#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05f50
// hknpDisableCollisionFilter::operator new   hknpdisablecollisionfilter.h:22
namespace f4m_141e05f60 {
// src: PC_PDB_2019 0x141e05f60
class hknpDisableCollisionFilter {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpDisableCollisionFilter::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e05f60

// @f4 0x141e05f60
// hknpDisableCollisionFilter::operator delete   hknpdisablecollisionfilter.h:22
namespace f4m_141e05f70 {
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

void hknpDisableCollisionFilter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e05f70
