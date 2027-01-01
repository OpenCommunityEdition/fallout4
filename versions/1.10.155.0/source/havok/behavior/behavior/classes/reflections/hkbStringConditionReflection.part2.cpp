#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de76a0
// hkbStringCondition::staticClass   hkbstringconditionreflection.cpp:70
namespace f4m_141de76b0 {
extern unsigned char hkbStringConditionClass_f[];

void* hkbStringCondition_staticClass()
{
    return hkbStringConditionClass_f;
}
}   // namespace f4m_141de76b0

// @f4 0x141de76b0
// finishLoadedObjecthkbStringCondition   hkbstringconditionreflection.cpp:77
namespace f4m_141de76c0 {
// src: PC_PDB_2019 0x141de76c0
class hkFinishLoadedObjectFlag { public: int unk00; };

struct hkStringPtr {
    hkStringPtr(hkFinishLoadedObjectFlag finishing) {
        uint64_t a = 1, b = 2, c = 3, d = 4;
        a = a + finishing.unk00; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        data = a + b + c + d;
    }
    uint64_t data;
};

extern char DAT_142e5e380;

struct hkbStringCondition {
    void* vftable;
    uint64_t unk08;
    hkStringPtr m_string;
};

void finishLoadedObjecthkbStringCondition(hkbStringCondition* p, hkFinishLoadedObjectFlag finishing) {
    if (!p) return;
    p->vftable = &DAT_142e5e380;
    p->m_string.hkStringPtr::hkStringPtr(finishing);
}
}   // namespace f4m_141de76c0

// @f4 0x141de76e0
// cleanupLoadedObjecthkbStringCondition   hkbstringconditionreflection.cpp:83
namespace f4m_141de76f0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbStringCondition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de76f0

// @f4 0x141de76f0
// getVtablehkbStringCondition   hkbstringconditionreflection.cpp:87
namespace f4m_141de7700 {
extern "C" uint8_t DAT_142e5e380;

struct Sub_141de7700 {
    uint64_t unk00;    
};

struct Object_141de7700 {
    void* vtbl;                  
    uint64_t unk08;              
    Sub_141de7700 subObject;     
};

void hkStringPtr_ctor(void* object, int arg);

void* getVtablehkbStringCondition_f()
{
    Object_141de7700 object;
    object.vtbl = &DAT_142e5e380;
    hkStringPtr_ctor(&object.subObject, 0);
    return object.vtbl;
}
}   // namespace f4m_141de7700

// @f4 0x142affcd0
// `dynamic initializer for 'hkbStringConditionClass''   hkbstringconditionreflection.cpp:67
namespace f4m_142affce0 {
// The static class-info object this initialiser fills in.  src: reasoned name
extern "C" uint8_t hkbStringConditionClass_f[];

// The class's single member descriptor ("conditionString").  src: reasoned name
extern "C" uint8_t hkbStringConditionClass_Members[];

// The parent class info.  src: reasoned name
extern "C" uint8_t hkbConditionClass[];

// Fills in a behaviour-graph class description: name, parent and size, then the
// optional default, member and interface tables with their counts.
// src: reasoned name
extern "C" void hkClass_ctor(void* info, const char* name, void* parent, uint32_t size,
                              void* reserved, uint32_t parentId, void* defaults, uint32_t flags,
                              void* members, uint32_t memberCount, void* interfaces,
                              void* attributes, uint32_t interfaceCount, uint32_t version);

// Initialises the class description of hkbStringCondition, which has one
// member, "conditionString".  src: STRING "hkbStringCondition"
void RegisterStringCondition()
{
    hkClass_ctor(hkbStringConditionClass_f, "hkbStringCondition", hkbConditionClass, 0x18,
                  NULL, 0, NULL, 0, hkbStringConditionClass_Members, 1, NULL, NULL, 0, 0);
}
}   // namespace f4m_142affce0

// @f4 0x142affd40
// `dynamic initializer for 'hkbStringConditionTypeInfo''   hkbstringconditionreflection.cpp:109
namespace f4m_142affd50 {
extern const char* hkbStringConditionTypeInfo_f;
extern const char* DAT_146569838;
extern void* DAT_146569840;
extern void* DAT_146569848;
extern void* DAT_146569850;
extern unsigned __int64 DAT_146569858;
void* getVtablehkbStringCondition_f();
void finishLoadedObjecthkbStringCondition_f(void* apObject);
void cleanupLoadedObjecthkbStringCondition_f(void* apObject);

void init_hkbStringConditionTypeInfo()
{
	void* pType = getVtablehkbStringCondition_f();
	hkbStringConditionTypeInfo_f = "hkbStringCondition";
	DAT_146569838 = "!hkbStringCondition";
	DAT_146569840 = finishLoadedObjecthkbStringCondition_f;
	DAT_146569848 = cleanupLoadedObjecthkbStringCondition_f;
	DAT_146569850 = pType;
	DAT_146569858 = 0x18;
}
}   // namespace f4m_142affd50
