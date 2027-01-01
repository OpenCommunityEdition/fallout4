#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140646ea0
// Moon::UpdatePhase   moon.cpp:453
namespace f4m_140646eb0 {
extern "C" uint32_t Calendar_GetDaysPassed(void* self);
extern "C" void* DAT_1458d0ac0;
extern "C" uint32_t Moon_eCurrentPhase;

struct Cls_140646eb0 {
    uint8_t unk00[0x40];
    uint8_t* ptr40;
};

extern "C" bool Moon_UpdatePhase(Cls_140646eb0* self)
{
    uint8_t* rax = self->ptr40;
    if (rax != nullptr) {
        uint8_t cl = rax[0x85];
        if ((cl & 0x3f) != 0) {
            uint32_t ebx = cl & 0x3f;
            uint32_t v = Calendar_GetDaysPassed(DAT_1458d0ac0);
            uint32_t q = v / (ebx * 8);
            uint32_t r = v % (ebx * 8);
            uint32_t res = r / ebx;
            if (res != Moon_eCurrentPhase) {
                Moon_eCurrentPhase = res;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140646eb0

// @f4 0x140646f10
// Moon::Moon   moon.cpp:59
namespace f4m_140646f20 {
struct MoonRef {
    virtual void destroy() = 0;
    virtual void deleteThis() throw() = 0;
    long references;
};
struct MoonSurface {
    MoonRef* ref;
    MoonSurface() : ref(0) {}
    void reset() {
        MoonRef* previous = ref;
        if (previous) {
            ref = 0;
            if (_InterlockedDecrement(&previous->references) == 0)
                previous->deleteThis();
        }
    }
};
enum MoonPhase { Full, ThreeWaning, HalfWaning, OneWaning, NewMoon, OneWaxing, HalfWaxing, ThreeWaxing };

struct PhasePath {
    void BSStringT_SPrintF(const char*, ...) throw();
    PhasePath() : text(0), length(0), capacity(0) {}
    char* text;
    unsigned short length, capacity;
};
extern const char DAT_142cbf650;
struct SkyObject;
extern void SkyObject_ctor(SkyObject*) throw();
struct SkyObject {
    const void* dispatch;
    SkyObject(const void* derivedDispatch) {
        SkyObject_ctor(this);
        dispatch = derivedDispatch;
    }
    void* skyNode;
};
// src: RTTI Moon
struct Moon : SkyObject {
    Moon(const char* name,
    float angleFadeStart, float angleFadeEnd, float shadowEarlyFade, float speed, float zOffset, unsigned size) throw();

    MoonSurface moonNode;
    MoonSurface surfaces[4];
    PhasePath phases[8];
    float angleFadeStart, angleFadeEnd, shadowEarlyFade, speed, zOffset;
    unsigned size, currentPhase;
};
extern __declspec(thread) unsigned etMemContextS;
struct MoonMemoryScope {
    unsigned previous;
    MoonMemoryScope() : previous(etMemContextS) { etMemContextS = 90; }
    ~MoonMemoryScope() { etMemContextS = previous; }
};

Moon::Moon(const char* name,
    float angleFadeStart, float angleFadeEnd, float shadowEarlyFade, float speed, float zOffset, unsigned size) throw()
    : SkyObject(&DAT_142cbf650)
{
    MoonMemoryScope scope;
    phases[NewMoon].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "new");
    phases[OneWaning].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "one_wan");
    phases[OneWaxing].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "one_wax");
    phases[HalfWaning].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "half_wan");
    phases[HalfWaxing].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "half_wax");
    phases[ThreeWaning].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "three_wan");
    phases[ThreeWaxing].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "three_wax");
    phases[Full].BSStringT_SPrintF("Data/Textures/Sky/%s_%s.dds", name, "full");
    this->angleFadeStart = angleFadeStart;
    this->angleFadeEnd = angleFadeEnd;
    this->shadowEarlyFade = shadowEarlyFade;
    this->speed = speed;
    this->zOffset = zOffset;
    this->size = size;
    surfaces[0].reset();
    surfaces[1].reset();
    surfaces[2].reset();
    surfaces[3].reset();
    currentPhase = 0;
}
}   // namespace f4m_140646f20

