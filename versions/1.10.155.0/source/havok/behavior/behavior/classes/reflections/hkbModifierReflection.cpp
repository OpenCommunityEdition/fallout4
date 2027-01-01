#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419cef70
// finishLoadedObjecthkbModifier   hkbmodifierreflection.cpp:99
namespace f4m_1419cef80 {
extern uint8_t DAT_142def588[];
extern void hkbNode_ctor(void);

void finishLoadedObjecthkbModifier_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkbNode_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142def588);
  }
  return;
}
}   // namespace f4m_1419cef80

// @f4 0x1419cefa0
// cleanupLoadedObjecthkbModifier   hkbmodifierreflection.cpp:105
namespace f4m_1419cefb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cefb0

// @f4 0x1419cefb0
// getVtablehkbModifier   hkbmodifierreflection.cpp:109
namespace f4m_1419cefc0 {
// src: PC_PDB_2019 0x1419cefc0

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// A behaviour-graph node; its constructor is external.
class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A graph modifier, 0x58 bytes.
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x50];
};

// src: PC_PDB_2019 0x1419cefc0
const void* getVtablehkbModifier_f()
{
    hkbModifier u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_1419cefc0

// @f4 0x142ae67d0
// `dynamic initializer for 'hkbModifierClass''   hkbmodifierreflection.cpp:89
namespace f4m_142ae67e0 {
extern unsigned char hkbModifier_Members[];
extern unsigned char hkbModifier_Default[];
extern unsigned char hkbNodeClass[];
extern unsigned char hkbModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbModifierClass()
{
    hkClass_ctor(hkbModifierClass_f, "hkbModifier", hkbNodeClass, 88, 0, 0, 0, 0, hkbModifier_Members, 2, hkbModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142ae67e0

// @f4 0x142ae6840
// `dynamic initializer for 'hkbModifierTypeInfo''   hkbmodifierreflection.cpp:131
namespace f4m_142ae6850 {
extern const char* hkbModifierTypeInfo_f;
extern const char* DAT_145b0a168;
extern void* DAT_145b0a170;
extern void* DAT_145b0a178;
extern void* DAT_145b0a180;
extern unsigned __int64 DAT_145b0a188;
void* getVtablehkbModifier_f();
void finishLoadedObjecthkbModifier_f(void* apObject);
void cleanupLoadedObjecthkbModifier_f(void* apObject);

void init_hkbModifierTypeInfo()
{
	void* pType = getVtablehkbModifier_f();
	hkbModifierTypeInfo_f = "hkbModifier";
	DAT_145b0a168 = "!hkbModifier";
	DAT_145b0a170 = finishLoadedObjecthkbModifier_f;
	DAT_145b0a178 = cleanupLoadedObjecthkbModifier_f;
	DAT_145b0a180 = pType;
	DAT_145b0a188 = 0x58;
}
}   // namespace f4m_142ae6850
