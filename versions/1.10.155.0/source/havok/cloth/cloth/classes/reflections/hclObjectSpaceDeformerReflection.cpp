#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e08c40
// cleanupLoadedObjecthclObjectSpaceDeformerFourBlendEntryBlock   hclobjectspacedeformerreflection.cpp:89
namespace f4m_141e08c50 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerFourBlendEntryBlock_f() {
}
}   // namespace f4m_141e08c50

// @f4 0x141e08c50
// cleanupLoadedObjecthclObjectSpaceDeformerThreeBlendEntryBlock   hclobjectspacedeformerreflection.cpp:136
namespace f4m_141e08c60 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerThreeBlendEntryBlock_f() {
}
}   // namespace f4m_141e08c60

// @f4 0x141e08c60
// cleanupLoadedObjecthclObjectSpaceDeformerTwoBlendEntryBlock   hclobjectspacedeformerreflection.cpp:183
namespace f4m_141e08c70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerTwoBlendEntryBlock_f() {
}
}   // namespace f4m_141e08c70

// @f4 0x141e08c70
// cleanupLoadedObjecthclObjectSpaceDeformerOneBlendEntryBlock   hclobjectspacedeformerreflection.cpp:229
namespace f4m_141e08c80 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerOneBlendEntryBlock_f() {
}
}   // namespace f4m_141e08c80

// @f4 0x141e08c80
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockP   hclobjectspacedeformerreflection.cpp:275
namespace f4m_141e08c90 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockP_f() {
}
}   // namespace f4m_141e08c90

// @f4 0x141e08c90
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPN   hclobjectspacedeformerreflection.cpp:322
namespace f4m_141e08ca0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPN_f() {
}
}   // namespace f4m_141e08ca0

// @f4 0x141e08ca0
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNT   hclobjectspacedeformerreflection.cpp:370
namespace f4m_141e08cb0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNT_f() {
}
}   // namespace f4m_141e08cb0

// @f4 0x141e08cb0
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNTB   hclobjectspacedeformerreflection.cpp:419
namespace f4m_141e08cc0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNTB_f() {
}
}   // namespace f4m_141e08cc0

// @f4 0x141e08cc0
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedP   hclobjectspacedeformerreflection.cpp:465
namespace f4m_141e08cd0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedP_f() {
}
}   // namespace f4m_141e08cd0

// @f4 0x141e08cd0
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPN   hclobjectspacedeformerreflection.cpp:512
namespace f4m_141e08ce0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPN_f() {
}
}   // namespace f4m_141e08ce0

// @f4 0x141e08ce0
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNT   hclobjectspacedeformerreflection.cpp:560
namespace f4m_141e08cf0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNT_f() {
}
}   // namespace f4m_141e08cf0

// @f4 0x141e08cf0
// cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNTB   hclobjectspacedeformerreflection.cpp:609
namespace f4m_141e08d00 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNTB_f() {
}
}   // namespace f4m_141e08d00

// @f4 0x141e08d00
// finishLoadedObjecthclObjectSpaceDeformer   hclobjectspacedeformerreflection.cpp:663
namespace f4m_141e08d10 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclObjectSpaceDeformer_f() {
}
}   // namespace f4m_141e08d10

// @f4 0x141e08d10
// cleanupLoadedObjecthclObjectSpaceDeformer   hclobjectspacedeformerreflection.cpp:669
namespace f4m_141e08d20 {
void hclObjectSpaceDeformer_dtor();

void cleanupLoadedObjecthclObjectSpaceDeformer_f(void)
{
    hclObjectSpaceDeformer_dtor();
    return;
}
}   // namespace f4m_141e08d20

