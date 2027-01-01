#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>
#include <xmmintrin.h>

// @f4 0x141f651f0
// BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier   bsdirectatcaptureposemodifier.cpp:25
namespace f4m_141f65200 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned int m58; // +0x58
    uint8_t m5c;
    uint8_t m5c_hi; // +0x5c
};

extern unsigned char DAT_142ea4678[];
void hkbNode_ctor(void*, int);

void* BSDirectAtCapturePoseModifier_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 0x81);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea4678;
    (&apArg1->m58)[0] = 0xffffffff;
    (&apArg1->m5c)[0] = 0x0; apArg1->m5c_hi = 0x0;
    return apArg1;
}
}   // namespace f4m_141f65200

// @f4 0x141f65230
// BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier   bsdirectatcaptureposemodifier.cpp:34
namespace f4m_141f65240 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class BSDirectAtCapturePoseModifier : public hkbNode
{
public:
    BSDirectAtCapturePoseModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141f65240
BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x81;
    }
}
}   // namespace f4m_141f65240

// @f4 0x141f652d0
// BSDirectAtCapturePoseModifier::getActiveEvents   bsdirectatcaptureposemodifier.cpp:75
namespace f4m_141f652e0 {
class BSDirectAtCapturePoseModifier;

extern char hkContainerHeapAllocator_s_alloc;  // the bone set

void hkMapBase_insert(void* context, void* set, int64_t bone, int count);

// src: RTTI (slot 21 of BSDirectAtCapturePoseModifier's vtable); the function's name is not known. Registers the
// modifier's bone (+0x58, when valid) in the context with hkMapBase_insert.
void BSDirectAtCapturePoseModifier_getActiveEvents(BSDirectAtCapturePoseModifier* object, void* context)
{
    int bone = *reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x58);
    if (bone >= 0) {
        hkMapBase_insert(context, &hkContainerHeapAllocator_s_alloc, bone, 1);
    }
}
}   // namespace f4m_141f652e0

// @f4 0x141f65300
// BSDirectAtCapturePoseModifier::handleEvent   bsdirectatcaptureposemodifier.cpp:85
namespace f4m_141f65310 {
class BSDirectAtCapturePoseModifier;

extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;  // the "pose captured" flag bits

// src: RTTI (slot 9 of BSDirectAtCapturePoseModifier's vtable); the function's name is not known. When the event is
// the one the modifier waits for (+0x58, not -1), marks it captured (+0x5D) and sets the capture bits in the context.
void BSDirectAtCapturePoseModifier_handleEvent(BSDirectAtCapturePoseModifier* object, char* context, const int* event)
{
    char* bytes = reinterpret_cast<char*>(object);
    int id = *reinterpret_cast<int*>(bytes + 0x58);
    if (id != -1 && id == *event) {
        bytes[0x5D] = 1;
        context[0x40] |= hkbContextConstants_cEventChangedNodeStateFlagC;
    }
}
}   // namespace f4m_141f65310

// @f4 0x141f657c0
// BSDirectAtCapturePoseModifier::`scalar deleting destructor'
namespace f4m_141f657d0 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSDirectAtCapturePoseModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSDirectAtCapturePoseModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f657d0
