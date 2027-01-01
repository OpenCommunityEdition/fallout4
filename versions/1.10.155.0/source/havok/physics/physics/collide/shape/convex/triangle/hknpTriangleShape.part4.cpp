#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14151ec20
// hknpTriangleShape::~hknpTriangleShape
namespace f4m_14151ec30 {
void hknpShape_dtor();

void hknpTriangleShape_dtor(void)
{
    hknpShape_dtor();
    return;
}
}   // namespace f4m_14151ec30

// @f4 0x14151ec30
// hknpTriangleShape::operator new   hknptriangleshape.h:55
namespace f4m_14151ec40 {
// src: PC_PDB_2019 0x14151ec40  hknpTriangleShape::operator new
void* hknpTriangleShape_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_14151ec40

// @f4 0x14151ec40
// hknpTriangleShape::operator delete   hknptriangleshape.h:55
namespace f4m_14151ec50 {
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

void hknpTriangleShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14151ec50

// @f4 0x14151ed30
// hknpTriangleShape::getType   hknptriangleshape.h:90
namespace f4m_14151ed40 {
// Fixed result: always reports four.
int hknpTriangleShape_getType()
{
    return 4;
}
}   // namespace f4m_14151ed40
