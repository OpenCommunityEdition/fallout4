#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5810
// finishLoadedObjecthkbModifierWrapper   hkbmodifierwrapperreflection.cpp:79
namespace f4m_141de5820 {
extern uint8_t DAT_142e591e8[];
extern void hkbNode_ctor(void);

void finishLoadedObjecthkbModifierWrapper_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkbNode_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e591e8);
  }
  return;
}
}   // namespace f4m_141de5820

// @f4 0x141de5840
// cleanupLoadedObjecthkbModifierWrapper   hkbmodifierwrapperreflection.cpp:85
namespace f4m_141de5850 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierWrapper_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5850

// @f4 0x141de5850
// getVtablehkbModifierWrapper   hkbmodifierwrapperreflection.cpp:89
namespace f4m_141de5860 {
// src: PC_PDB_2019 0x141de5860

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkbModifierWrapper : public hkbNode
{
public:
    hkbModifierWrapper(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x50];
};

// src: PC_PDB_2019 0x141de5860
const void* getVtablehkbModifierWrapper_f()
{
    hkbModifierWrapper u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de5860

// @f4 0x142afdfa0
// `dynamic initializer for 'hkbModifierWrapperClass''   hkbmodifierwrapperreflection.cpp:69
namespace f4m_142afdfb0 {
extern unsigned char hkbModifierWrapperClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbModifierWrapperClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierWrapperClass()
{
    hkClass_ctor(hkbModifierWrapperClass_f, "hkbModifierWrapper", hkbModifierClass, 96, 0, 0, 0, 0, hkbModifierWrapperClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdfb0

// @f4 0x142afe010
// `dynamic initializer for 'hkbModifierWrapperTypeInfo''   hkbmodifierwrapperreflection.cpp:111
namespace f4m_142afe020 {
void finishLoadedObjecthkbModifierWrapper_f(void* object);
void cleanupLoadedObjecthkbModifierWrapper_f(void* object);
void* getVtablehkbModifierWrapper_f();

struct TypeInfo_142afe020
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afe020 hkbModifierWrapperTypeInfo_f;

void init_hkbModifierWrapperTypeInfo()
{
    void* classInfo = getVtablehkbModifierWrapper_f();
    hkbModifierWrapperTypeInfo_f.name = "hkbModifierWrapper";
    hkbModifierWrapperTypeInfo_f.scopedName = "!hkbModifierWrapper";
    hkbModifierWrapperTypeInfo_f.finishLoaded = finishLoadedObjecthkbModifierWrapper_f;
    hkbModifierWrapperTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbModifierWrapper_f;
    hkbModifierWrapperTypeInfo_f.classInfo = classInfo;
    hkbModifierWrapperTypeInfo_f.size = 0x60;
}
}   // namespace f4m_142afe020
