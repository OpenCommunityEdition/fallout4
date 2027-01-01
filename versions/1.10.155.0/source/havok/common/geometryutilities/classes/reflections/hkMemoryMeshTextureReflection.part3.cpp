#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0680
// finishLoadedObjecthkMemoryMeshTexture   hkmemorymeshtexturereflection.cpp:78
namespace f4m_141df0690 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e73a88[];

void finishLoadedObjecthkMemoryMeshTexture_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e73a88);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141df0690

// @f4 0x141df06b0
// cleanupLoadedObjecthkMemoryMeshTexture   hkmemorymeshtexturereflection.cpp:84
namespace f4m_141df06c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryMeshTexture_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df06c0

// @f4 0x141df06c0
// getVtablehkMemoryMeshTexture   hkmemorymeshtexturereflection.cpp:88
namespace f4m_141df06d0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    unsigned __int64 m_base[3];
};

extern "C" char DAT_142e73a88;
extern "C" void hkStringPtr_ctor(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x141df06d0
void* getVtablehkMemoryMeshTexture()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &DAT_142e73a88;
    hkStringPtr_ctor(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_141df06d0

// @f4 0x142b06110
// `dynamic initializer for 'hkMemoryMeshTexture::Members''   hkmemorymeshtexturereflection.cpp:47
namespace f4m_142b06120 {
extern void* hkMeshTextureFormatEnum;
extern void* hkMeshTextureFilterModeEnum;
extern void* hkMeshTextureTextureUsageTypeEnum;
extern void* DAT_14385ce30;
extern void* DAT_14385ce80;
extern void* DAT_14385cea8;

void* init_Members()
{
    DAT_14385ce30 = hkMeshTextureFormatEnum;
    DAT_14385ce80 = hkMeshTextureFilterModeEnum;
    DAT_14385cea8 = hkMeshTextureTextureUsageTypeEnum;
    return hkMeshTextureTextureUsageTypeEnum;
}
}   // namespace f4m_142b06120

// @f4 0x142b06140
// `dynamic initializer for 'hkMemoryMeshTextureClass''   hkmemorymeshtexturereflection.cpp:68
namespace f4m_142b06150 {
extern unsigned char hkMemoryMeshTexture_Members[];
extern unsigned char hkMeshTextureClass[];
extern unsigned char hkMemoryMeshTextureClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshTextureClass()
{
    hkClass_ctor(hkMemoryMeshTextureClass_f, "hkMemoryMeshTexture", hkMeshTextureClass, 48, 0, 0, 0, 0, hkMemoryMeshTexture_Members, 7, 0, 0, 0, 2);
}
}   // namespace f4m_142b06150

// @f4 0x142b061b0
// `dynamic initializer for 'hkMemoryMeshTextureTypeInfo''   hkmemorymeshtexturereflection.cpp:110
namespace f4m_142b061c0 {
void finishLoadedObjecthkMemoryMeshTexture_f(void* object);
void cleanupLoadedObjecthkMemoryMeshTexture_f(void* object);
void* getVtablehkMemoryMeshTexture_f();

struct TypeInfo_142b061c0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b061c0 hkMemoryMeshTextureTypeInfo_f;

void init_hkMemoryMeshTextureTypeInfo()
{
    void* classInfo = getVtablehkMemoryMeshTexture_f();
    hkMemoryMeshTextureTypeInfo_f.name = "hkMemoryMeshTexture";
    hkMemoryMeshTextureTypeInfo_f.scopedName = "!hkMemoryMeshTexture";
    hkMemoryMeshTextureTypeInfo_f.finishLoaded = finishLoadedObjecthkMemoryMeshTexture_f;
    hkMemoryMeshTextureTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkMemoryMeshTexture_f;
    hkMemoryMeshTextureTypeInfo_f.classInfo = classInfo;
    hkMemoryMeshTextureTypeInfo_f.size = 0x30;
}
}   // namespace f4m_142b061c0
