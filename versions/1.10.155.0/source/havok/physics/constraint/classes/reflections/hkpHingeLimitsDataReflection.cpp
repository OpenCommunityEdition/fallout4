#include "f4_common.h"


// @f4 0x141df21a0
// finishLoadedObjecthkpHingeLimitsDataAtoms   hkphingelimitsdatareflection.cpp:87
namespace f4m_141df21b0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpHingeLimitsDataAtoms_f() {
}
}   // namespace f4m_141df21b0

// @f4 0x141df21b0
// cleanupLoadedObjecthkpHingeLimitsDataAtoms   hkphingelimitsdatareflection.cpp:93
namespace f4m_141df21c0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpHingeLimitsDataAtoms_f() {
}
}   // namespace f4m_141df21c0

// @f4 0x141df21f0
// cleanupLoadedObjecthkpHingeLimitsData   hkphingelimitsdatareflection.cpp:147
namespace f4m_141df2200 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpHingeLimitsData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2200

// @f4 0x141df2200
// getVtablehkpHingeLimitsData   hkphingelimitsdatareflection.cpp:151
namespace f4m_141df2210 {
// src: PC_PDB_2019 0x141df2210

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpHingeLimitsData : public hkpConstraintData
{
public:
    hkpHingeLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xa8];
};

// src: PC_PDB_2019 0x141df2210
const void* getVtablehkpHingeLimitsData_f()
{
    hkpHingeLimitsData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df2210

// @f4 0x141df2240
// hkpHingeLimitsData::hkpHingeLimitsData   hkphingelimitsdata.h:81
namespace f4m_141df2250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5d88[];
void hkpConstraintData_ctor(void*);

void* hkpHingeLimitsData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd5d88;
    return apArg1;
}
}   // namespace f4m_141df2250

// @f4 0x142b084c0
// `dynamic initializer for 'hkpHingeLimitsDataAtomsClass''   hkphingelimitsdatareflection.cpp:77
namespace f4m_142b084d0 {
extern unsigned char hkpHingeLimitsDataAtomsEnums[];
extern unsigned char hkpHingeLimitsData_AtomsClass_Members[];
extern unsigned char hkpHingeLimitsDataAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeLimitsDataAtomsClass()
{
    hkClass_ctor(hkpHingeLimitsDataAtomsClass_f, "hkpHingeLimitsDataAtoms", 0, 144, 0, 0, hkpHingeLimitsDataAtomsEnums, 1, hkpHingeLimitsData_AtomsClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b084d0

// @f4 0x142b08530
// `dynamic initializer for 'hkpHingeLimitsDataClass''   hkphingelimitsdatareflection.cpp:131
namespace f4m_142b08540 {
extern unsigned char hkpHingeLimitsDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpHingeLimitsDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeLimitsDataClass()
{
    hkClass_ctor(hkpHingeLimitsDataClass_f, "hkpHingeLimitsData", hkpConstraintDataClass, 176, 0, 0, 0, 0, hkpHingeLimitsDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b08540

// @f4 0x142b085a0
// `dynamic initializer for 'hkpHingeLimitsDataTypeInfo''   hkphingelimitsdatareflection.cpp:173
namespace f4m_142b085b0 {
extern const void* hkpHingeLimitsDataTypeInfo_f;
extern const void* DAT_14656f058;
extern void (*DAT_14656f060)();
extern void (*DAT_14656f068)();
extern void* DAT_14656f070;
extern unsigned __int64 DAT_14656f078;
extern char DAT_142e7c830[];
extern char DAT_142e7c848[];
void* getVtablehkpHingeLimitsData_f();
void finishLoadedObjecthkpHingeLimitsData();
void cleanupLoadedObjecthkpHingeLimitsData_f();

void init_hkpHingeLimitsDataTypeInfo()
{
	void* pResult = getVtablehkpHingeLimitsData_f();
	hkpHingeLimitsDataTypeInfo_f = DAT_142e7c830;
	DAT_14656f058 = DAT_142e7c848;
	DAT_14656f060 = finishLoadedObjecthkpHingeLimitsData;
	DAT_14656f068 = cleanupLoadedObjecthkpHingeLimitsData_f;
	DAT_14656f070 = pResult;
	DAT_14656f078 = 0xb0;
}
}   // namespace f4m_142b085b0
