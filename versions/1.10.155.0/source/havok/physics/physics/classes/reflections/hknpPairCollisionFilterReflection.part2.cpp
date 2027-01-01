#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e06dc0
// cleanupLoadedObjecthknpPairCollisionFilterMapPairFilterKeyOverrideType   hknppaircollisionfilterreflection.cpp:71
namespace f4m_141e06dd0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpPairCollisionFilterMapPairFilterKeyOverrideType_f() {
}
}   // namespace f4m_141e06dd0

// @f4 0x141e06dd0
// finishLoadedObjecthknpPairCollisionFilter   hknppaircollisionfilterreflection.cpp:121
namespace f4m_141e06de0 {
void hknpPairCollisionFilter_ctor(void* object);

void finishLoadedObjecthknpPairCollisionFilter_f(void* object)
{
    if (object != 0)
        hknpPairCollisionFilter_ctor(object);
}
}   // namespace f4m_141e06de0

// @f4 0x141e06df0
// cleanupLoadedObjecthknpPairCollisionFilter   hknppaircollisionfilterreflection.cpp:127
namespace f4m_141e06e00 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpPairCollisionFilter_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06e00

// @f4 0x141e06e00
// getVtablehknpPairCollisionFilter   hknppaircollisionfilterreflection.cpp:131
namespace f4m_141e06e10 {
// src: PC_PDB_2019 0x141e06e10

// The Havok flag a class instance is built with when it is created from a loaded object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The pair collision filter. Only its constructor call and its vtable pointer are used here.
class hknpPairCollisionFilter
{
public:
    hknpPairCollisionFilter(hkFinishLoadedObjectFlag flag);

    void* m_vtable;
    uint8_t m_body[0x20];
};

// src: PC_PDB_2019 0x141e06e10
const void* getVtablehknpPairCollisionFilter()
{
    hknpPairCollisionFilter u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace f4m_141e06e10

// @f4 0x142b11630
// `dynamic initializer for 'hknpPairCollisionFilterClass''   hknppaircollisionfilterreflection.cpp:111
namespace f4m_142b11640 {
extern unsigned char hknpPairCollisionFilterClass_Members[];
extern unsigned char hknpCollisionFilterClass[];
extern unsigned char hknpPairCollisionFilterClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpPairCollisionFilterClass()
{
    hkClass_ctor(hknpPairCollisionFilterClass_f, "hknpPairCollisionFilter", hknpCollisionFilterClass, 48, 0, 0, 0, 0, hknpPairCollisionFilterClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11640

// @f4 0x142b116a0
// `dynamic initializer for 'hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass''   hknppaircollisionfilterreflection.cpp:61
namespace f4m_142b116b0 {
extern uint8_t hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass_f[];   // descriptor of the registered type
extern uint8_t hknpPairCollisionFilter_MapPairFilterKeyOverrideTypeClass_Members[];   // its member layout table

// Fills a type descriptor from the parts of its definition.  src: reasoned name
void hkClass_ctor(void* descriptor, const char* name, void* base, uint32_t typeSize, void* reserved,
                   uint32_t field14, void* field18, uint32_t field20, void* layout, uint32_t field30,
                   void* field38, void* field40, uint32_t field48, uint32_t field4C);

// Registers the pair-filter key override type with the descriptor table.
// src: STRING "hknpPairCollisionFilterMapPairFilterKeyOverrideType"
void initPairFilterKeyOverrideType()
{
    hkClass_ctor(hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass_f, "hknpPairCollisionFilterMapPairFilterKeyOverrideType", 0, 0x10, 0, 0, 0, 0,
                  hknpPairCollisionFilter_MapPairFilterKeyOverrideTypeClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b116b0

// @f4 0x142b11700
// `dynamic initializer for 'hknpPairCollisionFilterTypeInfo''   hknppaircollisionfilterreflection.cpp:153
namespace f4m_142b11710 {
extern const char* hknpPairCollisionFilterTypeInfo_f;
extern const char* DAT_146575208;
extern void* DAT_146575210;
extern void* DAT_146575218;
extern void* DAT_146575220;
extern unsigned __int64 DAT_146575228;
void* getVtablehknpPairCollisionFilter_f();
void finishLoadedObjecthknpPairCollisionFilter_f(void* apObject);
void cleanupLoadedObjecthknpPairCollisionFilter_f(void* apObject);

void init_hknpPairCollisionFilterTypeInfo()
{
	void* pType = getVtablehknpPairCollisionFilter_f();
	hknpPairCollisionFilterTypeInfo_f = "hknpPairCollisionFilter";
	DAT_146575208 = "!hknpPairCollisionFilter";
	DAT_146575210 = finishLoadedObjecthknpPairCollisionFilter_f;
	DAT_146575218 = cleanupLoadedObjecthknpPairCollisionFilter_f;
	DAT_146575220 = pType;
	DAT_146575228 = 0x30;
}
}   // namespace f4m_142b11710
