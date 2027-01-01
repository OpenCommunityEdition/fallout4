#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06150
// cleanupLoadedObjecthclBoneSpaceDeformerFourBlendEntryBlock   hclbonespacedeformerreflection.cpp:89
namespace f4m_141e06160 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerFourBlendEntryBlock_f() {
}
}   // namespace f4m_141e06160

// @f4 0x141e06160
// cleanupLoadedObjecthclBoneSpaceDeformerThreeBlendEntryBlock   hclbonespacedeformerreflection.cpp:136
namespace f4m_141e06170 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerThreeBlendEntryBlock_f() {
}
}   // namespace f4m_141e06170

// @f4 0x141e06170
// cleanupLoadedObjecthclBoneSpaceDeformerTwoBlendEntryBlock   hclbonespacedeformerreflection.cpp:182
namespace f4m_141e06180 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerTwoBlendEntryBlock_f() {
}
}   // namespace f4m_141e06180

// @f4 0x141e06180
// cleanupLoadedObjecthclBoneSpaceDeformerOneBlendEntryBlock   hclbonespacedeformerreflection.cpp:228
namespace f4m_141e06190 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerOneBlendEntryBlock_f() {
}
}   // namespace f4m_141e06190

// @f4 0x141e06190
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockP   hclbonespacedeformerreflection.cpp:274
namespace f4m_141e061a0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockP_f() {
}
}   // namespace f4m_141e061a0

// @f4 0x141e061a0
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPN   hclbonespacedeformerreflection.cpp:321
namespace f4m_141e061b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPN_f() {
}
}   // namespace f4m_141e061b0

// @f4 0x141e061b0
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNT   hclbonespacedeformerreflection.cpp:369
namespace f4m_141e061c0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNT_f() {
}
}   // namespace f4m_141e061c0

// @f4 0x141e061c0
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNTB   hclbonespacedeformerreflection.cpp:418
namespace f4m_141e061d0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNTB_f() {
}
}   // namespace f4m_141e061d0

// @f4 0x141e061d0
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedP   hclbonespacedeformerreflection.cpp:464
namespace f4m_141e061e0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedP_f() {
}
}   // namespace f4m_141e061e0

// @f4 0x141e061e0
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPN   hclbonespacedeformerreflection.cpp:511
namespace f4m_141e061f0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPN_f() {
}
}   // namespace f4m_141e061f0

// @f4 0x141e061f0
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNT   hclbonespacedeformerreflection.cpp:559
namespace f4m_141e06200 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNT_f() {
}
}   // namespace f4m_141e06200

// @f4 0x141e06200
// cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNTB   hclbonespacedeformerreflection.cpp:608
namespace f4m_141e06210 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNTB_f() {
}
}   // namespace f4m_141e06210

// @f4 0x141e06210
// finishLoadedObjecthclBoneSpaceDeformer   hclbonespacedeformerreflection.cpp:662
namespace f4m_141e06220 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBoneSpaceDeformer_f() {
}
}   // namespace f4m_141e06220

// @f4 0x141e06220
// cleanupLoadedObjecthclBoneSpaceDeformer   hclbonespacedeformerreflection.cpp:668
namespace f4m_141e06230 {
void hclBoneSpaceDeformer_dtor();

void cleanupLoadedObjecthclBoneSpaceDeformer_f(void)
{
    hclBoneSpaceDeformer_dtor();
    return;
}
}   // namespace f4m_141e06230

