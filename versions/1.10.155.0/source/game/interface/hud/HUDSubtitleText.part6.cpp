#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140ad5a90
// HUDSubtitleText::SetColor   hudsubtitletext.cpp:144
namespace f4m_140ad5aa0 {
extern "C" void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* self, int a, float b);
extern "C" void BSGFxShaderFXTarget_SetUseAlphaForDropshadow(void* self, bool a);
extern "C" void BSGFxShaderFXTarget_CreateAndSetFiltersToColor(void* self, int a, int b, int c, float d);
extern "C" float DAT_142c48d60;
extern "C" int DAT_14377bb60;
extern "C" int DAT_14377bb48;
extern "C" int DAT_14377bb30;

struct Cls_140ad5aa0 {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0xb0];
    uint8_t unk_1a8[0x8];
};

extern "C" void HUDSubtitleText_SetColor(Cls_140ad5aa0* self)
{
    float f = DAT_142c48d60;
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(&self->unk_f8, 2, f);
    BSGFxShaderFXTarget_SetUseAlphaForDropshadow(&self->unk_f8, true);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor(&self->unk_1a8, DAT_14377bb30, DAT_14377bb48, DAT_14377bb60, f);
    BSGFxShaderFXTarget_SetUseAlphaForDropshadow(&self->unk_1a8, true);
}
}   // namespace f4m_140ad5aa0

// @f4 0x140ad5b20
// `anonymous namespace'::GetDefaultFontSize   hudsubtitletext.cpp:34
namespace f4m_140ad5b30 {
struct Value_140ad5b30
{
    void* value;                      
    uint32_t flags;                   
    uint32_t unk0C;                   
    void* object;                     
    uint64_t unk18;                   
};

struct Host_140ad5b30
{
    uint64_t unk00;                   
    Value_140ad5b30 element;          
};

struct Locals_140ad5b30
{
    Value_140ad5b30 format;           
    Value_140ad5b30 copy;             
    Value_140ad5b30 scratch;          
};

extern char DAT_142d19c10[];
extern char DAT_142d19c24[];

extern "C" Value_140ad5b30* BSGFxObject_GetMember(Value_140ad5b30* parent, Value_140ad5b30& out, const char* name);
extern "C" void BSGFxObject_ctor(Value_140ad5b30* dest, Value_140ad5b30* src);
extern "C" void Value_ObjectInterface_ObjectRelease(void* first, Value_140ad5b30* value, void* third);
extern "C" int BSGFxObject_GetMemberUInt(Value_140ad5b30* value, const char* name);
extern "C" void BSTArray_dtor(void* out);

int GetDefaultFontSize_f(Host_140ad5b30* host)
{
    Locals_140ad5b30 locals;

    BSGFxObject_ctor(&locals.copy, BSGFxObject_GetMember(&host->element, locals.format, DAT_142d19c10));

    bool formatEnabled = (locals.format.flags >> 6) & 1;
    if (formatEnabled)
        Value_ObjectInterface_ObjectRelease(locals.format.value, &locals.format, locals.format.object);

    int result = BSGFxObject_GetMemberUInt(&locals.copy, DAT_142d19c24);

    BSTArray_dtor(&locals.scratch);

    bool copyEnabled = (locals.copy.flags >> 6) & 1;
    if (copyEnabled)
        Value_ObjectInterface_ObjectRelease(locals.copy.value, &locals.copy, locals.copy.object);

    return result;
}
}   // namespace f4m_140ad5b30

// @f4 0x140ad5bd0
// <lambda_163d97e3ed43165299f23cec6b1fae9b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ad5be0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_163d97e3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ad5be0

// @f4 0x140ad5c50
// <lambda_d050b2524d7c0ad1544af6f2c732dd2a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ad5c60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d050b252_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ad5c60

// @f4 0x140ad5ce0
// <lambda_d75a317295448d52b87aabbda8fcc0f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ad5cf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d75a3172_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ad5cf0

// @f4 0x140ad5d30
// <lambda_d75a317295448d52b87aabbda8fcc0f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ad5d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d75a3172(ManagedObject* const& object)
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
}   // namespace f4m_140ad5d40

// @f4 0x140ad5db0
// <lambda_efdf427dfbcb114234074d54a9592827>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ad5dc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_efdf427d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ad5dc0

// @f4 0x140ad5dd0
// <lambda_efdf427dfbcb114234074d54a9592827>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ad5de0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_efdf427d(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ad5de0

// @f4 0x140ad5e80
// Find<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDSubtitleDispla   bstarrayalg.h:197
namespace f4m_140ad5e90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5e90

// @f4 0x140ad5ed0
// Find<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *>   bstarrayalg.h:220
namespace f4m_140ad5ee0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5ee0

// @f4 0x140ad5f20
// Find<BSTEventSink<HUDSubtitleDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTEventSink<HUDSubtitleDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDSubtitleDisplayEve   bstarrayalg.h:197
namespace f4m_140ad5f30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5f30

// @f4 0x140ad5f70
// Find<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDSubtitleDisplayEvent> *>   bstarrayalg.h:220
namespace f4m_140ad5f80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5f80

