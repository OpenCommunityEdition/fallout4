#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418fe870
// hkAllocateChunk<hknpSpaceSplitterData>   hkmemoryrouter.h:320
namespace f4m_1418fe880 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
struct hknpSpaceSplitterData { uint8_t m_data[0x200]; };
template <typename T>
T* hkAllocateChunk(int numberOfObjects, int cl) {
    (void)cl;
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(numberOfObjects * static_cast<int>(sizeof(T))));
}

// src: PC_PDB_2019 0x1418fe880
template hknpSpaceSplitterData* hkAllocateChunk<hknpSpaceSplitterData>(int numberOfObjects, int cl);
}   // namespace f4m_1418fe880

// @f4 0x1418fe930
// hkDeallocateChunk<hknpSpaceSplitterData>   hkmemoryrouter.h:327
namespace f4m_1418fe940 {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadState_1418fe940
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    void* unk28;   
    void* unk30;   
    void* unk38;   
    void* unk40;   
    void* unk48;   
    void* unk50;   
    void* table;   
};

struct Vtable_1418fe940
{
    void* unk00;
    void* unk08;
    void (*handler)(void* table, void* arg, uint32_t size);
};

void hkDeallocateChunk_2(void* arg, uint32_t index)
{
    ThreadState_1418fe940* state = (ThreadState_1418fe940*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    uint32_t size = index << 9;
    Vtable_1418fe940* vtable = *(Vtable_1418fe940**)state->table;
    vtable->handler(state->table, arg, size);
}
}   // namespace f4m_1418fe940
