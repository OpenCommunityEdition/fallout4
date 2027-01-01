#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1428be010
// BSMultiIndexTriShape::BSMultiIndexTriShape   bsmultiindextrishape.cpp:94
namespace f4m_1428be020 {
// src: PC_PDB_2019 0x1428be020 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14309c398[];
void BSTriShape_ctor(uint8_t*);

uint64_t BSMultiIndexTriShape_ctor(uint64_t a0)
{
    uint64_t t0;
    int32_t r1;
    BSTriShape_ctor((uint8_t*)a0);
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_14309c398;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x170) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x178) = 0;
    ((uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1c0))[0] = (uint64_t)0;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x1c8) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1cc) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1d4) = (uint64_t)0;
    ((uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1dc))[0] = (uint64_t)0;
    t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1c0);
    if ((t0 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1c0) = (uint64_t)0;
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x158) = (uint8_t)0x7;
    return a0;
}
}   // namespace f4m_1428be020

// @f4 0x1428be090
// BSMultiIndexTriShape::~BSMultiIndexTriShape   bsmultiindextrishape.cpp:107
namespace f4m_1428be0a0 {
extern "C" void* DAT_14309c398;
extern "C" char BSGraphics_gRenderer;
extern "C" void BSGraphics_Renderer_DecRef(void* a, void* b);
extern "C" void BSTriShape_dtor(void* self);

struct Ref_1428be0a0 {
    virtual void Unk00();
    virtual void Unk08();
    volatile long refCount;
};

struct Cls_1428be0a0 {
    void* vtable;
    uint8_t unk08[0x168];
    void* ptr170;
    uint8_t unk178[0x48];
    Ref_1428be0a0* ptr1c0;
};

extern "C" void BSMultiIndexTriShape_dtor(Cls_1428be0a0* self)
{
    void* p = self->ptr170;
    self->vtable = &DAT_14309c398;
    if (p != nullptr) {
        BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, p);
        self->ptr170 = nullptr;
    }
    Ref_1428be0a0* ref = self->ptr1c0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Unk08();
        }
    }
    BSTriShape_dtor(self);
}
}   // namespace f4m_1428be0a0

// @f4 0x1428be1b0
// BSMultiIndexTriShape::CloneAdditionalShaderProperty   bsmultiindextrishape.cpp:136
namespace f4m_1428be1c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(void*);
    int m8; // +0x8
    uint8_t padc[0x4c];
    Object6* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x138];
    Object4* m138; // +0x138
    uint8_t pad140[0x80];
    Object9* m1c0; // +0x1c0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
    uint8_t pad8[0x28];
    unsigned __int64 m30; // +0x30
    uint8_t pad38[0x20];
    Object5* m58; // +0x58
};

struct Object5
{
    uint8_t pad0[0x50];
    Object7* m50; // +0x50
};

struct Object6
{
    uint8_t pad0[0x50];
    Object8* m50; // +0x50
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1(void*);
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char BSLightingShaderProperty_ms_RTTI[];
Object2* NiObject_Clone(Object*);
void* BSShaderProperty_SetFlag(Object2*, int, bool);
void* BSShaderProperty_SetMaterial(Object2*, void*, unsigned char);

void BSMultiIndexTriShape_CloneAdditionalShaderProperty(Object3* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        void* result = apArg2->vf2(apArg2);
        void* value16 = apArg2;
        if (result == BSLightingShaderProperty_ms_RTTI)
        {
            Object2* result2 = (Object2*)NiObject_Clone(apArg2);
            BSShaderProperty_SetMaterial(result2, result2->m58, 1);
            void* value12 = apArg2;
            if (apArg1->m138 != 0)
            {
                void* result4 = apArg1->m138->vf2();
                void* value11 = apArg2;
                if (result4 == BSLightingShaderProperty_ms_RTTI)
                {
                    Object4* value5 = apArg1->m138;
                    BSShaderProperty_SetFlag(result2, 0x25, ((unsigned __int64)(apArg1->m138->m30 & 0x2000000000) > 0));
                    if (value5->m58->m50 != 0 && (void*)result2->m58->m50 != (void*)value5->m58->m50)
                    {
                        Object6* value7 = result2->m58;
                        void* value8 = value5->m58->m50;
                        Object8* value9 = result2->m58->m50;
                        _InterlockedIncrement((long*)&value5->m58->m50->m8);
                        value7->m50 = (Object8*)value8;
                        if (value9 != 0)
                        {
                            long count0 = _InterlockedDecrement((long*)&value9->m8);
                            if (count0 == 0)
                            {
                                value9->vf1(value8);
                            }
                        }
                    }
                    value11 = value5;
                }
                value12 = value11;
            }
            result2->vf42(apArg1);
            if ((void*)apArg1->m1c0 != (void*)result2)
            {
                Object9* value14 = apArg1->m1c0;
                _InterlockedIncrement((long*)&result2->m8);
                apArg1->m1c0 = (Object9*)result2;
                if (value14 != 0)
                {
                    if (_InterlockedDecrement((long*)&value14->m8) == 0)
                    {
                        value14->vf1();
                    }
                }
            }
            value16 = value12;
        }
    }
}
}   // namespace f4m_1428be1c0

// @f4 0x1428be4a0
// BSMultiIndexTriShape::`scalar deleting destructor'
namespace f4m_1428be4b0 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_14309c398[];struct Manager{void BSGraphics_Renderer_DecRef(void*);};extern Manager BSGraphics_gRenderer;struct Ref{virtual void v0();virtual void DeleteThis();long count;};struct Object{void* vtable;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* handle;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;Ref* reference;void BSTriShape_dtor();Object* BSMultiIndexTriShape_scalar_deleting_destructor(unsigned);};Object* Object::BSMultiIndexTriShape_scalar_deleting_destructor(unsigned flags){void* h=handle;vtable=DAT_14309c398;if(h){BSGraphics_gRenderer.BSGraphics_Renderer_DecRef(h);handle=0;}Ref* r=reference;if(r && !_InterlockedDecrement(&r->count))r->DeleteThis();BSTriShape_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,true);}return this;}
}   // namespace f4m_1428be4b0

// @f4 0x1428be580
// BSLightingShaderProperty::SetNormalTexture   bslightingshaderproperty.h:324
namespace f4m_1428be590 {
class RefObject_1428be590 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Data_1428be590 {
    char pad00[0x50];
    RefObject_1428be590* object;  // 50
};
struct Owner_1428be590 {
    char pad00[0x58];
    Data_1428be590* data;  // 58
};

// Sets the reference-counted object at +0x50 of the data.
void BSLightingShaderProperty_SetNormalTexture(Owner_1428be590* owner, RefObject_1428be590* object)
{
    Data_1428be590* data = owner->data;
    RefObject_1428be590* old = data->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        data->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1428be590

// @f4 0x142b4fa30
// `dynamic initializer for 'BSMultiIndexTriShape::ms_RTTI''   bsmultiindextrishape.cpp:32
namespace f4m_142b4fa40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiIndexTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiIndexTriShape type by name.  src: STRING "BSMultiIndexTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiIndexTriShape_ms_RTTI, "BSMultiIndexTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace f4m_142b4fa40
