#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12680
// hkaAngularReferenceFrame::staticClass   hkaangularreferenceframereflection.cpp:60
namespace f4m_141e12690 {
extern unsigned char hkaAngularReferenceFrameClass_f[];

void* hkaAngularReferenceFrame_staticClass()
{
    return hkaAngularReferenceFrameClass_f;
}
}   // namespace f4m_141e12690

// @f4 0x141e12690
// finishLoadedObjecthkaAngularReferenceFrame   hkaangularreferenceframereflection.cpp:67
namespace f4m_141e126a0 {
void hkaAngularReferenceFrame_ctor(void* object);

void finishLoadedObjecthkaAngularReferenceFrame_f(void* object)
{
    if (object != 0)
        hkaAngularReferenceFrame_ctor(object);
}
}   // namespace f4m_141e126a0

// @f4 0x141e126b0
// cleanupLoadedObjecthkaAngularReferenceFrame   hkaangularreferenceframereflection.cpp:73
namespace f4m_141e126c0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaAngularReferenceFrame_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e126c0

// @f4 0x141e126c0
// getVtablehkaAngularReferenceFrame   hkaangularreferenceframereflection.cpp:77
namespace f4m_141e126d0 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkaAngularReferenceFrame {
public:
    hkaAngularReferenceFrame(hkFinishLoadedObjectFlag flag);
    char m_pad[0x70];
};

// src: PC_PDB_2019 0x141e126d0
const void* getVtablehkaAngularReferenceFrame() {
    hkFinishLoadedObjectFlag flag;
    hkaAngularReferenceFrame u(flag);
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141e126d0

// @f4 0x142b13c30
// `dynamic initializer for 'hkaAngularReferenceFrameClass''   hkaangularreferenceframereflection.cpp:57
namespace f4m_142b13c40 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkaAngularReferenceFrameClass_f;
extern const hkClass hkaParameterizedReferenceFrameClass;
extern const hkClassMember hkaAngularReferenceFrameClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkaAngularReferenceFrameClass()
{
    hkClass_ctor(&hkaAngularReferenceFrameClass_f, "hkaAngularReferenceFrame", &hkaParameterizedReferenceFrameClass, 0x70,
        0, 0, 0, 0, hkaAngularReferenceFrameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b13c40

// @f4 0x142b13ca0
// `dynamic initializer for 'hkaAngularReferenceFrameTypeInfo''   hkaangularreferenceframereflection.cpp:99
namespace f4m_142b13cb0 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkaAngularReferenceFrameTypeInfo_f;
const void* getVtablehkaAngularReferenceFrame_f();
void finishLoadedObjecthkaAngularReferenceFrame_f(void* object, int finishing);
void cleanupLoadedObjecthkaAngularReferenceFrame_f(void* object);

// src: string ("hkaAngularReferenceFrame" type info registration)
void InitTypeInfo_hkaAngularReferenceFrame()
{
    const void* vtable = getVtablehkaAngularReferenceFrame_f();
    hkaAngularReferenceFrameTypeInfo_f.typeName = "hkaAngularReferenceFrame";
    hkaAngularReferenceFrameTypeInfo_f.scopedName = "!hkaAngularReferenceFrame";
    hkaAngularReferenceFrameTypeInfo_f.finishLoadedObject = finishLoadedObjecthkaAngularReferenceFrame_f;
    hkaAngularReferenceFrameTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkaAngularReferenceFrame_f;
    hkaAngularReferenceFrameTypeInfo_f.vtable = vtable;
    hkaAngularReferenceFrameTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b13cb0
