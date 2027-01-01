#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba950
// finishLoadedObjecthkbBehaviorGraph   hkbbehaviorgraphreflection.cpp:132
namespace f4m_1418ba960 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbBehaviorGraph_ctor(void* apThis);

void finishLoadedObjecthkbBehaviorGraph_f(void* apThis)
{
	if (apThis)
		hkbBehaviorGraph_ctor(apThis);
}
}   // namespace f4m_1418ba960

// @f4 0x1418ba970
// cleanupLoadedObjecthkbBehaviorGraph   hkbbehaviorgraphreflection.cpp:138
namespace f4m_1418ba980 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraph_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418ba980

// @f4 0x1418ba980
// getVtablehkbBehaviorGraph   hkbbehaviorgraphreflection.cpp:142
namespace f4m_1418ba990 {
void hkbBehaviorGraph_ctor(void* pObject, int flag);

void* getVtablehkbBehaviorGraph_f()
{
    char object[0x1b0];
    hkbBehaviorGraph_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_1418ba990

// @f4 0x142ae24d0
// `dynamic initializer for 'hkbBehaviorGraph::Members''   hkbbehaviorgraphreflection.cpp:73
namespace f4m_142ae24e0 {
extern uint64_t hkbBehaviorGraphVariableModeEnum;
extern uint64_t DAT_143832130;

void init_Members()
{
    DAT_143832130 = hkbBehaviorGraphVariableModeEnum;
}
}   // namespace f4m_142ae24e0

// @f4 0x142ae24e0
// `dynamic initializer for 'hkbBehaviorGraphClass''   hkbbehaviorgraphreflection.cpp:122
namespace f4m_142ae24f0 {
// init_hkbBehaviorGraphClass: static initialiser for the reflection class record of hkbBehaviorGraph
// (object size 0x1b0, one enum, 0x22 members, version 1).

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern hkClassRecord hkbBehaviorGraphClass_f;
extern hkClassRecord hkbGeneratorClass;
extern unsigned char hkbBehaviorGraphEnums[];
extern unsigned char hkbBehaviorGraph_Members[];

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkbBehaviorGraphClass()
{
    hkClass_ctor(&hkbBehaviorGraphClass_f, "hkbBehaviorGraph", &hkbGeneratorClass, 0x1b0, 0, 0, hkbBehaviorGraphEnums, 1,
                  hkbBehaviorGraph_Members, 0x22, 0, 0, 0, 1);
}
}   // namespace f4m_142ae24f0

// @f4 0x142ae2560
// `dynamic initializer for 'hkbBehaviorGraphTypeInfo''   hkbbehaviorgraphreflection.cpp:164
namespace f4m_142ae2570 {
void finishLoadedObjecthkbBehaviorGraph_f(void* object);
void cleanupLoadedObjecthkbBehaviorGraph_f(void* object);
void* getVtablehkbBehaviorGraph_f();

struct TypeInfo_142ae2570
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142ae2570 hkbBehaviorGraphTypeInfo_f;

// Registers the Havok type info for hkbBehaviorGraph.
void init_hkbBehaviorGraphTypeInfo()
{
    void* classInfo = getVtablehkbBehaviorGraph_f();
    hkbBehaviorGraphTypeInfo_f.name = "hkbBehaviorGraph";
    hkbBehaviorGraphTypeInfo_f.scopedName = "!hkbBehaviorGraph";
    hkbBehaviorGraphTypeInfo_f.finishLoaded = finishLoadedObjecthkbBehaviorGraph_f;
    hkbBehaviorGraphTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbBehaviorGraph_f;
    hkbBehaviorGraphTypeInfo_f.classInfo = classInfo;
    hkbBehaviorGraphTypeInfo_f.size = 0x1b0;
}
}   // namespace f4m_142ae2570