// @f4 0x140647220
// Moon::~Moon   moon.cpp:103
namespace f4m_140647230 {
struct Moon;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object10;

struct Moon
{
    void* m0;
    Object6* m8;
    Object10* m10;
    Object5* m18;
    Object4* m20;
    Object3* m28;
    Object2* m30;
    uint8_t pad38[0x80];
    uint8_t* strTextures;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0x1c];
    Object7* m28;
};

struct Object7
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
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void* vf61(void*);
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbf650[];
extern unsigned char DAT_1438cc980[];
void SkyObject_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void Moon_dtor(Moon* apThis)
{
    apThis->m0 = DAT_142cbf650;
    if (apThis->m30 != 0)
    {
        Object2* value = apThis->m30;
        apThis->m30 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object3* value3 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object4* value5 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object5* value7 = apThis->m18;
        apThis->m18 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m8->m28 != 0)
    {
        apThis->m8->m28->vf61(apThis->m8);
    }
    if (apThis->m8 != 0)
    {
        Object6* value10 = apThis->m8;
        apThis->m8 = 0;
        if (_InterlockedDecrement((long*)&value10->m8) == 0)
        {
            value10->vf1();
        }
    }
    uint8_t* cur = (uint8_t*)&apThis->strTextures;
    int count = 7;
    do
    {
        uint8_t* entry = cur - 0x10;
        void* value = *(void**)entry;
        if (value != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
            *(void**)entry = 0;
        }
        count--;
        cur = entry;
    } while (count >= 0);
    if (apThis->m30 != 0)
    {
        Object2* value21 = apThis->m30;
        if (_InterlockedDecrement((long*)&apThis->m30->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object3* value23 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value23->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object4* value25 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value25->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object5* value27 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value27->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object10* value29 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value29->vf1();
        }
    }
    SkyObject_dtor(apThis);
}
}   // namespace f4m_140647230

// @f4 0x140648390
// Moon::RemoveTextures   moon.cpp:474
namespace f4m_1406483a0 {
struct TypeNode_1406483a0 {
    uint64_t unk00;                             
    TypeNode_1406483a0* next;                   
};

extern TypeNode_1406483a0 BSSkyShaderProperty_ms_RTTI;

struct FixedString_1406483a0 {
    uint64_t unk00;
};

extern FixedString_1406483a0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint64_t QEmptyString_2_destroy_empty;

void BSFixedString_ctor(FixedString_1406483a0* destination, const char* text);
void atexit_f(void* target);
void BSFixedString_op_assign(void* destination, const FixedString_1406483a0* string);

struct RefObject_1406483a0 {
    virtual void unk00_1406483a0() = 0;
    virtual void release_1406483a0() = 0;
    long refCount;                              

    __forceinline void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            release_1406483a0();
    }
};

struct Holder_1406483a0 {
    virtual void unk00_1406483a0() = 0;
    virtual void unk08_1406483a0() = 0;
    virtual TypeNode_1406483a0* unk10_1406483a0() = 0;
    uint8_t unk08Data[0x78];                    
    RefObject_1406483a0* ref;                   
    uint8_t unk88[0x10];                        
    uint64_t unk98;                             
};

struct Intermediate_1406483a0 {
    uint8_t unk00[0x138];
    Holder_1406483a0* target;
};

struct Object_1406483a0 {
    uint8_t unk00[0x20];
    uint8_t pad20[0x8];
    Intermediate_1406483a0* primary;
    Intermediate_1406483a0* secondary;
};

static __forceinline bool IsMatchingType_1406483a0(Holder_1406483a0* holder)
{
    TypeNode_1406483a0* node = holder->unk10_1406483a0();
    while (node != 0) {
        if (node == &BSSkyShaderProperty_ms_RTTI)
            return true;
        node = node->next;
    }
    return false;
}

static __forceinline void EnsureMarkerString_1406483a0()
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
}

static __forceinline void ProcessHolder_1406483a0(Holder_1406483a0* holder)
{
    if (holder != 0) {
        Holder_1406483a0* selected = IsMatchingType_1406483a0(holder) ? holder : 0;
        if (selected != 0) {
            RefObject_1406483a0* ref = selected->ref;
            if (ref != 0) {
                selected->ref = 0;
                ref->DecRef();
            }
            EnsureMarkerString_1406483a0();
            BSFixedString_op_assign((FixedString_1406483a0*)&selected->unk98, &DAT_1458d4170);
        }
    }
}

