#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141f6c180
// BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier   bslookatcaptureposemodifier.cpp:25
namespace f4m_141f6c190 {
enum hkbNodeType { HKB_NODE_TYPE_BS_LOOK_AT_CAPTURE_POSE = 0x80 };

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody[0x48];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: PC_PDB_2019 0x141f6c190
class BSLookAtCapturePoseModifier : public hkbModifier {
public:
    BSLookAtCapturePoseModifier();
private:
    int m_capturePoseEventId;           // 0x58
    hkBool m_capturePoseOnActivate;     // 0x5c
    hkBool m_capturePose;               // 0x5d
};

BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_LOOK_AT_CAPTURE_POSE), m_capturePoseEventId(-1), m_capturePoseOnActivate(false), m_capturePose(false)
{
}
}   // namespace f4m_141f6c190

// @f4 0x141f6c1c0
// BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier   bslookatcaptureposemodifier.cpp:34
namespace f4m_141f6c1d0 {
// src: PC_PDB_2019 0x141f6c1d0

struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkbNode { void* __ptr64 __pvtbl; };
struct hkbModifier : hkbNode {
    char pad_0x08[0x38];
    struct { char pad[3]; uint8_t m_storage; } m_type;
};
struct __declspec(align(16)) BSLookAtCapturePoseModifier : hkbModifier {
    char pad_0x48[0x50];
    BSLookAtCapturePoseModifier(hkFinishLoadedObjectFlag flag);
};
extern void __fastcall hkbNode_ctor(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char DAT_142ea5698[];

__fastcall BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier(hkFinishLoadedObjectFlag flag) {
    hkbNode_ctor(this, flag);
    __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(DAT_142ea5698));
    if (flag.m_finishing != 0) m_type.m_storage = 0x80;
}
}   // namespace f4m_141f6c1d0

// @f4 0x141f6c260
// BSLookAtCapturePoseModifier::getActiveEvents   bslookatcaptureposemodifier.cpp:75
namespace f4m_141f6c270 {
class BSLookAtCapturePoseModifier;

extern char hkContainerHeapAllocator_s_alloc;  // the bone set

void hkMapBase_insert(void* context, void* set, int64_t bone, int count);

// src: RTTI (slot 21 of BSLookAtCapturePoseModifier's vtable); the function's name is not known. Registers the
// modifier's bone (+0x58, when valid) in the context with hkMapBase_insert.
void BSLookAtCapturePoseModifier_getActiveEvents(BSLookAtCapturePoseModifier* object, void* context)
{
    int bone = *reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x58);
    if (bone >= 0) {
        hkMapBase_insert(context, &hkContainerHeapAllocator_s_alloc, bone, 1);
    }
}
}   // namespace f4m_141f6c270

// @f4 0x141f6c290
// BSLookAtCapturePoseModifier::handleEvent   bslookatcaptureposemodifier.cpp:85
namespace f4m_141f6c2a0 {
class BSLookAtCapturePoseModifier;

extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;  // the "pose captured" flag bits

// src: RTTI (slot 9 of BSLookAtCapturePoseModifier's vtable); the function's name is not known. When the event is the
// one the modifier waits for (+0x58, not -1), marks it captured (+0x5D) and sets the capture bits in the context.
void BSLookAtCapturePoseModifier_handleEvent(BSLookAtCapturePoseModifier* object, char* context, const int* event)
{
    char* bytes = reinterpret_cast<char*>(object);
    int id = *reinterpret_cast<int*>(bytes + 0x58);
    if (id != -1 && id == *event) {
        bytes[0x5D] = 1;
        context[0x40] |= hkbContextConstants_cEventChangedNodeStateFlagC;
    }
}
}   // namespace f4m_141f6c2a0

// @f4 0x141f6ca20
// BSLookAtCapturePoseModifier::`scalar deleting destructor'
namespace f4m_141f6ca30 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLookAtCapturePoseModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLookAtCapturePoseModifier(void* object, uint32_t flags) {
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
}   // namespace f4m_141f6ca30
