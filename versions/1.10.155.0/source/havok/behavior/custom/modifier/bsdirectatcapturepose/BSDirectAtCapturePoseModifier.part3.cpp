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

// @f4 0x141f65270
// BSDirectAtCapturePoseModifier::cloneNode   bsdirectatcaptureposemodifier.cpp:57
namespace f4m_141f65280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDirectAtCapturePoseModifier_ctor_2(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f65280(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x60);
    return mem ? BSDirectAtCapturePoseModifier_ctor_2(mem, arg) : 0;
}
}   // namespace f4m_141f65280

// @f4 0x141f652c0
// BSDirectAtCapturePoseModifier::activate   bsdirectatcaptureposemodifier.cpp:66
namespace f4m_141f652d0 {
// src: RTTI
// BSDirectAtCapturePoseModifier, virtual function slot 7.
// Layout: vtable pointer at 0x00, state bytes at 0x5C/0x5D.

class BSDirectAtCapturePoseModifier
{
public:
    virtual int BSDirectAtCapturePoseModifier_activate();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    unsigned char unk5C;
    unsigned char unk5D;
};

static_assert(offsetof(BSDirectAtCapturePoseModifier, unk5C) == 0x5C, "");
static_assert(offsetof(BSDirectAtCapturePoseModifier, unk5D) == 0x5D, "");

// Reads one byte of state and copies it to the adjacent byte, returning the value.
int BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier_activate()
{
    int result = unk5C;
    unk5D = result;
    return result;
}
}   // namespace f4m_141f652d0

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

// @f4 0x141f656d0
// BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier   bsdirectatcaptureposemodifier.cpp:48
namespace f4m_141f656e0 {
// src: RTTI (BSDirectAtCapturePoseModifier vftable at 0x142ea4678); copy
// constructor of the Havok behavior modifier.

extern "C" char DAT_142def588[];  // ??_7hkbModifier@@6B@
extern "C" char DAT_142ea4678[];  // ??_7BSDirectAtCapturePoseModifier@@6B@

// Base node copy constructor.
extern "C" void hkbNode_ctor_2(void* self, const void* other);

struct hkbNode
{
    uint8_t m_auData[0x50];

    hkbNode(const hkbNode& other)
    {
        hkbNode_ctor_2(this, &other);
    }
};

struct __declspec(align(8)) hkbModifier : hkbNode
{
    uint8_t m_bFlag50;      // 0x50
    uint8_t m_auPadding[7]; // 0x51..0x57

    hkbModifier(const hkbModifier& other)
        : hkbNode(other)
    {
        *(char**)this = DAT_142def588;
        m_bFlag50 = other.m_bFlag50;
    }
};

struct BSDirectAtCapturePoseModifier : hkbModifier
{
    int32_t m_iValue58;  // 0x58
    uint8_t m_bFlag5c;   // 0x5c
    uint8_t m_bFlag5d;   // 0x5d

    BSDirectAtCapturePoseModifier(const BSDirectAtCapturePoseModifier& other);
};

BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier(
    const BSDirectAtCapturePoseModifier& other)
    : hkbModifier(other)
{
    *(char**)this = DAT_142ea4678;
    m_iValue58 = other.m_iValue58;
    m_bFlag5c = other.m_bFlag5c;
    m_bFlag5d = other.m_bFlag5d;
}
}   // namespace f4m_141f656e0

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