// src: PC_PDB_2019 0x1406483a0
void Moon_RemoveTextures(Object_1406483a0* object)
{
    ProcessHolder_1406483a0(object->primary->target);
    ProcessHolder_1406483a0(object->secondary->target);
}
}   // namespace f4m_1406483a0

// @f4 0x140648910
// Moon::`scalar deleting destructor'
namespace f4m_140648920 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Moon_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Moon_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Moon_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140648920

// @f4 0x140648a40
// Sky::GetSunriseBegin   sky.h:706
namespace f4m_140648a50 {
extern "C" float DAT_1459db908;
extern "C" const float DAT_142c5b74c;

struct FUN_140648a50_Struct {
    uint8_t unk00[0x40];
    uint8_t* unk40;
    uint8_t unk48[0x394 - 0x48];
    uint32_t unk394;
};

extern "C" float Sky_GetSunriseBegin(FUN_140648a50_Struct* self)
{
    if ((self->unk394 & 0x200) != 0) {
        uint8_t* p = self->unk40;
        if (p != nullptr) {
            int32_t v = p[0x80];
            DAT_1459db908 = static_cast<float>(v) * DAT_142c5b74c;
            self->unk394 &= 0xFFFFFDFF;
        }
    }
    return DAT_1459db908;
}
}   // namespace f4m_140648a50

// @f4 0x140648a90
// Sky::GetSunriseEnd   sky.h:720
namespace f4m_140648aa0 {
// Settings block whose byte at 0x81 holds a level in sixths.
struct LevelSource
{
    uint8_t header[0x81];
    uint8_t level;  // 0x81
};

extern float DAT_1459db90c;  // cached level

// Owner of the level source; bit 10 of the flags marks the cached value stale.
struct LevelOwner
{
    uint8_t header[0x40];
    LevelSource* source;  // 0x40
    uint8_t pad48[0x34c];
    uint32_t flags;       // 0x394

    float Sky_GetSunriseEnd();
};

// Returns the cached level, refreshing it from the source when it is stale.
float LevelOwner::Sky_GetSunriseEnd()
{
    if ((flags & 0x400) && source)
    {
        DAT_1459db90c = source->level * 0.16666667f;
        flags &= ~0x400u;
    }
    return DAT_1459db90c;
}
}   // namespace f4m_140648aa0

// @f4 0x140648ae0
// Sky::GetSunsetBegin   sky.h:734
namespace f4m_140648af0 {
// Settings record; the level byte sits at 0x82.
struct LevelSettings
{
    uint8_t headerData[0x82];
    uint8_t level;  // 0x82
};

// Owner of the settings with a dirty flag (bit 11) for the cached value.
struct SettingsOwner
{
    uint8_t headerData[0x40];
    LevelSettings* settings;  // 0x40
    uint8_t pad48[0x34c];
    uint32_t flags;           // 0x394
};

extern float DAT_1459db910;

// Returns the cached level scale, recomputing it (level / 6) when marked dirty.
float Sky_GetSunsetBegin(SettingsOwner* owner)
{
    if ((owner->flags & 0x800) && owner->settings)
    {
        DAT_1459db910 = owner->settings->level * (1.0f / 6.0f);
        owner->flags &= ~0x800u;
    }
    return DAT_1459db910;
}
}   // namespace f4m_140648af0

// @f4 0x140648b30
// Sky::GetSunsetEnd   sky.h:748
namespace f4m_140648b40 {
extern float DAT_142c5b74c;
extern float DAT_1459db914;

// src: RTTI
struct ActorState
{
    uint8_t unk00[0x40];
    uint8_t* unk40;              
    uint8_t unk48[0x394 - 0x48];
    uint32_t flags;              
};

float Sky_GetSunsetEnd(ActorState* state)
{
    if ((state->flags & 0x1000) != 0 && state->unk40 != 0)
    {
        uint8_t value = state->unk40[0x83];
        DAT_1459db914 = (float)(int)value * DAT_142c5b74c;
        state->flags &= 0xffffefff;
    }
    return DAT_1459db914;
}
}   // namespace f4m_140648b40
