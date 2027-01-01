#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14023b030
// Workshop::hknpWorkshopIntersectCollector::~hknpWorkshopIntersectCollector
namespace f4m_14023b040 {
struct Member90
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x88];
	Member90 k90;
};
void BSTObjectArena_dtor(void* apThis);
extern void* DAT_142c4a7c0[];

void Workshop_hknpWorkshopIntersectCollector_dtor(Object* apThis)
{
	BSTObjectArena_dtor(&apThis->k90);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_14023b040

// @f4 0x14023b200
// Workshop::hknpCheckShelterHitsCollector::operator delete   workshop.cpp:6822
namespace f4m_14023b210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Allocator interface; only the block free (slot 2) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread memory router; its heap allocator sits at 0x58.
struct hkMemoryRouter
{
    uint8_t pad00[0x58];
    hkMemoryAllocator* heap;  // 0x58
};

// TLS slot holding the current thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// 0x410-byte block owned by the thread's Havok heap.
struct HavokBlock
{
    uint8_t bytes[0x410];
};

// Returns a block to the current thread's Havok heap.
void Workshop_hknpCheckShelterHitsCollector_op_delete(HavokBlock* block)
{
    if (block)
    {
        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->blockFree(block, sizeof(HavokBlock));
    }
}
}   // namespace f4m_14023b210

