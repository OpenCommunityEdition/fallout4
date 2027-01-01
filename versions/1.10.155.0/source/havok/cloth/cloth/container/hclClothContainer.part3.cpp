#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f808a0
// hclClothContainer::hclClothContainer   hclclothcontainer.cpp:14
namespace f4m_141f808b0 {
// A small owned handle table used by hclClothContainer: a data pointer, a live
// count, and an index sentinel that marks the empty table.  src: reasoned name
// from the layout (two identical tables at 0x10 and 0x20).
struct hclClothHandleTable {
    void* data;
    uint32_t count;
    uint32_t invalidIndex;

    hclClothHandleTable()
        : data(nullptr), count(0), invalidIndex(0x80000000u)
    {
    }
};

// hclClothContainer: constructor. src: RTTI (vtable ??_7hclClothContainer@@6B@).
class hclClothContainer {
public:
    hclClothContainer();
    virtual void getCloth();

    uint32_t version;                 // 0x08
    hclClothHandleTable clothStates;  // 0x10
    hclClothHandleTable clothData;    // 0x20
};

hclClothContainer::hclClothContainer()
    : version(0xffff0001u)
{
}
}   // namespace f4m_141f808b0

// @f4 0x141f808e0
// hclClothContainer::hclClothContainer   hclclothcontainer.cpp:20
namespace f4m_141f808f0 {
struct DispatchObject141f808f0 { const void* dispatch; };
extern const char DAT_142ea7ea8[];

DispatchObject141f808f0* hclClothContainer_ctor(DispatchObject141f808f0* self)
{
    self->dispatch = DAT_142ea7ea8;
    return self;
}
}   // namespace f4m_141f808f0

// @f4 0x141f80f10
// hclClothContainer::`scalar deleting destructor'
namespace f4m_141f80f20 {
void hclClothContainer_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothContainer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothContainer(void* object, uint32_t flags) {
    hclClothContainer_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f80f20
