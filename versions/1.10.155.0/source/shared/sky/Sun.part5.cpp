#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406598d0
// Sun::GetSunOcclusionPercent   sun.cpp:576
namespace f4m_1406598e0 {
struct Object_1406598e0;
struct Object2_1406598e0;

struct Object_1406598e0
{
    uint8_t pad0[0x50];
    Object2_1406598e0* m50; // +0x50
};

struct Object2_1406598e0
{
    uint8_t pad0[0x60];
    float m60; // +0x60
};

extern __declspec(thread) int etMemContextS;

float Sun_GetSunOcclusionPercent(Object_1406598e0* apArg1)
{
    int value = etMemContextS;
    etMemContextS = 0x5a;
    if (apArg1->m50 != 0)
    {
        float value3 = apArg1->m50->m60;
        etMemContextS = value;
        return value3;
    }
    etMemContextS = value;
    return 0.0f;
}
}   // namespace f4m_1406598e0

// @f4 0x140659920
// Sun::CalcDirectionalAmbient   sun.cpp:636
namespace f4m_140659930 {
struct Color32_140659930 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;             
};

struct Float3_140659930 {
    float x;
    float y;
    float z;
};

void Sun_CalcDirectionalAmbient(Float3_140659930* out, const Float3_140659930* scale, const Color32_140659930* color)
{
    uint32_t packed = color->value;
    const float inv255 = 0.0078125f;

    out->x = (float)(packed >> 24) * scale->x * inv255;
    out->y = (float)((packed >> 16) & 0xFF) * scale->y * inv255;
    out->z = (float)((packed >> 8) & 0xFF) * scale->z * inv255;
}
}   // namespace f4m_140659930

// @f4 0x140659ac0
// Sun::~Sun   sun.cpp:87
namespace f4m_140659ad0 {
struct Sun;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Sun
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    Object3* m10; // +0x10
    Object4* m18; // +0x18
    Object5* m20; // +0x20
    Object6* m28; // +0x28
    Object7* m30; // +0x30
    Object8* m38; // +0x38
    Object9* m40; // +0x40
    uint8_t pad48[0x8];
    Object10* m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142cc02f0[];
void SkyObject_dtor(void*);

void Sun_dtor(Sun* apThis)
{
    apThis->m0 = DAT_142cc02f0;
    if (apThis->m8 != 0)
    {
        Object2* value = apThis->m8;
        apThis->m8 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value3 = apThis->m10;
        apThis->m10 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object4* value5 = apThis->m18;
        apThis->m18 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value7 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object6* value9 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value9->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value11 = apThis->m30;
        apThis->m30 = 0;
        if (_InterlockedDecrement((long*)&value11->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value13 = apThis->m38;
        apThis->m38 = 0;
        if (_InterlockedDecrement((long*)&value13->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value15 = apThis->m40;
        apThis->m40 = 0;
        if (_InterlockedDecrement((long*)&value15->m8) == 0)
        {
            value15->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value17 = apThis->m50;
        apThis->m50 = 0;
        if (_InterlockedDecrement((long*)&value17->m8) == 0)
        {
            value17->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value19 = apThis->m50;
        if (_InterlockedDecrement((long*)&apThis->m50->m8) == 0)
        {
            value19->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value21 = apThis->m40;
        if (_InterlockedDecrement((long*)&apThis->m40->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value23 = apThis->m38;
        if (_InterlockedDecrement((long*)&apThis->m38->m8) == 0)
        {
            value23->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value25 = apThis->m30;
        if (_InterlockedDecrement((long*)&apThis->m30->m8) == 0)
        {
            value25->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object6* value27 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value27->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value29 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value29->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object4* value31 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value31->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value33 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value33->vf1();
        }
    }
    SkyObject_dtor(apThis);
}
}   // namespace f4m_140659ad0

// @f4 0x14065b9c0
// Sun::RemoveTextures   sun.cpp:611
namespace f4m_14065b9d0 {
struct TypeNode_14065b9d0 {
    uint64_t unk00;                             
    TypeNode_14065b9d0* next;                   
};

extern TypeNode_14065b9d0 BSSkyShaderProperty_ms_RTTI;

struct FixedString_14065b9d0 {
    uint64_t unk00;
};

extern FixedString_14065b9d0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint64_t QEmptyString_2_destroy_empty;

void BSFixedString_ctor(FixedString_14065b9d0* destination, const char* text);
void atexit_f(void* target);
void BSFixedString_op_assign(void* destination, const FixedString_14065b9d0* string);

struct RefObject_14065b9d0 {
    virtual void unk00_14065b9d0() = 0;
    virtual void release_14065b9d0() = 0;
    long refCount;                              

    __forceinline void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            release_14065b9d0();
    }
};

struct Holder_14065b9d0 {
    virtual void unk00_14065b9d0() = 0;
    virtual void unk08_14065b9d0() = 0;
    virtual TypeNode_14065b9d0* unk10_14065b9d0() = 0;
    uint8_t unk08Data[0x78];                    
    RefObject_14065b9d0* ref;                   
    uint8_t unk88[0x10];                        
    uint64_t unk98;                             
};

struct Intermediate_14065b9d0 {
    uint8_t unk00[0x138];
    Holder_14065b9d0* target;
};

struct Object_14065b9d0 {
    uint8_t unk00[0x20];
    Intermediate_14065b9d0* primary;
    uint8_t pad28[0x8];
    Intermediate_14065b9d0* secondary;
};

static __forceinline bool IsMatchingType_14065b9d0(Holder_14065b9d0* holder)
{
    TypeNode_14065b9d0* node = holder->unk10_14065b9d0();
    while (node != 0) {
        if (node == &BSSkyShaderProperty_ms_RTTI)
            return true;
        node = node->next;
    }
    return false;
}

static __forceinline void EnsureMarkerString_14065b9d0()
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
}

static __forceinline void ProcessHolder_14065b9d0(Holder_14065b9d0* holder)
{
    if (holder != 0) {
        Holder_14065b9d0* selected = IsMatchingType_14065b9d0(holder) ? holder : 0;
        if (selected != 0) {
            RefObject_14065b9d0* ref = selected->ref;
            if (ref != 0) {
                selected->ref = 0;
                ref->DecRef();
            }
            EnsureMarkerString_14065b9d0();
            BSFixedString_op_assign((FixedString_14065b9d0*)&selected->unk98, &DAT_1458d4170);
        }
    }
}

void Sun_RemoveTextures(Object_14065b9d0* object)
{
    ProcessHolder_14065b9d0(object->primary->target);
    ProcessHolder_14065b9d0(object->secondary->target);
}
}   // namespace f4m_14065b9d0

// @f4 0x14065bee0
// Sun::`scalar deleting destructor'
namespace f4m_14065bef0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Sun_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Sun_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Sun_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14065bef0

// @f4 0x1429dbb50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429dbb60 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429dbb60

// @f4 0x142b717b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b717c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b717c0
