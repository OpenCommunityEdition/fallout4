#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3880
// finishLoadedObjecthkaBoneAttachment   hkaboneattachmentreflection.cpp:72
namespace f4m_1419b3890 {
extern uint8_t DAT_142dcc618;

struct BoneAttachment_1419b3890
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

void hkStringPtr_ctor(void* object, uint32_t value);

void finishLoadedObjecthkaBoneAttachment_f(BoneAttachment_1419b3890* attachment, uint32_t value)
{
    if (attachment == 0)
        return;
    void** vtableSlot = &attachment->vtable;
    BoneAttachment_1419b3890* self = attachment;
    *vtableSlot = &DAT_142dcc618;
    uint32_t arg = value;
    hkStringPtr_ctor((char*)self + 0x10, arg);
    hkStringPtr_ctor(&self->unk68, arg);
}
}   // namespace f4m_1419b3890

// @f4 0x1419b38d0
// cleanupLoadedObjecthkaBoneAttachment   hkaboneattachmentreflection.cpp:78
namespace f4m_1419b38e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaBoneAttachment_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b38e0

// @f4 0x1419b38e0
// getVtablehkaBoneAttachment   hkaboneattachmentreflection.cpp:82
namespace f4m_1419b38f0 {
// addr: 0x1419b38f0
// src: reasoned from hkaBoneAttachment load constructor

extern "C" const void* const DAT_142dcc618[];
extern void hkStringPtr_ctor(void* object, uint32_t flags);

struct hkaBoneAttachment_1419b38f0
{
    void* vtable;
    char pad0[0x08];
    char s1[8];
    char pad1[0x50];
    char s2[8];
    char pad2[0x10];
};

void* getVtablehkaBoneAttachment_f()
{
    hkaBoneAttachment_1419b38f0 obj;
    obj.vtable = (void*)DAT_142dcc618;
    hkStringPtr_ctor(&obj.s1, 0);
    hkStringPtr_ctor(&obj.s2, 0);
    return obj.vtable;
}
}   // namespace f4m_1419b38f0

// @f4 0x142ae49d0
// `dynamic initializer for 'hkaBoneAttachmentClass''   hkaboneattachmentreflection.cpp:62
namespace f4m_142ae49e0 {
extern unsigned char hkaBoneAttachmentClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaBoneAttachmentClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaBoneAttachmentClass()
{
    hkClass_ctor(hkaBoneAttachmentClass_f, "hkaBoneAttachment", hkReferencedObjectClass_f, 128, 0, 0, 0, 0, hkaBoneAttachmentClass_Members, 5, 0, 0, 0, 2);
}
}   // namespace f4m_142ae49e0

// @f4 0x142ae4a40
// `dynamic initializer for 'hkaBoneAttachmentTypeInfo''   hkaboneattachmentreflection.cpp:104
namespace f4m_142ae4a50 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkaBoneAttachmentTypeInfo_f;
void finishLoadedObjecthkaBoneAttachment_f(void* object, int finishing);
void cleanupLoadedObjecthkaBoneAttachment_2(void* object);
const void* getVtablehkaBoneAttachment_f();

void init_hkaBoneAttachmentTypeInfo()
{
    const void* vtable = getVtablehkaBoneAttachment_f();
    hkaBoneAttachmentTypeInfo_f.name = "hkaBoneAttachment";
    hkaBoneAttachmentTypeInfo_f.scopedName = "!hkaBoneAttachment";
    hkaBoneAttachmentTypeInfo_f.finish = finishLoadedObjecthkaBoneAttachment_f;
    hkaBoneAttachmentTypeInfo_f.cleanup = cleanupLoadedObjecthkaBoneAttachment_2;
    hkaBoneAttachmentTypeInfo_f.vtable = vtable;
    hkaBoneAttachmentTypeInfo_f.objectSize = 0x80;
}
}   // namespace f4m_142ae4a50