// @f4 0x140ad5fc0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140ad5fd0 {
extern unsigned char DAT_145a66970[];
extern void* DAT_145a66960;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a66960 == 0)
    {
        DAT_145a66960 = BSTGlobalEvent_EventSource_ctor(DAT_145a66970, apArg1);
    }
}
}   // namespace f4m_140ad5fd0

// @f4 0x140ad5ff0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140ad6000 {
extern unsigned char DAT_145a669e0[];
extern void* DAT_145a66968;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a66968 == 0)
    {
        DAT_145a66968 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a669e0, apArg1);
    }
}
}   // namespace f4m_140ad6000

// @f4 0x140ad6020
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleD   bstsingleton.h:111
namespace f4m_140ad6030 {
extern unsigned char DAT_145a66970[];
extern void* DAT_145a66960;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a66960 == 0)
    {
        DAT_145a66960 = BSTGlobalEvent_EventSource_ctor(DAT_145a66970, apArg1);
    }
}
}   // namespace f4m_140ad6030

// @f4 0x140ad6050
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent> > > >::InitSDM<BSTGlobalEvent::   bstsingleton.h:111
namespace f4m_140ad6060 {
extern unsigned char DAT_145a669e0[];
extern void* DAT_145a66968;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a66968 == 0)
    {
        DAT_145a66968 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a669e0, apArg1);
    }
}
}   // namespace f4m_140ad6060

// @f4 0x140ad6080
// BSGFxObject::InvokeAndReturnT<Scaleform::GFx::Value>   bsgfxobject.h:193
namespace f4m_140ad6090 {
namespace Scaleform
{
namespace GFx
{

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    uint64_t mValue;
    uint64_t DataAux;
};

}
}

struct UsesBSGFXFunctionHandler
{
    uint64_t data20;
    uint64_t data28;
    uint64_t data30;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Value InvokeAndReturnT(const char* apMemberName);
};

extern "C" void BSTArray_dtor(void* array);
extern "C" void Value_ObjectInterface_ObjectAddRef(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void Value_ObjectInterface_ObjectRelease(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void BSGFxObject_ctor_2(Scaleform::GFx::Value* value);
extern "C" bool BSGFxObject_Invoke(BSGFxObject* obj, const char* memberName, Scaleform::GFx::Value* value);

// src: PC_PDB_2019 0x140ad6090
Scaleform::GFx::Value BSGFxObject::InvokeAndReturnT(const char* apMemberName)
{
    Scaleform::GFx::Value gfxReturn;
    uint8_t reserved[0x20];
    BSGFxObject_ctor_2(&gfxReturn);
    BSGFxObject_Invoke(this, apMemberName, &gfxReturn);

    Scaleform::GFx::Value result;
    uint32_t type = gfxReturn.Type;
    uint64_t value = gfxReturn.mValue;
    uint64_t dataAux = gfxReturn.DataAux;

    result.Type = type;
    result.pObjectInterface = nullptr;
    result.mValue = value;
    result.DataAux = dataAux;

    uint32_t flags = type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        result.pObjectInterface = gfxReturn.pObjectInterface;
        Value_ObjectInterface_ObjectAddRef(gfxReturn.pObjectInterface, &result, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    BSTArray_dtor(reserved);

    flags = gfxReturn.Type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        Value_ObjectInterface_ObjectRelease(gfxReturn.pObjectInterface, &gfxReturn, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    return result;
}
}   // namespace f4m_140ad6090

// @f4 0x140ad6200
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDSubtitleD   bstarrayalg.h:305
namespace f4m_140ad6210 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent* a, const BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*& key, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad6210

// @f4 0x140ad6260
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *>   bstarrayalg.h:310
namespace f4m_140ad6270 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad6270

// @f4 0x140ad62c0
// IsInArray<BSTEventSink<HUDSubtitleDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTEventSink<HUDSubtitleDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDSubtitleDispl   bstarrayalg.h:305
namespace f4m_140ad62d0 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTEventSink<HUDSubtitleDisplayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDSubtitleDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDSubtitleDisplayEvent* a, const BSTEventSinkHUDSubtitleDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkHUDSubtitleDisplayEvent*& key, BSTEventSinkHUDSubtitleDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDSubtitleDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad62d0

// @f4 0x140ad6320
// IsInArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDSubtitleDisplayEvent> *>   bstarrayalg.h:310
namespace f4m_140ad6330 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkHUDSubtitleDisplayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDSubtitleDisplayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad6330

// @f4 0x140ad6380
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >   bstglobalevent.h:86
namespace f4m_140ad6390 {
struct Manager140ad6390 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad6390 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad6390* DAT_145a66960;
extern Source140ad6390* DAT_1458cec18;
extern char DAT_145a66970[];
Manager140ad6390* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140ad6390* manager = DAT_145a66960;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a66970, DAT_1458cec18->data);
        DAT_145a66960 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140ad6390

// @f4 0x140ad63d0
// BSTGlobalEvent::Notify<ShowingLongSubtitleEvent>   bstglobalevent.h:86
namespace f4m_140ad63e0 {
struct Manager140ad63e0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad63e0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad63e0* DAT_145a60a38;
extern Source140ad63e0* DAT_1458cec18;
extern char DAT_145a60a50[];
Manager140ad63e0* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* source);
void BSTEventSource_Notify_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_2(void* item)
{
    Manager140ad63e0* manager = DAT_145a60a38;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_3(DAT_145a60a50, DAT_1458cec18->data);
        DAT_145a60a38 = manager;
    }
    BSTEventSource_Notify_2(manager->items, item);
}
}   // namespace f4m_140ad63e0

// @f4 0x140ad6420
// BSTGlobalEvent::Notify<ShowingWideSubtitleEvent>   bstglobalevent.h:86
namespace f4m_140ad6430 {
struct Manager140ad6430 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad6430 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad6430* DAT_145a601c0;
extern Source140ad6430* DAT_1458cec18;
extern char DAT_145a60240[];
Manager140ad6430* BSTGlobalEvent_EventSource_ctor_4(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140ad6430* manager = DAT_145a601c0;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_4(DAT_145a60240, DAT_1458cec18->data);
        DAT_145a601c0 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140ad6430

// @f4 0x140ad6470
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> >   bstglobalevent.h:58
namespace f4m_140ad6480 {
struct Manager140ad6480 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad6480 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad6480* DAT_145a60a40;
extern Source140ad6480* DAT_1458cec18;
extern char DAT_145a60ac0[];
Manager140ad6480* BSTGlobalEvent_EventSource_ctor_5(void* storage, void* source);
void BSTEventSource_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink(void* item)
{
    Manager140ad6480* manager = DAT_145a60a40;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_5(DAT_145a60ac0, DAT_1458cec18->data);
        DAT_145a60a40 = manager;
    }
    BSTEventSource_RegisterSink(manager->items, item);
}
}   // namespace f4m_140ad6480

// @f4 0x140ad65c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ad65d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ad65d0

// @f4 0x140ad65e0
// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ad65f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ad65f0

// @f4 0x140ad6690
// BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >   bstevent.h:126
namespace f4m_140ad66a0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AD66A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AD66A0();
};

// Starts unlocked with empty lists.
LockedLists140AD66A0::LockedLists140AD66A0() : flag(false)
{
}
}   // namespace f4m_140ad66a0

