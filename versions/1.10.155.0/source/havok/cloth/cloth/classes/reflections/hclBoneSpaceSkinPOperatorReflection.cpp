#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7e30
// cleanupLoadedObjecthclBoneSpaceSkinPOperator   hclbonespaceskinpoperatorreflection.cpp:78
namespace f4m_141df7e40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7e40

// @f4 0x141df7e70
// hclBoneSpaceSkinPOperator::hclBoneSpaceSkinPOperator   hclbonespaceskinpoperator.h:71
namespace f4m_141df7e80 {
// The default constructor of hclBoneSpaceSkinPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (18).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7e80 {
    NameString_141df7e80() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df7e80   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPOperator : public hclOperator {
public:
    hclBoneSpaceSkinPOperator();
    virtual ~hclBoneSpaceSkinPOperator();
};

hclBoneSpaceSkinPOperator::hclBoneSpaceSkinPOperator()
{
    type = 18;
}
}   // namespace f4m_141df7e80

// @f4 0x141df7ec0
// hclBoneSpaceSkinPOperator::operator delete   hclbonespaceskinpoperator.h:28
namespace f4m_141df7ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct OperatorVtbl
{
    void (*unk00)(void*);
    void (*unk08)(void*);
    void (*Rebind)(void* heap, void* op, uint32_t index);
};

struct ThreadHeap
{
    OperatorVtbl* vtbl;
};

struct ThreadContext
{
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
    ThreadHeap* heap;
};

struct ClothOperator
{
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t binding;
};

// Points an operator at one of the per-thread heap's scratch binding slots.
// src: reasoned name (Havok Cloth hclOperator binding through the thread-local heap)
void hclBoneSpaceSkinPOperator_op_delete(ClothOperator* op, uint64_t arg)
{
    uint16_t binding = op->binding;
    uint32_t index = (binding != 0xFFFF) ? binding : (uint32_t)arg;

    ThreadContext* ctx = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ctx->heap->vtbl->Rebind(ctx->heap, op, index);
}
}   // namespace f4m_141df7ed0

// @f4 0x141df7f10
// hclBoneSpaceSkinPOperator::`scalar deleting destructor'
namespace f4m_141df7f20 {
void hclBoneSpaceSkinPOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinPOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinPOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinPOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df7f20

// @f4 0x142b0b980
// `dynamic initializer for 'hclBoneSpaceSkinPOperatorClass''   hclbonespaceskinpoperatorreflection.cpp:62
namespace f4m_142b0b990 {
extern unsigned char hclBoneSpaceSkinPOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinPOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinPOperatorClass_f, "hclBoneSpaceSkinPOperator", hclBoneSpaceSkinOperatorClass, 176, 0, 0, 0, 0, hclBoneSpaceSkinPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b990

// @f4 0x142b0b9f0
// `dynamic initializer for 'hclBoneSpaceSkinPOperatorTypeInfo''   hclbonespaceskinpoperatorreflection.cpp:104
namespace f4m_142b0ba00 {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclBoneSpaceSkinPOperatorTypeInfo_f;
void finishLoadedObjecthclBoneSpaceSkinPOperator(void* object, int finishing);
void cleanupLoadedObjecthclBoneSpaceSkinPOperator_2(void* object);
const void* getVtablehclBoneSpaceSkinPOperator();

void init_hclBoneSpaceSkinPOperatorTypeInfo()
{
    hclBoneSpaceSkinPOperatorTypeInfo_f.Initialize("hclBoneSpaceSkinPOperator", "!hclBoneSpaceSkinPOperator",
                             finishLoadedObjecthclBoneSpaceSkinPOperator, cleanupLoadedObjecthclBoneSpaceSkinPOperator_2, getVtablehclBoneSpaceSkinPOperator(), 0xb0);
}
}   // namespace f4m_142b0ba00
