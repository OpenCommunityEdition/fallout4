#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141defcf0
// finishLoadedObjecthkMeshTextureRawBufferDescriptor   hkmeshtexturereflection.cpp:119
namespace f4m_141defd00 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMeshTextureRawBufferDescriptor_f() {
}
}   // namespace f4m_141defd00

// @f4 0x141defd00
// cleanupLoadedObjecthkMeshTextureRawBufferDescriptor   hkmeshtexturereflection.cpp:125
namespace f4m_141defd10 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkMeshTextureRawBufferDescriptor_f() {
}
}   // namespace f4m_141defd10

// @f4 0x141defd10
// hkMeshTexture::RawBufferDescriptor::RawBufferDescriptor   hkmeshtexture.h:61
namespace f4m_141defd20 {
struct Obj_141defd20
{
    void* hkMeshTexture_RawBufferDescriptor_ctor();
};

void* Obj_141defd20::hkMeshTexture_RawBufferDescriptor_ctor()
{
    return this;
}
}   // namespace f4m_141defd20

// @f4 0x141defd20
// hkMeshTexture::RawBufferDescriptor::operator new   hkmeshtexture.h:52
namespace f4m_141defd30 {
// src: PC_PDB_2019 0x141defd30
namespace hkMeshTexture {
class RawBufferDescriptor {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hkMeshTexture::RawBufferDescriptor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141defd30

// @f4 0x142b057c0
// `dynamic initializer for 'hkMeshTextureClass''   hkmeshtexturereflection.cpp:159
namespace f4m_142b057d0 {
extern char hkMeshTextureEnums[];
extern char hkReferencedObjectClass_f[];
extern char hkMeshTextureClass_f[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkMeshTexture (hkClass_ctor).
void init_hkMeshTextureClass()
{
    hkClass_ctor(hkMeshTextureClass_f, "hkMeshTexture", hkReferencedObjectClass_f, 0x10, 0, 0, hkMeshTextureEnums, 3, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b057d0

// @f4 0x142b05820
// `dynamic initializer for 'hkMeshTextureRawBufferDescriptorClass''   hkmeshtexturereflection.cpp:109
namespace f4m_142b05830 {
extern unsigned char hkMeshTexture_RawBufferDescriptorClass_Members[];
extern unsigned char hkMeshTextureRawBufferDescriptorClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMeshTextureRawBufferDescriptorClass()
{
    hkClass_ctor(hkMeshTextureRawBufferDescriptorClass_f, "hkMeshTextureRawBufferDescriptor", 0, 16, 0, 0, 0, 0, hkMeshTexture_RawBufferDescriptorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b05830
