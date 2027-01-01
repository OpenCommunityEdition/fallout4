#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141dfdbe0
// cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:78
namespace f4m_141dfdbf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfdbf0

// @f4 0x141dfdc80
// hclObjectSpaceMeshMeshDeformPNTBOperator::hclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperator.h:65
namespace f4m_141dfdc90 {
// The default constructor of hclObjectSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (33).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfdc90 {
    NameString_141dfdc90() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfdc90   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

hclObjectSpaceMeshMeshDeformPNTBOperator::hclObjectSpaceMeshMeshDeformPNTBOperator()
{
    type = 33;
}
}   // namespace f4m_141dfdc90

// @f4 0x141dfddb0
// hclObjectSpaceMeshMeshDeformPNTBOperator::operator delete   hclobjectspacemeshmeshdeformpntboperator.h:21
namespace f4m_141dfddc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct Block;

// Per-thread handler of blocks.
class BlockHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Handle(Block* block, uint32_t tag);
};

// Thread-local context: handler at 0x58.
struct ThreadContext
{
    uint8_t unk00[0x58];
    BlockHandler* handler;  // 0x58
};

// A block with an optional 16-bit tag at 0x0a (0xffff = none).
struct Block
{
    uint8_t unk00[0x0a];
    uint16_t tag;  // 0x0a
};

// Passes the block to this thread's handler, using its own tag when it has one.
void hclObjectSpaceMeshMeshDeformPNTBOperator_op_delete(Block* block, uint64_t tag)
{
    if (block->tag != 0xffff)
        tag = block->tag;
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->handler->Handle(block, static_cast<uint32_t>(tag));
}
}   // namespace f4m_141dfddc0

// @f4 0x141dfde00
// hclObjectSpaceMeshMeshDeformPNTBOperator::`scalar deleting destructor'
namespace f4m_141dfde10 {
void hclObjectSpaceMeshMeshDeformPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    hclObjectSpaceMeshMeshDeformPNTBOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 200 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfde10

// @f4 0x142b0cec0
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTBOperatorClass''   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:62
namespace f4m_142b0ced0 {
extern const char hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNTBOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNTBOperatorClass_f, "hclObjectSpaceMeshMeshDeformPNTBOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0ced0

// @f4 0x142b0cf30
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo''   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:104
namespace f4m_142b0cf40 {
extern const char* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_f;
extern const char* DAT_1465721a8;
extern void* DAT_1465721b0;
extern void* DAT_1465721b8;
extern void* DAT_1465721c0;
extern unsigned __int64 DAT_1465721c8;
void* getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void* apObject);
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f(void* apObject);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pType = getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_f = "hclObjectSpaceMeshMeshDeformPNTBOperator";
	DAT_1465721a8 = "!hclObjectSpaceMeshMeshDeformPNTBOperator";
	DAT_1465721b0 = finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator;
	DAT_1465721b8 = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f;
	DAT_1465721c0 = pType;
	DAT_1465721c8 = 0xc8;
}
}   // namespace f4m_142b0cf40
