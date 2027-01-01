#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1418d1490
// hkbPoseMatchingGenerator::staticClass   hkbposematchinggeneratorreflection.cpp:280
namespace f4m_1418d14a0 {
extern unsigned char hkbPoseMatchingGeneratorClass_f[];

void* hkbPoseMatchingGenerator_staticClass()
{
    return hkbPoseMatchingGeneratorClass_f;
}
}   // namespace f4m_1418d14a0

// @f4 0x1418d14a0
// finishLoadedObjecthkbPoseMatchingGenerator   hkbposematchinggeneratorreflection.cpp:287
namespace f4m_1418d14b0 {
extern uint8_t DAT_142dd1228[];
extern void hkbBlenderGenerator_ctor(void);

void finishLoadedObjecthkbPoseMatchingGenerator_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkbBlenderGenerator_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd1228);
  }
  return;
}
}   // namespace f4m_1418d14b0

// @f4 0x1418d14d0
// cleanupLoadedObjecthkbPoseMatchingGenerator   hkbposematchinggeneratorreflection.cpp:293
namespace f4m_1418d14e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPoseMatchingGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418d14e0

// @f4 0x1418d14e0
// getVtablehkbPoseMatchingGenerator   hkbposematchinggeneratorreflection.cpp:297
namespace f4m_1418d14f0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkbBlenderGenerator
{
public:
    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    hkbPoseMatchingGenerator(hkFinishLoadedObjectFlag flag) : hkbBlenderGenerator(flag) {}

    uint8_t m_pad[0x128];  // 0x08
};

void* getVtablehkbPoseMatchingGenerator_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoseMatchingGenerator temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_1418d14f0

// @f4 0x1418d1570
// hkbPoseMatchingGenerator::hkbPoseMatchingGenerator   hkbposematchinggenerator.h:201
namespace f4m_1418d1580 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1228[];
void hkbBlenderGenerator_ctor(void*);

void* hkbPoseMatchingGenerator_ctor(Object* apArg1)
{
    hkbBlenderGenerator_ctor(apArg1);
    apArg1->m0 = DAT_142dd1228;
    return apArg1;
}
}   // namespace f4m_1418d1580

// @f4 0x1418d15b0
// hkbPoseMatchingGenerator::operator delete   hkbposematchinggenerator.h:28
namespace f4m_1418d15c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbPoseMatchingGenerator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d15c0

// @f4 0x1418d1600
// hkbPoseMatchingGenerator::`scalar deleting destructor'
namespace f4m_1418d1610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbPoseMatchingGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418d1610(hkObj* self, uint32_t flags) {
    hkbPoseMatchingGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418d1610

// @f4 0x142ae2900
// `dynamic initializer for 'hkbPoseMatchingGenerator::Members''   hkbposematchinggeneratorreflection.cpp:223
namespace f4m_142ae2910 {
extern uint64_t hkbPoseMatchingGeneratorModeEnum;
extern uint64_t DAT_143832ae8;

void init_Members()
{
    DAT_143832ae8 = hkbPoseMatchingGeneratorModeEnum;
}
}   // namespace f4m_142ae2910

// @f4 0x142ae2910
// `dynamic initializer for 'hkbPoseMatchingGeneratorClass''   hkbposematchinggeneratorreflection.cpp:277
namespace f4m_142ae2920 {
extern unsigned char hkbPoseMatchingGeneratorEnums[];
extern const char hkbPoseMatchingGenerator_Default[];
extern unsigned char hkbPoseMatchingGenerator_Members[];
extern unsigned char hkbPoseMatchingGeneratorClass_f[];
extern unsigned char hkbBlenderGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbPoseMatchingGeneratorClass()
{
    hkClass_ctor(hkbPoseMatchingGeneratorClass_f, "hkbPoseMatchingGenerator", hkbBlenderGeneratorClass, 304, 0, 0, hkbPoseMatchingGeneratorEnums, 1, hkbPoseMatchingGenerator_Members, 18, hkbPoseMatchingGenerator_Default, 0, 0, 2);
}
}   // namespace f4m_142ae2920

// @f4 0x142ae2990
// `dynamic initializer for 'hkbPoseMatchingGeneratorTypeInfo''   hkbposematchinggeneratorreflection.cpp:319
namespace f4m_142ae29a0 {
void* getVtablehkbPoseMatchingGenerator_f();
void finishLoadedObjecthkbPoseMatchingGenerator_f();
void cleanupLoadedObjecthkbPoseMatchingGenerator_2();

extern const char* hkbPoseMatchingGeneratorTypeInfo_f;
extern const char* DAT_145b07768;
extern void (*DAT_145b07770)();
extern void (*DAT_145b07778)();
extern void* DAT_145b07780;
extern uint64_t DAT_145b07788;

// Static initializer: fills the class description record for hkbPoseMatchingGenerator.
void init_hkbPoseMatchingGeneratorTypeInfo()
{
    void* parent = getVtablehkbPoseMatchingGenerator_f();
    DAT_145b07788 = 0x130;
    hkbPoseMatchingGeneratorTypeInfo_f = "hkbPoseMatchingGenerator";
    DAT_145b07768 = "!hkbPoseMatchingGenerator";
    DAT_145b07770 = finishLoadedObjecthkbPoseMatchingGenerator_f;
    DAT_145b07778 = cleanupLoadedObjecthkbPoseMatchingGenerator_2;
    DAT_145b07780 = parent;
}
}   // namespace f4m_142ae29a0
