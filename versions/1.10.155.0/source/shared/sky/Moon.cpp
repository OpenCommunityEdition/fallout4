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

// @f4 0x140648540
// <lambda_d26ee4a9656af8fe633496af32fe8bb6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140648550 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d26ee4a9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140648550

// @f4 0x1406485c0
// <lambda_a28fefefeb0ad628488f4323b084a56c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406485d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a28fefef_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406485d0

// @f4 0x140648650
// <lambda_1e0d3821a2a6e2fbc7565b7dbbb0cd3d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140648660 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_1e0d3821_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140648660

// @f4 0x1406486a0
// <lambda_1e0d3821a2a6e2fbc7565b7dbbb0cd3d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406486b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1e0d3821(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406486b0

// @f4 0x140648720
// <lambda_4dbb3a105a0789cf0fb7d8229b2b189b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140648730 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4dbb3a10_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140648730

// @f4 0x140648740
// <lambda_4dbb3a105a0789cf0fb7d8229b2b189b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140648750 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_4dbb3a10(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140648750

// @f4 0x1406487a0
// NiBillboardNode::NiBillboardNode   nibillboardnode.inl:20
namespace f4m_1406487b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned short u140;
};

extern void* DAT_142cbf678[];
void NiNode_ctor(Object*, unsigned int);

Object* NiBillboardNode_ctor(Object* apThis)
{
	NiNode_ctor(apThis, 0);
	apThis->pVtable = DAT_142cbf678;
	apThis->u140 = 1;
	return apThis;
}
}   // namespace f4m_1406487b0

// @f4 0x140648800
// NiPointer<NiAlphaProperty>::operator=   nismartpointer.h:155
namespace f4m_140648810 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140648810

// @f4 0x140648840
// NiPointer<NiBillboardNode>::operator=   nismartpointer.h:155
namespace f4m_140648850 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140648850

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

// @f4 0x140648970
// NiBillboardNode::`scalar deleting destructor'
namespace f4m_140648980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiNode_dtor(void*, int);

void* NiBillboardNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140648980

// @f4 0x140648a20
// NiBillboardNode::GetRTTI   nibillboardnode.h:33
namespace f4m_140648a30 {
struct NiRTTI;
extern const NiRTTI NiBillboardNode_ms_RTTI;

class NiBillboardNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBillboardNode::GetRTTI() const
{
    return &NiBillboardNode_ms_RTTI;
}
}   // namespace f4m_140648a30

// @f4 0x140648a30
// Sky::GetStars   sky.h:449
namespace f4m_140648a40 {
struct UnkObject {
    uint64_t unk00;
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
    uint64_t unk70;
    void* unk78;
};

void* Sky_GetStars(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_140648a40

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

// @f4 0x140648b80
// TESClimate::GetTransTime   tesclimate.h:115
namespace f4m_140648b90 {
// Reasoned: byte i of the four at 0x80 (0 out of range).
struct FUN_140648b90_Object
{
    uint8_t TESClimate_GetTransTime(int32_t index) const;

    uint8_t unk00[0x80];
    uint8_t values[4]; // 0x80
};

uint8_t FUN_140648b90_Object::TESClimate_GetTransTime(int32_t index) const
{
    if ((uint32_t)index <= 3)
        return values[index];
    return 0;
}
}   // namespace f4m_140648b90

// @f4 0x140648ba0
// Stars::GetVisibility   stars.h:53
namespace f4m_140648bb0 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_140648bb0
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    float unk18;       // 18
};

float Stars_GetVisibility(UnkFloatSource_140648bb0* self)
{
    return self->unk18;
}
}   // namespace f4m_140648bb0

// @f4 0x140648bb0
// Sun::QSunAlphaTransTime   sun.h:113
namespace f4m_140648bc0 {
extern float DAT_1437191f8;

float Sun_QSunAlphaTransTime()
{
    return DAT_1437191f8;
}
}   // namespace f4m_140648bc0

// @f4 0x140648bc0
// Sun::QSunXExtreme   sun.h:114
namespace f4m_140648bd0 {
extern float DAT_143719210;

float Sun_QSunXExtreme()
{
    return DAT_143719210;
}
}   // namespace f4m_140648bd0

// @f4 0x140648bd0
// Sun::QSunYExtreme   sun.h:115
namespace f4m_140648be0 {
extern float DAT_143719228;

float Sun_QSunYExtreme()
{
    return DAT_143719228;
}
}   // namespace f4m_140648be0

// @f4 0x140648be0
// NiPointer<NiBillboardNode>::Release   nismartpointer.h:82
namespace f4m_140648bf0 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140648bf0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140648bf0 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_140648bf0* a_object);
};

void Object_140648bf0::NiPointer_Release(Inner_140648bf0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140648bf0

// @f4 0x140648c00
// NiAVObject::SetDisplayObject   niavobject.inl:428
namespace f4m_140648c10 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt108Mask20(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[33] |= 0x20;
    } else {
        fields[33] &= ~0x20;
    }
}
}   // namespace f4m_140648c10

// @f4 0x140648c20
// NiTFlags<unsigned short,NiBillboardNode>::SetField   niflags.h:33
namespace f4m_140648c30 {
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge_140648c30
{
public:
    BitFieldMerge_140648c30* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge_140648c30* BitFieldMerge_140648c30::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}
}   // namespace f4m_140648c30

// @f4 0x140648c40
// NiBillboardNode::SetField   nibillboardnode.h:37
namespace f4m_140648c50 {
uint64_t NiBillboardNode_SetField(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x140);
    *reinterpret_cast<uint16_t*>(arg1 + 0x140) = ((static_cast<uint16_t>(arg2) << static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg4)))) | ((~static_cast<uint16_t>(arg3)) & value1));
    return arg1;
}
}   // namespace f4m_140648c50

// @f4 0x140648c70
// NiBillboardNode::SetMode   nibillboardnode.inl:25
namespace f4m_140648c80 {
struct Object;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
};



void NiBillboardNode_SetMode(Object* apThis, unsigned short auiArg1)
{
	apThis->u140 = apThis->u140 & 0xfff8;
	apThis->u140 = apThis->u140 | (unsigned short)auiArg1;
}
}   // namespace f4m_140648c80

// @f4 0x140648c90
// NiAlphaProperty::SetNoSorter   nialphaproperty.inl:103
namespace f4m_140648ca0 {
// NiAlphaProperty_SetNoSorter: sets or clears flag 0x2000 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_140648ca0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void NiAlphaProperty_SetNoSorter(bool a_set);
};

void Object_140648ca0::NiAlphaProperty_SetNoSorter(bool a_set)
{
    if (a_set) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace f4m_140648ca0

// @f4 0x140648cb0
// BSSkyShaderProperty::SetSkyObjectType   bsskyshaderproperty.h:79
namespace f4m_140648cc0 {
struct Obj {
    char m_pad[0xa8];
    int m_value;
};

void BSSkyShaderProperty_SetSkyObjectType(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140648cc0

// @f4 0x1429da360
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429da370 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429da370

// @f4 0x142b70940
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70950 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b70950() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b70950