// @f4 0x141e06230
// hclBoneSpaceDeformer::operator new   hclbonespacedeformer.h:28
namespace f4m_141e06240 {
// src: PC_PDB_2019 0x141e06240
class hclBoneSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBoneSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06240

// @f4 0x141e06240
// hclBoneSpaceDeformer::operator delete   hclbonespacedeformer.h:28
namespace f4m_141e06250 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask_141e06250
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_141e06250
{
    uint8_t unk00[0x58];
    DeferredTask_141e06250* unk58;
};

void hclBoneSpaceDeformer_op_delete(DeferredTask_141e06250* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext_141e06250* context = (ThreadContext_141e06250*)tls;
    DeferredTask_141e06250* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_141e06250*, DeferredTask_141e06250*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_141e06250

// @f4 0x141e06280
// hclBoneSpaceDeformer::`scalar deleting destructor'
namespace f4m_141e06290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclBoneSpaceDeformer_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e06290(void* self, uint32_t flags) {
    hclBoneSpaceDeformer_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_141e06290

// @f4 0x142b10820
// `dynamic initializer for 'hclBoneSpaceDeformerClass''   hclbonespacedeformerreflection.cpp:652
namespace f4m_142b10830 {
extern unsigned char hclBoneSpaceDeformerEnums[];
extern unsigned char hclBoneSpaceDeformerClass_Members[];
extern unsigned char hclBoneSpaceDeformerClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerClass()
{
    hkClass_ctor(hclBoneSpaceDeformerClass_f, "hclBoneSpaceDeformer", 0, 88, 0, 0, hclBoneSpaceDeformerEnums, 1, hclBoneSpaceDeformerClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b10830

// @f4 0x142b10890
// `dynamic initializer for 'hclBoneSpaceDeformerFourBlendEntryBlockClass''   hclbonespacedeformerreflection.cpp:79
namespace f4m_142b108a0 {
extern unsigned char hclBoneSpaceDeformer_FourBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerFourBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceDeformerFourBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerFourBlendEntryBlockClass_f, "hclBoneSpaceDeformerFourBlendEntryBlock", 0, 48, 0, 0, 0, 0, hclBoneSpaceDeformer_FourBlendEntryBlockClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b108a0

// @f4 0x142b10900
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockPClass''   hclbonespacedeformerreflection.cpp:264
namespace f4m_142b10910 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hclBoneSpaceDeformerLocalBlockPClass_f;
extern const hkClassMember hclBoneSpaceDeformer_LocalBlockPClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hclBoneSpaceDeformerLocalBlockPClass()
{
    hkClass_ctor(&hclBoneSpaceDeformerLocalBlockPClass_f, "hclBoneSpaceDeformerLocalBlockP",
        0, 0x100, 0, 0, 0, 0, &hclBoneSpaceDeformer_LocalBlockPClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10910

// @f4 0x142b10960
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockPNClass''   hclbonespacedeformerreflection.cpp:311
namespace f4m_142b10970 {
// Static initializer of the Havok class description for hclBoneSpaceDeformer::LocalBlockPN (0x180 bytes, two
// members, no parent).

struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

struct hkClass
{
	// The hkClass constructor (by placeholder until hkClass arrives).
	void hkClass_ctor(const char* a_className, const hkClass* a_parentClass, int32_t a_objectSizeInBytes,
	                   const hkClass** a_implementedInterfaces, int32_t a_numImplementedInterfaces,
	                   const hkClassEnum* a_declaredEnums, int32_t a_numDeclaredEnums,
	                   const hkClassMember* a_declaredMembers, int32_t a_numDeclaredMembers, const void* a_defaults,
	                   const hkCustomAttributes* a_attributes, uint32_t a_flags, uint32_t a_describedVersion);

	uint64_t unk00;  // 00
};

extern hkClass hclBoneSpaceDeformerLocalBlockPNClass_f;
extern const hkClassMember hclBoneSpaceDeformer_LocalBlockPNClass_Members[2];   // declared members

void init_hclBoneSpaceDeformerLocalBlockPNClass()
{
	hclBoneSpaceDeformerLocalBlockPNClass_f.hkClass_ctor("hclBoneSpaceDeformerLocalBlockPN", 0, 0x180, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockPNClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10970

// @f4 0x142b109c0
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockPNTBClass''   hclbonespacedeformerreflection.cpp:408
namespace f4m_142b109d0 {
extern unsigned char hclBoneSpaceDeformer_LocalBlockPNTBClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockPNTBClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockPNTBClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockPNTBClass_f, "hclBoneSpaceDeformerLocalBlockPNTB", 0, 640, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockPNTBClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b109d0

// @f4 0x142b10a20
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockPNTClass''   hclbonespacedeformerreflection.cpp:359
namespace f4m_142b10a30 {
extern unsigned char hclBoneSpaceDeformer_LocalBlockPNTClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockPNTClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockPNTClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockPNTClass_f, "hclBoneSpaceDeformerLocalBlockPNT", 0, 512, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockPNTClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10a30

// @f4 0x142b10a80
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockUnpackedPClass''   hclbonespacedeformerreflection.cpp:454
namespace f4m_142b10a90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPClass_f, "hclBoneSpaceDeformerLocalBlockUnpackedP", 0, 0x100,
                  0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10a90

// @f4 0x142b10ae0
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockUnpackedPNClass''   hclbonespacedeformerreflection.cpp:501
namespace f4m_142b10af0 {
extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPNClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPNClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPNClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPNClass_f, "hclBoneSpaceDeformerLocalBlockUnpackedPN", 0, 512, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPNClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10af0

// @f4 0x142b10b40
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass''   hclbonespacedeformerreflection.cpp:598
namespace f4m_142b10b50 {
extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPNTBClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass_f, "hclBoneSpaceDeformerLocalBlockUnpackedPNTB", 0, 1024, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPNTBClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b10b50

// @f4 0x142b10ba0
// `dynamic initializer for 'hclBoneSpaceDeformerLocalBlockUnpackedPNTClass''   hclbonespacedeformerreflection.cpp:549
namespace f4m_142b10bb0 {
extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPNTClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPNTClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPNTClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPNTClass_f, "hclBoneSpaceDeformerLocalBlockUnpackedPNT", 0, 768, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPNTClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b10bb0

// @f4 0x142b10c00
// `dynamic initializer for 'hclBoneSpaceDeformerOneBlendEntryBlockClass''   hclbonespacedeformerreflection.cpp:218
namespace f4m_142b10c10 {
extern unsigned char hclBoneSpaceDeformer_OneBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerOneBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerOneBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerOneBlendEntryBlockClass_f, "hclBoneSpaceDeformerOneBlendEntryBlock", 0, 64, 0, 0, 0, 0, hclBoneSpaceDeformer_OneBlendEntryBlockClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10c10

// @f4 0x142b10c60
// `dynamic initializer for 'hclBoneSpaceDeformerThreeBlendEntryBlockClass''   hclbonespacedeformerreflection.cpp:126
namespace f4m_142b10c70 {
extern unsigned char hclBoneSpaceDeformer_ThreeBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerThreeBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceDeformerThreeBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerThreeBlendEntryBlockClass_f, "hclBoneSpaceDeformerThreeBlendEntryBlock", 0, 48, 0, 0, 0, 0, hclBoneSpaceDeformer_ThreeBlendEntryBlockClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b10c70

// @f4 0x142b10cd0
// `dynamic initializer for 'hclBoneSpaceDeformerTwoBlendEntryBlockClass''   hclbonespacedeformerreflection.cpp:172
namespace f4m_142b10ce0 {
extern unsigned char hclBoneSpaceDeformer_TwoBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerTwoBlendEntryBlockClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerTwoBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerTwoBlendEntryBlockClass_f, "hclBoneSpaceDeformerTwoBlendEntryBlock", 0, 48, 0, 0, 0, 0, hclBoneSpaceDeformer_TwoBlendEntryBlockClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10ce0
