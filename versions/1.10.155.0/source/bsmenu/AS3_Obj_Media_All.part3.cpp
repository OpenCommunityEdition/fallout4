#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1423ba9e0
// Scaleform::GFx::AS3::Instances::fl_media::ID3Info::ID3Info   as3_obj_media_id3info.cpp:44
namespace f4m_1423ba9f0 {
extern "C" void fl_Object_ctor_3(void* self);
extern "C" float DAT_142f06d10;

struct Cls_1423ba9f0 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

struct RefCounted_1423ba9f0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls_1423ba9f0* fl_media_ID3Info_ctor_3(Cls_1423ba9f0* self)
{
    fl_Object_ctor_3(self);
    self->vtable = &DAT_142f06d10;

    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    void* p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk40 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk48 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk50 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk58 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk60 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk68 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk70 = p;
    ++reinterpret_cast<RefCounted_1423ba9f0*>(p)->refCount;

    return self;
}
}   // namespace f4m_1423ba9f0

// @f4 0x1423baff0
// Scaleform::GFx::AS3::Instances::fl_media::ID3Info::~ID3Info
namespace f4m_1423bb000 {
struct CountedRep {
    void* field00;
    void* field08;
    void* field10;
    int32_t refCount;
};

struct HolderOfReps {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    CountedRep* rep40;
    CountedRep* rep48;
    CountedRep* rep50;
    CountedRep* rep58;
    CountedRep* rep60;
    CountedRep* rep68;
    CountedRep* rep70;
};

void GFx_ASStringNode_ReleaseNode(CountedRep* rep);
void AS3_Instance_dtor(HolderOfReps* self);

void fl_media_ID3Info_dtor_2(HolderOfReps* self)
{
    {
        CountedRep* rep = self->rep70;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep68;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep60;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep58;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep50;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep48;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep40;
        if (--rep->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    AS3_Instance_dtor(self);
}
}   // namespace f4m_1423bb000

// @f4 0x1423bb4b0
// Scaleform::GFx::AS3::Instances::fl_media::ID3Info::`scalar deleting destructor'
namespace f4m_1423bb4c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void fl_media_ID3Info_dtor_2(void* apThis);

void* fl_media_ID3Info_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_media_ID3Info_dtor_2(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb4c0

// @f4 0x142b335a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b335b0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b335b0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b335b0
