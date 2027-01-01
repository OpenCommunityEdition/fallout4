#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <new>

// @f4 0x141f28480
// hkcdPlanarGeometryPlanesCollection::operator delete   hkcdplanargeometryplanescollection.h:25
namespace f4m_141f28490 {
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

void hkcdPlanarGeometryPlanesCollection_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f28490