// @f4 0x141e08d20
// hclObjectSpaceDeformer::operator new   hclobjectspacedeformer.h:27
namespace f4m_141e08d30 {
// src: PC_PDB_2019 0x141e08d30
class hclObjectSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclObjectSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e08d30

// @f4 0x141e08d30
// hclObjectSpaceDeformer::operator delete   hclobjectspacedeformer.h:27
namespace f4m_141e08d40 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask_141e08d40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_141e08d40
{
    uint8_t unk00[0x58];
    DeferredTask_141e08d40* unk58;
};

void hclObjectSpaceDeformer_op_delete(DeferredTask_141e08d40* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext_141e08d40* context = (ThreadContext_141e08d40*)tls;
    DeferredTask_141e08d40* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_141e08d40*, DeferredTask_141e08d40*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_141e08d40

// @f4 0x141e08d70
// hclObjectSpaceDeformer::`scalar deleting destructor'
namespace f4m_141e08d80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclObjectSpaceDeformer_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e08d80(void* self, uint32_t flags) {
    hclObjectSpaceDeformer_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_141e08d80

// @f4 0x142b123c0
// `dynamic initializer for 'hclObjectSpaceDeformerClass''   hclobjectspacedeformerreflection.cpp:653
namespace f4m_142b123d0 {
extern unsigned char hclObjectSpaceDeformerEnums[];
extern unsigned char hclObjectSpaceDeformerClass_Members[];
extern unsigned char hclObjectSpaceDeformerClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerClass()
{
    hkClass_ctor(hclObjectSpaceDeformerClass_f, "hclObjectSpaceDeformer", 0, 88, 0, 0, hclObjectSpaceDeformerEnums, 1, hclObjectSpaceDeformerClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b123d0

// @f4 0x142b12430
// `dynamic initializer for 'hclObjectSpaceDeformerFourBlendEntryBlockClass''   hclobjectspacedeformerreflection.cpp:79
namespace f4m_142b12440 {
extern unsigned char hclObjectSpaceDeformer_FourBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerFourBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerFourBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerFourBlendEntryBlockClass_f, "hclObjectSpaceDeformerFourBlendEntryBlock", 0, 224, 0, 0, 0, 0, hclObjectSpaceDeformer_FourBlendEntryBlockClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12440

// @f4 0x142b12490
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockPClass''   hclobjectspacedeformerreflection.cpp:265
namespace f4m_142b124a0 {
extern unsigned char hclObjectSpaceDeformer_LocalBlockPClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPClass_f, "hclObjectSpaceDeformerLocalBlockP", 0, 128, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b124a0

// @f4 0x142b124f0
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockPNClass''   hclobjectspacedeformerreflection.cpp:312
namespace f4m_142b12500 {
extern unsigned char hclObjectSpaceDeformer_LocalBlockPNClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPNClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPNClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPNClass_f, "hclObjectSpaceDeformerLocalBlockPN", 0, 256, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPNClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b12500

// @f4 0x142b12550
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockPNTBClass''   hclobjectspacedeformerreflection.cpp:409
namespace f4m_142b12560 {
extern unsigned char hclObjectSpaceDeformer_LocalBlockPNTBClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPNTBClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPNTBClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPNTBClass_f, "hclObjectSpaceDeformerLocalBlockPNTB", 0, 512, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPNTBClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12560

// @f4 0x142b125b0
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockPNTClass''   hclobjectspacedeformerreflection.cpp:360
namespace f4m_142b125c0 {
extern unsigned char hclObjectSpaceDeformer_LocalBlockPNTClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPNTClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPNTClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPNTClass_f, "hclObjectSpaceDeformerLocalBlockPNT", 0, 384, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPNTClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b125c0

// @f4 0x142b12610
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockUnpackedPClass''   hclobjectspacedeformerreflection.cpp:455
namespace f4m_142b12620 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hclObjectSpaceDeformerLocalBlockUnpackedPClass_f;
extern const hkClassMember hclObjectSpaceDeformer_LocalBlockUnpackedPClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPClass() {
    hkClass_ctor(&hclObjectSpaceDeformerLocalBlockUnpackedPClass_f, "hclObjectSpaceDeformerLocalBlockUnpackedP",
        0, 0x100, 0, 0, 0, 0, &hclObjectSpaceDeformer_LocalBlockUnpackedPClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b12620

// @f4 0x142b12670
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockUnpackedPNClass''   hclobjectspacedeformerreflection.cpp:502
namespace f4m_142b12680 {
extern unsigned char hclObjectSpaceDeformer_LocalBlockUnpackedPNClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockUnpackedPNClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPNClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockUnpackedPNClass_f, "hclObjectSpaceDeformerLocalBlockUnpackedPN", 0, 512, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockUnpackedPNClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b12680

// @f4 0x142b126d0
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass''   hclobjectspacedeformerreflection.cpp:599
namespace f4m_142b126e0 {
extern unsigned char hclObjectSpaceDeformer_LocalBlockUnpackedPNTBClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass_f, "hclObjectSpaceDeformerLocalBlockUnpackedPNTB", 0, 1024, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockUnpackedPNTBClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b126e0

// @f4 0x142b12730
// `dynamic initializer for 'hclObjectSpaceDeformerLocalBlockUnpackedPNTClass''   hclobjectspacedeformerreflection.cpp:550
namespace f4m_142b12740 {
extern unsigned char hclObjectSpaceDeformer_LocalBlockUnpackedPNTClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockUnpackedPNTClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPNTClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockUnpackedPNTClass_f, "hclObjectSpaceDeformerLocalBlockUnpackedPNT", 0, 768, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockUnpackedPNTClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12740

// @f4 0x142b12790
// `dynamic initializer for 'hclObjectSpaceDeformerOneBlendEntryBlockClass''   hclobjectspacedeformerreflection.cpp:219
namespace f4m_142b127a0 {
extern unsigned char hclObjectSpaceDeformer_OneBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerOneBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerOneBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerOneBlendEntryBlockClass_f, "hclObjectSpaceDeformerOneBlendEntryBlock", 0, 64, 0, 0, 0, 0, hclObjectSpaceDeformer_OneBlendEntryBlockClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b127a0

// @f4 0x142b127f0
// `dynamic initializer for 'hclObjectSpaceDeformerThreeBlendEntryBlockClass''   hclobjectspacedeformerreflection.cpp:126
namespace f4m_142b12800 {
extern unsigned char hclObjectSpaceDeformer_ThreeBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerThreeBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerThreeBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerThreeBlendEntryBlockClass_f, "hclObjectSpaceDeformerThreeBlendEntryBlock", 0, 176, 0, 0, 0, 0, hclObjectSpaceDeformer_ThreeBlendEntryBlockClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12800

// @f4 0x142b12850
// `dynamic initializer for 'hclObjectSpaceDeformerTwoBlendEntryBlockClass''   hclobjectspacedeformerreflection.cpp:173
namespace f4m_142b12860 {
extern unsigned char hclObjectSpaceDeformer_TwoBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerTwoBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerTwoBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerTwoBlendEntryBlockClass_f, "hclObjectSpaceDeformerTwoBlendEntryBlock", 0, 128, 0, 0, 0, 0, hclObjectSpaceDeformer_TwoBlendEntryBlockClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12860
