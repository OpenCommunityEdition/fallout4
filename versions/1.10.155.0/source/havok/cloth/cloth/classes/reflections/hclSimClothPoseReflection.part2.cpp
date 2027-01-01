#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e00b20
// finishLoadedObjecthclSimClothPose   hclsimclothposereflection.cpp:71
namespace f4m_141e00b30 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e8bc48[];

void finishLoadedObjecthclSimClothPose_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e8bc48);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141e00b30

// @f4 0x141e00b50
// cleanupLoadedObjecthclSimClothPose   hclsimclothposereflection.cpp:77
namespace f4m_141e00b60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimClothPose_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00b60

// @f4 0x141e00b60
// getVtablehclSimClothPose   hclsimclothposereflection.cpp:81
namespace f4m_141e00b70 {
extern "C" void hkStringPtr_ctor(void* self, void* a);
extern "C" uint8_t DAT_142e8bc48[];

struct Cls_141e00b70 {
    void* vftable;
    uint8_t unk08[0x28];
};

extern "C" void* getVtablehclSimClothPose_f()
{
    Cls_141e00b70 obj;
    obj.vftable = DAT_142e8bc48;
    hkStringPtr_ctor(&obj.unk08[8], nullptr);
    return obj.vftable;
}
}   // namespace f4m_141e00b70

// @f4 0x142b0e1f0
// `dynamic initializer for 'hclSimClothPoseClass''   hclsimclothposereflection.cpp:61
namespace f4m_142b0e200 {
extern unsigned char hclSimClothPoseClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclSimClothPoseClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothPoseClass()
{
    hkClass_ctor(hclSimClothPoseClass_f, "hclSimClothPose", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hclSimClothPoseClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e200

// @f4 0x142b0e260
// `dynamic initializer for 'hclSimClothPoseTypeInfo''   hclsimclothposereflection.cpp:103
namespace f4m_142b0e270 {
void finishLoadedObjecthclSimClothPose_f(void* object);
void cleanupLoadedObjecthclSimClothPose_f(void* object);
void* getVtablehclSimClothPose_f();

struct TypeInfo_142b0e270
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b0e270 hclSimClothPoseTypeInfo_f;

// Registers the Havok type info for hclSimClothPose (src: STRING "hclSimClothPose").
void init_hclSimClothPoseTypeInfo()
{
    void* classInfo = getVtablehclSimClothPose_f();
    hclSimClothPoseTypeInfo_f.name = "hclSimClothPose";
    hclSimClothPoseTypeInfo_f.scopedName = "!hclSimClothPose";
    hclSimClothPoseTypeInfo_f.finishLoaded = finishLoadedObjecthclSimClothPose_f;
    hclSimClothPoseTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthclSimClothPose_f;
    hclSimClothPoseTypeInfo_f.classInfo = classInfo;
    hclSimClothPoseTypeInfo_f.size = 0x28;
}
}   // namespace f4m_142b0e270