// @f4 0x140ad6700
// BSTEventSource<HUDSubtitleDisplayEvent>::BSTEventSource<HUDSubtitleDisplayEvent>   bstevent.h:126
namespace f4m_140ad6710 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AD6710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AD6710();
};

// Starts unlocked with empty lists.
LockedLists140AD6710::LockedLists140AD6710() : flag(false)
{
}
}   // namespace f4m_140ad6710

// @f4 0x140ad6770
// BSTOptional<HUDSubtitleDisplayData>::BSTOptional<HUDSubtitleDisplayData>   bstoptional.h:142
namespace f4m_140ad6780 {
// src: reasoned name. An optional pair of strings: both strings and whether there are any (+0x10).
struct OptionalStringPairCopy {
    void* first;   // 00
    void* second;  // 08
    bool present;  // 10
};

void BSFixedStringCS_ctor(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of an optional's copy constructor, written out as a free function). Copies both
// strings when the other has a value; returns the copy.
OptionalStringPairCopy* BSTOptional_ctor(OptionalStringPairCopy* optional, const OptionalStringPairCopy* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedStringCS_ctor(&optional->first, &other->first);
        BSFixedStringCS_ctor(&optional->second, &other->second);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140ad6780

// @f4 0x140ad68a0
// BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTValueEventSink<HUDSubtitleDisplayEvent>   bstvalueevent.h:192
namespace f4m_140ad68b0 {
// vtable of BSTValueEventSink<HUDSubtitleDisplayEvent> (src: RTTI)
extern const void* const DAT_142d19a68[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ad68b0 {
    const void* const* vtable;
    SinkVtableSlot140ad68b0() : vtable(DAT_142d19a68) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ad68b0 {
    bool value;
    SinkFlag140ad68b0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ad68b0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ad68b0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDSubtitleDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDSubtitleDisplayEvent {
public: // members
    BSTValueEventSink_HUDSubtitleDisplayEvent();

    SinkVtableSlot140ad68b0 vtable;
    uint8_t value[16];
    SinkFlag140ad68b0 hasValue;
    uint8_t pad19[7];
    SinkFlag140ad68b0 pending;
    uint8_t pad21[7];
    SinkLock140ad68b0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a66968;
extern char* DAT_145a66960;
extern uint8_t DAT_145a669e0[];
extern uint8_t DAT_145a66970[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_2(void* source, BSTValueEventSink_HUDSubtitleDisplayEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_HUDSubtitleDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDSubtitleDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDSubtitleDisplayEvent::BSTValueEventSink_HUDSubtitleDisplayEvent()
{
    char* source = DAT_145a66968;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_2(DAT_145a669e0, DAT_1458cec18 + 0x10);
        DAT_145a66968 = source;
    }
    BSTEventSource_RegisterSink_2(source + 0x10, this);
    BSTValueEventSink_HUDSubtitleDisplayEvent* self = this;
    char* requests = DAT_145a66960;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor(DAT_145a66970, DAT_1458cec18 + 0x10);
        DAT_145a66960 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140ad68b0

// @f4 0x140ad6950
// BSTValueEventSource<ShowingLongSubtitleEvent>::BSTValueEventSource<ShowingLongSubtitleEvent>   bstvalueevent.h:332
namespace f4m_140ad6960 {
// The event type the source holds.  src: RTTI
class ShowingLongSubtitleEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a60a40;
extern char DAT_145a60ac0;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor_5(void* storage, void* key);
void BSTEventSource_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<ShowingLongSubtitleEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ShowingLongSubtitleEvent>::BSTValueEventSource(const ShowingLongSubtitleEvent& initial)
    : current(initial)
{
    if (!DAT_145a60a40)
        DAT_145a60a40 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a60ac0, DAT_1458cec18->key);
    BSTEventSource_RegisterSink(DAT_145a60a40->dispatcher, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140ad6960

// @f4 0x140ad69d0
// BSTValueEventSource<ShowingWideSubtitleEvent>::BSTValueEventSource<ShowingWideSubtitleEvent>   bstvalueevent.h:332
namespace f4m_140ad69e0 {
// The event type the source holds.  src: RTTI
class ShowingWideSubtitleEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a601c8;
extern char DAT_145a602b0;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor_6(void* storage, void* key);
void BSTEventSource_RegisterSink_3(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent_2(BSTValueEventSource<ShowingWideSubtitleEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ShowingWideSubtitleEvent>::BSTValueEventSource(const ShowingWideSubtitleEvent& initial)
    : current(initial)
{
    if (!DAT_145a601c8)
        DAT_145a601c8 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a602b0, DAT_1458cec18->key);
    BSTEventSource_RegisterSink_3(DAT_145a601c8->dispatcher, this);
    BSTValueEventSource_BroadcastEvent_2(this);
}
}   // namespace f4m_140ad69e0

// @f4 0x140ad6bc0
// BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140ad6bd0 {
// src: reasoned name. An optional pair of strings (flag at +0x10) followed by a byte at +0x18.
struct OptionalStringPairWithByte {
    void* first;      // 00
    void* second;     // 08
    bool present;     // 10
    char unk11[7];    // 11
    uint8_t trailing; // 18
};

void BSFixedStringCS_ctor(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings when
// the other has a value, then the trailing byte; returns the copy.
OptionalStringPairWithByte* BSTValueEventSink_BSTEventValueData_ctor(OptionalStringPairWithByte* optional, const OptionalStringPairWithByte* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedStringCS_ctor(&optional->first, &other->first);
        BSFixedStringCS_ctor(&optional->second, &other->second);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140ad6bd0

// @f4 0x140ad6c20
// HUDSubtitleDisplayData::HUDSubtitleDisplayData
namespace f4m_140ad6c30 {
void BSFixedStringCS_ctor(NiObject* object1, NiObject* object2);

NiObject* HUDSubtitleDisplayData_ctor(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_ctor(object1, object2);
    BSFixedStringCS_ctor(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140ad6c30

// @f4 0x140ad6c90
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ad6ca0 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ad6ca0

// @f4 0x140ad6cd0
// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ad6ce0 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ad6ce0

// @f4 0x140ad6da0
// BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >
namespace f4m_140ad6db0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ad6db0

// @f4 0x140ad6e40
// BSTEventSource<HUDSubtitleDisplayEvent>::~BSTEventSource<HUDSubtitleDisplayEvent>
namespace f4m_140ad6e50 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ad6e50

// @f4 0x140ad6ee0
// BSTOptional<HUDSubtitleDisplayData>::~BSTOptional<HUDSubtitleDisplayData>   bstoptional.h:178
namespace f4m_140ad6ef0 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140ad6ef0

// @f4 0x140ad6fd0
// BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource<ShowingLongSubtitleEvent>   bstvalueevent.h:343
namespace f4m_140ad6fe0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingLongSubtitleEvent): the event; its value is one byte.
class ShowingLongSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingLongSubtitleEvent>>* DAT_145a60a40;  // where requests come from

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<ShowingLongSubtitleEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource()
{
    if (DAT_145a60a40) {
        BSTEventSource_UnregisterSink(DAT_145a60a40->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingLongSubtitleEvent>'s destructor, written out as a free function).
void BSTValueEventSource_dtor(BSTValueEventSource<ShowingLongSubtitleEvent>* source)
{
    source->BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140ad6fe0

// @f4 0x140ad7060
// BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource<ShowingWideSubtitleEvent>   bstvalueevent.h:343
namespace f4m_140ad7070 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingWideSubtitleEvent>>* DAT_145a601c8;  // where requests come from

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent_2(BSTValueEventSource<ShowingWideSubtitleEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource()
{
    if (DAT_145a601c8) {
        BSTEventSource_UnregisterSink_2(DAT_145a601c8->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent_2(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingWideSubtitleEvent>'s destructor, written out as a free function).
void BSTValueEventSource_dtor_2(BSTValueEventSource<ShowingWideSubtitleEvent>* source)
{
    source->BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140ad7070

// @f4 0x140ad70f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::~EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >
namespace f4m_140ad7100 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66960;

struct EventSource140ad7100 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ad7100::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a66960 = NULL;
}
}   // namespace f4m_140ad7100

// @f4 0x140ad7120
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::~EventSource<HUDSubtitleDisplayEvent>
namespace f4m_140ad7130 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66968;

struct EventSource140ad7130 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ad7130::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a66968 = NULL;
}
}   // namespace f4m_140ad7130

// @f4 0x140ad7150
// BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140ad7160 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEventSink_BSTEventValueData_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140ad7160

// @f4 0x140ad7180
// HUDSubtitleDisplayData::~HUDSubtitleDisplayData
namespace f4m_140ad7190 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedStringCS_dtor(Object* obj);

void HUDSubtitleDisplayData_dtor(Object* obj)
{
    BSFixedStringCS_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedStringCS_dtor(obj);
}
}   // namespace f4m_140ad7190

// @f4 0x140ad7270
// BSTOptional<HUDSubtitleDisplayData>::operator=   bstoptional.h:200
namespace f4m_140ad7280 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringPair {
    void* first;   // 00 (a BSFixedString)
    void* second;  // 08 (a BSFixedString)
};

void BSFixedStringCS_op_assign(void* string, const void* other);  // BSFixedString::operator=
void BSFixedStringCS_ctor(void* string, const void* other);  // BSFixedString's copy constructor
void BSFixedStringCS_dtor(void* string);                     // BSFixedString's destructor

// src: reasoned name. An optional pair of strings: the value and whether there is one.
struct OptionalStringPair {
    PooledStringPair value;  // 00
    bool present;            // 10
};

// src: reasoned name (the copy assignment of an optional two-string event value, one instance of the template).
// Copies or constructs both strings from the other value, or destroys them (second first) when the other is
// empty; returns this.
OptionalStringPair* BSTOptional_op_assign(OptionalStringPair* self, const OptionalStringPair* other)
{
    if (other != self) {
        if (other->present) {
            if (self->present) {
                BSFixedStringCS_op_assign(&self->value.first, &other->value.first);
                BSFixedStringCS_op_assign(&self->value.second, &other->value.second);
            } else {
                BSFixedStringCS_ctor(&self->value.first, &other->value.first);
                BSFixedStringCS_ctor(&self->value.second, &other->value.second);
                self->present = true;
            }
        } else if (self->present) {
            BSFixedStringCS_dtor(&self->value.second);
            BSFixedStringCS_dtor(&self->value.first);
            self->present = false;
        }
    }
    return self;
}
}   // namespace f4m_140ad7280

// @f4 0x140ad7300
// HUDSubtitleDisplayData::operator=
namespace f4m_140ad7310 {
void BSFixedStringCS_op_assign(NiObject* object1, NiObject* object2);

NiObject* HUDSubtitleDisplayData_op_assign(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_op_assign(object1, object2);
    BSFixedStringCS_op_assign(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140ad7310

// @f4 0x140ad7410
// BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::`scalar deleting destructor'
namespace f4m_140ad7420 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19a80[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d19a80;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ad7420

// @f4 0x140ad7460
// BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::`scalar deleting destructor'
namespace f4m_140ad7470 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19ab0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d19ab0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ad7470

// @f4 0x140ad74b0
// BSTEventSink<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
namespace f4m_140ad74c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDSubtitleDisplayEvent;

// src: RTTI (BSTEventSink<HUDSubtitleDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<HUDSubtitleDisplayEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ad74c0

// @f4 0x140ad75b0
// BSTValueEventSource<ShowingLongSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140ad75c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ad75c0

// @f4 0x140ad7610
// BSTValueEventSource<ShowingWideSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140ad7620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ad7620

// @f4 0x140ad7670
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140ad7680 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a66960;

struct EventSource140ad7680 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140ad7680* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140ad7680* EventSource140ad7680::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a66960 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140ad7680

// @f4 0x140ad76e0
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
namespace f4m_140ad76f0 {
extern void* DAT_145a66968;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDSubtitleDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDSubtitleDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66968 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ad76f0

// @f4 0x140ad7750
// HUDSubtitleDisplayData::`scalar deleting destructor'
namespace f4m_140ad7760 {
// HUDSubtitleDisplayData_scalar_deleting_destructor  // src: reasoned name from the call pattern (unregister/lock release)
void BSFixedStringCS_dtor(void* object);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

struct TaskObject {
    int unk00;
    int unk04;
    int unk08;
};

TaskObject* HUDSubtitleDisplayData_scalar_deleting_destructor(TaskObject* self, int flags)
{
    BSFixedStringCS_dtor(&self->unk08);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140ad7760

// @f4 0x140ad77c0
// HUDSubtitleText::`scalar deleting destructor'
namespace f4m_140ad77d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDSubtitleText_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDSubtitleText_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDSubtitleText_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ad77d0

// @f4 0x140ad7820
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140ad7830 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ad7830

// @f4 0x140ad7880
// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140ad7890 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ad7890

// @f4 0x140ad78e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ad78f0 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad78f0

// @f4 0x140ad7920
// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ad7930 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDSubtitleDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad7930

// @f4 0x140ad7960
// BSTValueEventSource<ShowingLongSubtitleEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140ad7970 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a60a38;
extern char DAT_145a60a50;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_3(void* table, char* name);
void BSTEventSource_Notify_2(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a60a38)
            DAT_145a60a38 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60a50, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_2(&DAT_145a60a38->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a60a38)
            DAT_145a60a38 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60a50, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_2(&DAT_145a60a38->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140ad7970

// @f4 0x140ad7a30
// BSTValueEventSource<ShowingWideSubtitleEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140ad7a40 {
// BSTOptional<bool>  // src: PDB 1.10.155
struct BSTOptionalBool {
    char value;      // +0x00
    bool hasValue;   // +0x01
};

// ShowingWideSubtitleEvent : BSTValueEvent<bool>  // src: PDB 1.10.155
struct ShowingWideSubtitleEvent {
    BSTOptionalBool OptionalValue;   // +0x00
};

// BSTValueEventSource<ShowingWideSubtitleEvent>  // src: PDB 1.10.155
struct ShowingWideSubtitleEventSource {
    void* vftable;                        // +0x00
    BSTOptionalBool OptionalValue;        // +0x08
    BSSpinLock DataLock;                  // +0x0C
};

extern unsigned __int64 DAT_1458cec18;
extern unsigned __int64 DAT_145a601c0;
extern unsigned char DAT_145a60240[];

void BSSpinLock_Lock(BSSpinLock* lock, bool wait);                       // BSSpinLock::Lock
unsigned __int64 BSTGlobalEvent_EventSource_ctor_4(unsigned char* buffer, unsigned __int64 killer); // BSTGlobalEvent::EventSource ctor
void BSTEventSource_Notify_3(unsigned __int64 source, const ShowingWideSubtitleEvent* event); // BSTEventSource::Notify

// BSTValueEventSource<ShowingWideSubtitleEvent>::BroadcastEvent  // src: PDB 1.10.155
void BSTValueEventSource_BroadcastEvent_2(ShowingWideSubtitleEventSource* source)
{
    BSSpinLock* lock = &source->DataLock;
    BSSpinLock_Lock(lock, false);
    if (source->OptionalValue.hasValue) {
        ShowingWideSubtitleEvent event;
        event.OptionalValue.hasValue = true;
        event.OptionalValue.value = source->OptionalValue.value;
        unsigned __int64 sender = DAT_145a601c0;
        if (sender == 0) {
            sender = BSTGlobalEvent_EventSource_ctor_4(DAT_145a60240, DAT_1458cec18 + 0x10);
            DAT_145a601c0 = sender;
        }
        BSTEventSource_Notify_3(sender + 0x10, &event);
    } else {
        ShowingWideSubtitleEvent event;
        event.OptionalValue.hasValue = false;
        unsigned __int64 sender = DAT_145a601c0;
        if (sender == 0) {
            sender = BSTGlobalEvent_EventSource_ctor_4(DAT_145a60240, DAT_1458cec18 + 0x10);
            DAT_145a601c0 = sender;
        }
        BSTEventSource_Notify_3(sender + 0x10, &event);
    }
    if (lock != 0) {
        uint32_t count = lock->lockCount;
        uint32_t updated = count - 1;
        if (updated == 0) {
            lock->owningThread = updated;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount,
                                        static_cast<long>(updated), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140ad7a40

// @f4 0x140ad7b00
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ad7b10 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ad7b10

// @f4 0x140ad7b30
// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ad7b40 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ad7b40

// @f4 0x140ad7b60
// BSTOptional<HUDSubtitleDisplayData>::ClearValue   bstoptional.h:187
namespace f4m_140ad7b70 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_ClearValue(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140ad7b70

// @f4 0x140ad7b90
// BSTValueEventSource<ShowingLongSubtitleEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140ad7ba0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140ad7ba0

// @f4 0x140ad7bf0
// BSTValueEventSource<ShowingWideSubtitleEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140ad7c00 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent_2(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_2(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent_2(source);
}
}   // namespace f4m_140ad7c00

// @f4 0x140ad7d30
// BSTOptional<HUDSubtitleDisplayData>::Create   bstoptional.h:348
namespace f4m_140ad7d40 {
struct FixedString140ad7d40 {
    const char* data;
};
// BSFixedString copy constructor.
void BSFixedStringCS_ctor(FixedString140ad7d40* string, const FixedString140ad7d40* source);

// A pair of names and a "set" flag.
struct NamePair140ad7d40 {
    FixedString140ad7d40 first;   // 00
    FixedString140ad7d40 second;  // 08
    bool set;                     // 10
};

// Copy-construct the names of `source` into `pair` (when there is storage) and mark it set.
void BSTOptional_Create(NamePair140ad7d40* pair, const NamePair140ad7d40* source)
{
    if (pair != NULL)
    {
        BSFixedStringCS_ctor(&pair->first, &source->first);
        BSFixedStringCS_ctor(&pair->second, &source->second);
    }
    pair->set = true;
}
}   // namespace f4m_140ad7d40

// @f4 0x140ad7dc0
// BSTOptional<HUDSubtitleDisplayData>::DestructValue   bstoptional.h:368
namespace f4m_140ad7dd0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringValue {
    void* handle;  // 00
};

// src: reasoned name. An optional value made of two BSFixedStrings, and whether there is one.
struct OptionalPooledStringPair10 {
    PooledStringValue first;   // 00
    PooledStringValue second;  // 08
    bool present;              // 10
};

void BSFixedStringCS_dtor(PooledStringValue* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases both
// strings (last first) and marks the optional empty.
void BSTOptional_DestructValue(OptionalPooledStringPair10* optional)
{
    BSFixedStringCS_dtor(&optional->second);
    BSFixedStringCS_dtor(&optional->first);
    optional->present = false;
}
}   // namespace f4m_140ad7dd0

// @f4 0x140ad7df0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140ad7e00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent* g_145a66960;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDM::KillSDM()
{
    if (g_145a66960) {
        g_145a66960->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
        g_145a66960 = nullptr;
    }
}
}   // namespace f4m_140ad7e00

// @f4 0x140ad7e20
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140ad7e30 {
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent* g_145a66968;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDM::KillSDM()
{
    if (g_145a66968) {
        g_145a66968->~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
        g_145a66968 = nullptr;
    }
}
}   // namespace f4m_140ad7e30

// @f4 0x140ad7e50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleD   bstsingleton.h:128
namespace f4m_140ad7e60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent* g_145a66960;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDMBase::KillSDM()
{
    if (g_145a66960) {
        g_145a66960->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
        g_145a66960 = nullptr;
    }
}
}   // namespace f4m_140ad7e60

// @f4 0x140ad7e80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140ad7e90 {
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent* g_145a66968;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDMBase::KillSDM()
{
    if (g_145a66968) {
        g_145a66968->~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
        g_145a66968 = nullptr;
    }
}
}   // namespace f4m_140ad7e90

// @f4 0x140ad7eb0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140ad7ec0 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad7ec0

// @f4 0x140ad7ee0
// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140ad7ef0 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad7ef0

// @f4 0x140ad7f10
// BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::Notify   bstevent.h:207
namespace f4m_140ad7f20 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ad7f20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ad7f20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ad7f20;
class Unknown140ad7f20;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ad7f20 {
public:
    virtual ~UnknownSink140ad7f20();
    virtual int ProcessEvent(const UnknownEvent140ad7f20* event, Unknown140ad7f20* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ad7f20 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ad7f20*> sinks;
    BSTArray<UnknownSink140ad7f20*> pendingRegisters;
    BSTArray<UnknownSink140ad7f20*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140ad7f20* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ad7f20::BSTEventSource_Notify(const UnknownEvent140ad7f20* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ad7f20

// @f4 0x140ad8210
// BSTEventSource<ShowingLongSubtitleEvent>::Notify   bstevent.h:207
namespace f4m_140ad8220 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ad8220Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ad8220Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ad8220;
class Unknown140ad8220;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ad8220 {
public:
    virtual ~UnknownSink140ad8220();
    virtual int ProcessEvent(const UnknownEvent140ad8220* event, Unknown140ad8220* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ad8220 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ad8220*> sinks;
    BSTArray<UnknownSink140ad8220*> pendingRegisters;
    BSTArray<UnknownSink140ad8220*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140ad8220* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ad8220::BSTEventSource_Notify_2(const UnknownEvent140ad8220* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ad8220

// @f4 0x140ad8510
// BSTEventSource<ShowingWideSubtitleEvent>::Notify   bstevent.h:207
namespace f4m_140ad8520 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ad8520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ad8520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ad8520;
class Unknown140ad8520;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ad8520 {
public:
    virtual ~UnknownSink140ad8520();
    virtual int ProcessEvent(const UnknownEvent140ad8520* event, Unknown140ad8520* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ad8520 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ad8520*> sinks;
    BSTArray<UnknownSink140ad8520*> pendingRegisters;
    BSTArray<UnknownSink140ad8520*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140ad8520* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ad8520::BSTEventSource_Notify_3(const UnknownEvent140ad8520* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ad8520

// @f4 0x140ad8830
// BSTValueEventSink<HUDSubtitleDisplayEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140ad8840 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A value-event sink or source with a 0x18-byte optional value at +8, a flag at +0x20 and its
// lock at +0x28, seen as its fields.
struct LockedValueFields18 {
    void* vtable;      // 00
    char value[0x18];  // 08  the optional value (its flag is part of it)
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void BSTOptional_op_assign(void* value, const void* event) throw();  // assigns the optional value from the event

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, stores the value sent and marks it changed.
void BSTValueEventSink_OnEventReceived(LockedValueFields18* sink, const void* event)
{
    BSAutoSpinLock locker(&sink->lock);
    BSTOptional_op_assign(sink->value, event);
    sink->changed = true;
}
}   // namespace f4m_140ad8840

// @f4 0x140ad88a0
// BSTValueEventSink<HUDSubtitleDisplayEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140ad88b0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140ad88b0

// @f4 0x140ad88b0
// BSTValueEventSource<ShowingLongSubtitleEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140ad88c0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingLongSubtitleEvent): the event; its value is one byte.
class ShowingLongSubtitleEvent {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingLongSubtitleEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent(BSTValueEventSource<ShowingLongSubtitleEvent>* source, const BSTValueRequestEvent<ShowingLongSubtitleEvent>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingLongSubtitleEvent>* requester = static_cast<ValueEventReceiver<ShowingLongSubtitleEvent>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingLongSubtitleEvent>::Send(requester, BSTValueEvent<ShowingLongSubtitleEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingLongSubtitleEvent>::Send(requester, BSTValueEvent<ShowingLongSubtitleEvent>(), 0);
    }
    return 0;
}
}   // namespace f4m_140ad88c0

// @f4 0x140ad8950
// BSTValueEventSource<ShowingWideSubtitleEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140ad8960 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingWideSubtitleEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent_2(BSTValueEventSource<ShowingWideSubtitleEvent>* source, const BSTValueRequestEvent<ShowingWideSubtitleEvent>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingWideSubtitleEvent>* requester = static_cast<ValueEventReceiver<ShowingWideSubtitleEvent>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingWideSubtitleEvent>::Send(requester, BSTValueEvent<ShowingWideSubtitleEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingWideSubtitleEvent>::Send(requester, BSTValueEvent<ShowingWideSubtitleEvent>(), 0);
    }
    return 0;
}
}   // namespace f4m_140ad8960

// @f4 0x140ad89f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ad8a00 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDSubtitleDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent > >* g_145a66960;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a66960) {
        g_145a66960->~EventSource();
        g_145a66960 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ad8a00

// @f4 0x140ad8a30
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ad8a40 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDSubtitleDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent >* g_145a66968;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a66968) {
        g_145a66968->~EventSource();
        g_145a66968 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ad8a40

// @f4 0x140ad8ba0
// BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140ad8bb0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140ad8bb0

// @f4 0x140ad8d50
// BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140ad8d60 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_3(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140ad8d60

// @f4 0x140ad8f00
// BSTEventSource<HUDSubtitleDisplayEvent>::RegisterSink   bstevent.h:131
namespace f4m_140ad8f10 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140ad8f10

// @f4 0x140ad90b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ad90c0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ad90c0

// @f4 0x140ad9110
// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ad9120 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ad9120

// @f4 0x140ad9170
// BSTOptional<HUDSubtitleDisplayData>::SetValue   bstoptional.h:242
namespace f4m_140ad9180 {
// src: reasoned name. Copies or moves a two-part object depending on a flag.
void BSFixedStringCS_op_assign(void* a, void* b);
void BSFixedStringCS_ctor(void* a, void* b);

struct Pair
{
    uint8_t first[8];    // 0x00
    uint8_t second[8];   // 0x08
    bool flag;           // 0x10
    uint8_t pad[7];
};

void BSTOptional_SetValue(Pair* dst, Pair* src)
{
    if (dst->flag)
    {
        BSFixedStringCS_op_assign(dst, src);
        BSFixedStringCS_op_assign(&dst->second, &src->second);
    }
    else
    {
        BSFixedStringCS_ctor(dst, src);
        BSFixedStringCS_ctor(&dst->second, &src->second);
        dst->flag = true;
    }
}
}   // namespace f4m_140ad9180

// @f4 0x140ad9330
// BSGFxObject::ToGFxValue   bsgfxobject.h:44
namespace f4m_140ad9340 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _140ad9340_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _140ad9340_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _140ad9340_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _140ad9340_Obj(const _140ad9340_Obj& o);
};

_140ad9340_Obj::_140ad9340_Obj(const _140ad9340_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_140ad9340

// @f4 0x140ad9380
// BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140ad9390 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad9390

// @f4 0x140ad9520
// BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140ad9530 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad9530

// @f4 0x140ad96c0
// BSTEventSource<HUDSubtitleDisplayEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ad96d0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_4(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad96d0

// @f4 0x142a81700
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a81710 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a81710

// @f4 0x142a81730
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a81740 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a81740

// @f4 0x142a81740
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a81750 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81750()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a81750

// @f4 0x142a81790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a817a0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a817a0

// @f4 0x142a817a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a817b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a817b0

// @f4 0x142a817b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a817c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a817c0

// @f4 0x142bcb0d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb0e0 {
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
void DestroyNiPtrArray_142bcb0e0() {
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
}   // namespace f4m_142bcb0e0

// @f4 0x142bcb130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcb140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcb140

// @f4 0x142bcb140
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcb150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bcb150
