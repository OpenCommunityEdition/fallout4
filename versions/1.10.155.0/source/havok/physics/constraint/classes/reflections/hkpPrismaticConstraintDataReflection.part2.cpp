#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8750
// finishLoadedObjecthkpPrismaticConstraintDataAtoms   hkpprismaticconstraintdatareflection.cpp:93
namespace f4m_141de8760 {
void hkpPrismaticConstraintData_Atoms_ctor(void* object);

void finishLoadedObjecthkpPrismaticConstraintDataAtoms_f(void* object)
{
    if (object != 0)
        hkpPrismaticConstraintData_Atoms_ctor(object);
}
}   // namespace f4m_141de8760

// @f4 0x141de8770
// cleanupLoadedObjecthkpPrismaticConstraintDataAtoms   hkpprismaticconstraintdatareflection.cpp:99
namespace f4m_141de8780 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpPrismaticConstraintDataAtoms_f() {
}
}   // namespace f4m_141de8780

// @f4 0x141de8780
// finishLoadedObjecthkpPrismaticConstraintData   hkpprismaticconstraintdatareflection.cpp:147
namespace f4m_141de8790 {
extern uint8_t DAT_142dd67d8[];
extern void hkpPrismaticConstraintData_Atoms_ctor(uint64_t, uint64_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpPrismaticConstraintData_f(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd67d8);
    hkpPrismaticConstraintData_Atoms_ctor((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141de8790

// @f4 0x141de87c0
// cleanupLoadedObjecthkpPrismaticConstraintData   hkpprismaticconstraintdatareflection.cpp:153
namespace f4m_141de87d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPrismaticConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de87d0

// @f4 0x141de87d0
// getVtablehkpPrismaticConstraintData   hkpprismaticconstraintdatareflection.cpp:157
namespace f4m_141de87e0 {
extern uint8_t DAT_142dd67d8;

void hkpConstraintData_ctor(void* object, uint32_t flags);
void hkpPrismaticConstraintData_Atoms_ctor(void* object, uint32_t flags);

struct LocalState141de87e0
{
    void* vtable;
    uint8_t unk08[0x118];
};

void* getVtablehkpPrismaticConstraintData_f()
{
    LocalState141de87e0 state;
    hkpConstraintData_ctor(&state, 0);
    state.vtable = &DAT_142dd67d8;
    hkpPrismaticConstraintData_Atoms_ctor((uint8_t*)&state + 0x20, 0);
    return state.vtable;
}
}   // namespace f4m_141de87e0

// @f4 0x141de8810
// hkpPrismaticConstraintData::hkpPrismaticConstraintData   hkpprismaticconstraintdata.h:90
namespace f4m_141de8820 {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag141de8820 { int v; };

extern "C" {
void hkpConstraintData_ctor(void* self, Flag141de8820 flag);
void hkpPrismaticConstraintData_Atoms_ctor(void* self, Flag141de8820 flag);
extern char DAT_142dd67d8[];
}

struct Obj141de8820 {
    char base[0x20];
    char atoms[1];
};

Obj141de8820* hkpPrismaticConstraintData_ctor(Obj141de8820* self, Flag141de8820 flag)
{
    hkpConstraintData_ctor(self, flag);
    *(void**)self = DAT_142dd67d8;
    hkpPrismaticConstraintData_Atoms_ctor(self->atoms, flag);
    return self;
}
}   // namespace f4m_141de8820

// @f4 0x142b00370
// `dynamic initializer for 'hkpPrismaticConstraintDataAtomsClass''   hkpprismaticconstraintdatareflection.cpp:83
namespace f4m_142b00380 {
extern unsigned char hkpPrismaticConstraintDataAtomsEnums[];
extern unsigned char hkpPrismaticConstraintData_AtomsClass_Members[];
extern unsigned char hkpPrismaticConstraintDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPrismaticConstraintDataAtomsClass()
{
    hkClass_ctor(hkpPrismaticConstraintDataAtomsClass_f, "hkpPrismaticConstraintDataAtoms", 0, 256, 0, 0, hkpPrismaticConstraintDataAtomsEnums, 1, hkpPrismaticConstraintData_AtomsClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b00380

// @f4 0x142b003e0
// `dynamic initializer for 'hkpPrismaticConstraintDataClass''   hkpprismaticconstraintdatareflection.cpp:137
namespace f4m_142b003f0 {
extern unsigned char hkpPrismaticConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPrismaticConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPrismaticConstraintDataClass()
{
    hkClass_ctor(hkpPrismaticConstraintDataClass_f, "hkpPrismaticConstraintData", hkpConstraintDataClass, 288, 0, 0, 0, 0, hkpPrismaticConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b003f0

// @f4 0x142b00450
// `dynamic initializer for 'hkpPrismaticConstraintDataTypeInfo''   hkpprismaticconstraintdatareflection.cpp:179
namespace f4m_142b00460 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkpPrismaticConstraintData_f();
void finishLoadedObjecthkpPrismaticConstraintData_f();

extern const char* hkpPrismaticConstraintDataTypeInfo_f;
extern const char* DAT_146569cb8;
extern void (*DAT_146569cc0)();
extern void* DAT_146569cc8;
extern void* DAT_146569cd0;
extern uint64_t DAT_146569cd8;
extern unsigned char cleanupLoadedObjecthkpPrismaticConstraintData_2[];

void init_hkpPrismaticConstraintDataTypeInfo()
{
    void* parent = getVtablehkpPrismaticConstraintData_f();
    DAT_146569cd8 = 0x120;
    hkpPrismaticConstraintDataTypeInfo_f = "hkpPrismaticConstraintData";
    DAT_146569cb8 = "!hkpPrismaticConstraintData";
    DAT_146569cc0 = finishLoadedObjecthkpPrismaticConstraintData_f;
    DAT_146569cc8 = cleanupLoadedObjecthkpPrismaticConstraintData_2;
    DAT_146569cd0 = parent;
}
}   // namespace f4m_142b00460
