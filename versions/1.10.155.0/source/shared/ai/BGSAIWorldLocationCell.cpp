#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x140007240
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140007240 {
struct PointerPair
{
    void *first;
    void *second;
};

// Fills both slots of the pair and hands the pair back.
PointerPair *lambda_3763db3e_ctor(PointerPair *pPair, void *pFirst, void *pSecond)
{
    pPair->first = pFirst;
    pPair->second = pSecond;
    return pPair;
}
}   // namespace f4m_140007240

// @f4 0x140007260
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140007260 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct SomeObj {
    void* type;
};

struct Holder {
    SomeObj* obj;
    SomeObj** slot;
};

bool lambda_3763db3e_op_call(Holder* self, SomeObj* item)
{
    void* ca = (self->obj->type == nullptr) ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
    void* cb = (item->type == nullptr) ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
    if (cb == ca)
        *self->slot = item;
    return *self->slot == nullptr;
}
}   // namespace f4m_140007260

// @f4 0x1400072a0
// BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell   bgsaiworldlocationcell.cpp:35
namespace f4m_1400072a0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class BGSAIWorldLocationInteriorCell {
public:
    virtual ~BGSAIWorldLocationInteriorCell() {}
    void* field8;
    float f10;
    float f14;
    float f18;
};

BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_ctor(BGSAIWorldLocationInteriorCell* self)
{
    self->field8 = nullptr;
    self->BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell();
    self->f10 = NiPoint3_ZERO;
    self->f14 = DAT_145c08da4;
    self->f18 = DAT_145c08da8;
    return self;
}
}   // namespace f4m_1400072a0

// @f4 0x1400072f0
// BGSAIWorldLocationInteriorCell::Clone   bgsaiworldlocationcell.cpp:55
namespace f4m_1400072f0 {
class TESObjectCELL;

// Thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Saved memory context id.
struct SavedContext {
    uint32_t value;
};

// AI world location: its cell at +8 and a point found in it at +0x10.
class BGSAIWorldLocationInteriorCell {  // src: RTTI
public:
    virtual ~BGSAIWorldLocationInteriorCell();
    BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_Clone() const;

    TESObjectCELL* cell;  // +0x08
    uint64_t location;    // +0x10
};

// Factory for world locations; slot 1 creates one.
class WorldLocationFactory {
public:
    virtual ~WorldLocationFactory();
    virtual BGSAIWorldLocationInteriorCell* Create();
};

extern WorldLocationFactory* BGSAIWorldLocationInteriorCell_LocFactory;

// Position output of the location search.
struct SearchPoint {
    float x;
    float y;
    float z;
};

void TESObjectCELL_DetermineCOCPlacement(TESObjectCELL* cell, uint64_t* location, SearchPoint* point);

// Creates a copy for the same cell, recomputing its location, in memory context 0x70.
BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell_Clone() const {
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x70;
    TESObjectCELL* source = cell;
    BGSAIWorldLocationInteriorCell* copy = BGSAIWorldLocationInteriorCell_LocFactory->Create();
    copy->cell = source;
    SearchPoint point;
    TESObjectCELL_DetermineCOCPlacement(source, &copy->location, &point);
    etMemContextS = saved.value;
    return copy;
}
}   // namespace f4m_1400072f0

// @f4 0x140007380
// BGSAIWorldLocationInteriorCell::GetRefDistanceSqFrom   bgsaiworldlocationcell.cpp:66
namespace f4m_140007380 {
extern float DAT_142c48d68;

struct SelfCell {
    char pad00[8];
    void* ptr8;
};

struct OtherCell {
    char pad00[0xb8];
    void* ptrB8;
};

float BGSAIWorldLocationInteriorCell_GetRefDistanceSqFrom(SelfCell* self, OtherCell* other)
{
    if (other->ptrB8 == self->ptr8)
        return 0.0f;
    return DAT_142c48d68;
}
}   // namespace f4m_140007380

// @f4 0x1400073a0
// BGSAIWorldLocationInteriorCell::IsRefAt   bgsaiworldlocationcell.cpp:79
namespace f4m_1400073a0 {
struct SA { char pad[8]; void* p; };
struct SB { char pad[0xb8]; void* p; };
bool BGSAIWorldLocationInteriorCell_IsRefAt(SA* self, SB* other) {
    bool r = false;
    if (other->p == self->p) r = true;
    return r;
}
}   // namespace f4m_1400073a0

// @f4 0x1400073c0
// BGSAIWorldLocationInteriorCell::GetWorldLocation   bgsaiworldlocationcell.cpp:95
namespace f4m_1400073c0 {
class TESObjectCELL : public TESForm {};

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
    void Set(NiPoint3 point, TESForm* space)
    {
        pSpace = space;
        Point = point;
    }
};

class BGSAIWorldLocationInteriorCell
{
public:
    virtual bool GetWorldLocation(BGSWorldLocation& arWorldLocation) const;
    TESObjectCELL* pCell;
    NiPoint3 Point;
};

// src: PC_PDB_2019 0x1400073c0
bool BGSAIWorldLocationInteriorCell::GetWorldLocation(BGSWorldLocation& arWorldLocation) const
{
    arWorldLocation.Set(Point, pCell);
    return pCell != 0;
}
}   // namespace f4m_1400073c0

// @f4 0x140007400
// BGSAIWorldLocationInteriorCell::IsSpherical   bgsaiworldlocationcell.cpp:102
namespace f4m_140007400 {
// BGSAIWorldLocationInteriorCell virtual slot 17: returns false. // src: RTTI (owner in pack.json)

bool AlwaysFalse()
{
    return false;
}
}   // namespace f4m_140007400

// @f4 0x140007410
// BGSAIWorldLocationInteriorCell::GetPreferSoftPathing   bgsaiworldlocationcell.cpp:108
namespace f4m_140007410 {
// Constant affirmative answer for the interior-cell world location query.
bool BGSAIWorldLocationInteriorCell_GetPreferSoftPathing()
{
    return true;
}
}   // namespace f4m_140007410

// @f4 0x140007420
// BGSAIWorldLocationInteriorCell::SaveGame   bgsaiworldlocationcell.cpp:116
namespace f4m_140007420 {
extern "C" {
void BGSSaveGameBuffer_SaveFormID(void* buffer, const void* value, uint32_t flags);
void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t capacity);
}

void BGSAIWorldLocationInteriorCell_SaveGame(const void* self, void* buffer)
{
    const unsigned char* source = static_cast<const unsigned char*>(self);
    unsigned char* stream = static_cast<unsigned char*>(buffer);

    BGSSaveGameBuffer_SaveFormID(buffer, *reinterpret_cast<const void* const*>(source + 0x08), 0);

    const float x = *reinterpret_cast<const float*>(source + 0x10);
    const float y = *reinterpret_cast<const float*>(source + 0x14);
    const float z = *reinterpret_cast<const float*>(source + 0x18);

    uint32_t& size = *reinterpret_cast<uint32_t*>(stream + 0x14);
    const uint32_t newSize = size + 12;
    if (newSize > *reinterpret_cast<const uint32_t*>(stream + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    unsigned char* data = *reinterpret_cast<unsigned char**>(stream + 0x08);
    float* destination = reinterpret_cast<float*>(data + size);
    destination[0] = x;
    destination[1] = y;
    destination[2] = z;
    size = newSize;
}
}   // namespace f4m_140007420

// @f4 0x1400074b0
// BGSAIWorldLocationInteriorCell::LoadGame   bgsaiworldlocationcell.cpp:124
namespace f4m_1400074b0 {
class TESObjectCELL : public TESForm { };

TESForm* TESForm_GetFormByNumericID(uint32_t id);
void BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* out);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* buf, uint32_t size, uint32_t align);

inline uint32_t ReadFormID(void* stream)
{
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(stream, &id);
    return id;
}
// src: RTTI (owner of vtable slot 25: loads the cell form id and the 12-byte location data)
class BGSAIWorldLocationInteriorCell
{
public:
    char pad0[8];
    TESObjectCELL* cell;
    char data[12];
    void BGSAIWorldLocationInteriorCell_LoadGame(void* stream);
};
void BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell_LoadGame(void* stream)
{
    cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(ReadFormID(stream)));
    BGSLoadGameBuffer_LoadDataEndian(stream, data, 12, 4);
}
}   // namespace f4m_1400074b0

// @f4 0x140007530
// BGSAIWorldLocationInteriorCell::InitLoadGame   bgsaiworldlocationcell.cpp:132
namespace f4m_140007530 {
// Empty function: does nothing and returns.
void BGSAIWorldLocationInteriorCell_InitLoadGame()
{
}
}   // namespace f4m_140007530

// @f4 0x140007540
// BGSAIWorldLocationInteriorCell::Allocate   bgsaiworldlocationcell.cpp:40
namespace f4m_140007540 {
// Node produced by the shared provider and filled in with the caller's state.
struct Node
{
    void* unk00;
    void* owner;
    NiPoint3 pos;
    NiPoint3 rot;
};

class Provider
{
public:
    virtual void* vf00();
    virtual Node* GetNode();
};

extern Provider* BGSAIWorldLocationInteriorCell_LocFactory;

void TESObjectCELL_DetermineCOCPlacement(void* self, NiPoint3* pos, NiPoint3* rot);

void* BGSAIWorldLocationInteriorCell_Allocate(void* self)
{
    Node* node = BGSAIWorldLocationInteriorCell_LocFactory->GetNode();
    node->owner = self;

    NiPoint3 rot;
    TESObjectCELL_DetermineCOCPlacement(self, &node->pos, &rot);
    return node;
}
}   // namespace f4m_140007540

// @f4 0x1400075a0
// <lambda_0c25a8c2580ffdb2fd86b8a36cba3a47>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400075a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0c25a8c2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400075a0

// @f4 0x140007620
// <lambda_3d75a57110f0881af0891ef8ff743c76>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140007620 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3d75a571_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140007620

// @f4 0x1400076f0
// <lambda_63166a71f6658056e4919cf744421760>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400076f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_63166a71_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400076f0

// @f4 0x140007740
// <lambda_63166a71f6658056e4919cf744421760>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140007740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_63166a71(ManagedObject* const& object)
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
}   // namespace f4m_140007740

// @f4 0x1400077c0
// <lambda_99506523ef7daeaec14f4fb6d56013c3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400077c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_99506523_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400077c0

// @f4 0x1400077e0
// <lambda_99506523ef7daeaec14f4fb6d56013c3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400077e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_99506523(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400077e0

// @f4 0x140007810
// BGSLoadGameBuffer::LoadFormID<TESObjectCELL>   bgsloadgamebuffer.h:123
namespace f4m_140007810 {
// Reads a form ID, looks the form up and hands it back as a cell (null when it is not one); returns whether the
// read succeeded.

typedef unsigned int uint32_t;

class TESObjectCELL : public TESForm  // src: RTTI
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up by its form ID

class FormReader
{
public:
    bool BGSLoadGameBuffer_LoadFormID(uint32_t& formID);  // reads a form ID
    bool BGSLoadGameBuffer_LoadFormID_2(TESObjectCELL*& cell);
};

bool FormReader::BGSLoadGameBuffer_LoadFormID_2(TESObjectCELL*& cell)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(formID);
    cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace f4m_140007810

// @f4 0x140007870
// BGSSaveGameBuffer::SaveSimpleData<NiPoint3>   bgssavegamebuffer.h:147
namespace f4m_140007870 {
struct SerializationBuffer {
    void* context;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(SerializationBuffer* buffer, uint32_t requiredCapacity);

// src: Fallout 4 1.10.163
void AppendThreeWords(SerializationBuffer* buffer, const uint32_t* words)
{
    const uint32_t newSize = buffer->size + 12;
    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    uint32_t* destination = reinterpret_cast<uint32_t*>(buffer->data + buffer->size);
    destination[0] = words[0];
    destination[1] = words[1];
    destination[2] = words[2];
    buffer->size = newSize;
}
}   // namespace f4m_140007870

// @f4 0x1400078e0
// AutoMemContext::AutoMemContext   memorycontexttracker.h:56
namespace f4m_1400078e0 {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's value for the lifetime of the object, remembering the previous one.
struct ScopedThreadValue1400078e0 {
    ScopedThreadValue1400078e0(uint32_t value);

    uint32_t previous;
};

ScopedThreadValue1400078e0::ScopedThreadValue1400078e0(uint32_t value)
{
    previous = etMemContextS;
    etMemContextS = value;
}
}   // namespace f4m_1400078e0

// @f4 0x140007910
// BGSAIWorldLocation::BGSAIWorldLocation
namespace f4m_140007910 {
class BGSAIWorldLocation {
public:
    BGSAIWorldLocation();
    virtual ~BGSAIWorldLocation();
};

// src: RTTI BGSAIWorldLocation and default-constructor initialization.
BGSAIWorldLocation::BGSAIWorldLocation() {}
}   // namespace f4m_140007910

// @f4 0x140007920
// BGSWorldLocation::BGSWorldLocation   bgsworldlocation.h:36
namespace f4m_140007920 {
struct A04_7920_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad[4];
    void* p;
};

A04_7920_S* BGSWorldLocation_ctor(A04_7920_S* dst, A04_7920_S* src, void* p)
{
    uint32_t a = src->a;
    dst->p = p;
    dst->a = a;
    dst->b = src->b;
    dst->c = src->c;
    return dst;
}
}   // namespace f4m_140007920

// @f4 0x140007940
// IAIWorldLocation::IAIWorldLocation
namespace f4m_140007940 {
class IAIWorldLocation {
public:
    IAIWorldLocation();
    virtual ~IAIWorldLocation();
};

// src: RTTI IAIWorldLocation and default-constructor initialization.
IAIWorldLocation::IAIWorldLocation() {}
}   // namespace f4m_140007940

// @f4 0x140007950
// NiPoint3::NiPoint3   nipoint3.h:42
namespace f4m_140007950 {
struct ScalarTriple {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

// src: reasoned name from copying three scalar fields and returning the target.
ScalarTriple* CopyScalarTriple(ScalarTriple* target, const ScalarTriple* source) {
    target->first = source->first;
    target->second = source->second;
    target->third = source->third;
    return target;
}
}   // namespace f4m_140007950

// @f4 0x140007970
// NiPoint3::NiPoint3   nipoint3.h:40
namespace f4m_140007970 {
void* NiPoint3_ctor(void* value)
{
    return value;
}
}   // namespace f4m_140007970

// @f4 0x140007980
// BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::~BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>
namespace f4m_140007980 {
extern "C" void BGSAIWorldLocation_dtor(void* self);

// src: PC_PDB_2019 0x140007980
void BGSTypedItem_dtor(void* self)
{
    BGSAIWorldLocation_dtor(self);
}
}   // namespace f4m_140007980

// @f4 0x140007990
// AutoMemContext::~AutoMemContext   memorycontexttracker.h:59
namespace f4m_140007990 {
extern __declspec(thread) uint32_t etMemContextS;

void AutoMemContext_dtor(uint32_t* p)
{
    etMemContextS = *p;
}
}   // namespace f4m_140007990

// @f4 0x1400079b0
// BGSAIWorldLocationInteriorCell::~BGSAIWorldLocationInteriorCell
namespace f4m_1400079b0 {
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocation : public IAIWorldLocation
{
public:
    virtual ~BGSAIWorldLocation();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

// Q14: the game's destructor is the implicit one, which stores no vtable; novtable gives the
// written-out definition the same behaviour.
class __declspec(novtable) BGSAIWorldLocationInteriorCell
    : public BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>
{
public:
    virtual ~BGSAIWorldLocationInteriorCell();
};

// src: RTTI class name; reasoned from its place next to
// ~BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation> (0x140007980).
BGSAIWorldLocationInteriorCell::~BGSAIWorldLocationInteriorCell()
{
}
}   // namespace f4m_1400079b0

// @f4 0x1400079c0
// BGSWorldLocation::operator=
namespace f4m_1400079c0 {
struct A04_79c0_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad[4];
    uint64_t q;
};

A04_79c0_S* BGSWorldLocation_op_assign(A04_79c0_S* dst, A04_79c0_S* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->q = src->q;
    return dst;
}
}   // namespace f4m_1400079c0

// @f4 0x1400079e0
// NiPoint3::operator=   nipoint3.h:63
namespace f4m_1400079e0 {
struct A04_79e0_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

A04_79e0_S* NiPoint3_op_assign(A04_79e0_S* dst, A04_79e0_S* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    return dst;
}
}   // namespace f4m_1400079e0

// @f4 0x140007a00
// BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::`scalar deleting destructor'
namespace f4m_140007a00 {
struct Object;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSAIWorldLocation_dtor(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Object* BGSTypedItem_scalar_deleting_destructor(Object* object, uint32_t deleteFlags)
{
    BGSAIWorldLocation_dtor(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140007a00

// @f4 0x140007a60
// BGSAIWorldLocation::`scalar deleting destructor'
namespace f4m_140007a60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocation_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140007a60

// @f4 0x140007ac0
// BGSAIWorldLocationInteriorCell::`scalar deleting destructor'
namespace f4m_140007ac0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationInteriorCell_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140007ac0

// @f4 0x140007b50
// BGSAIWorldLocationInteriorCell::GetLocationCoord   bgsaiworldlocationcell.h:56
namespace f4m_140007b50 {
struct Object_140007b50
{
    uint8_t unk00[0x10];
    uint8_t value; // 0x10
};

// Returns the address of the member at offset 0x10.
uint8_t* BGSAIWorldLocationInteriorCell_GetLocationCoord(Object_140007b50* object)
{
    return &object->value;
}
}   // namespace f4m_140007b50

// @f4 0x140007b60
// BGSAIWorldLocationInteriorCell::GetOrientation   bgsaiworldlocationcell.h:55
namespace f4m_140007b60 {
float BGSAIWorldLocationInteriorCell_GetOrientation()
{
    return 1.0f;
}
}   // namespace f4m_140007b60

// @f4 0x140007b70
// BGSAIWorldLocationInteriorCell::GetParentCell   bgsaiworldlocationcell.h:57
namespace f4m_140007b70 {
struct Object_140007b70
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSAIWorldLocationInteriorCell_GetParentCell(const Object_140007b70* object)
{
    return object->value;
}
}   // namespace f4m_140007b70

// @f4 0x140007b80
// BGSAIWorldLocationInteriorCell::GetPathingOrientAtEndTolerance   bgsaiworldlocationcell.h:62
namespace f4m_140007b80 {
float BGSAIWorldLocationInteriorCell_GetPathingOrientAtEndTolerance()
{
    return 3.402823466e+38f;
}
}   // namespace f4m_140007b80

// @f4 0x140007b90
// BGSAIWorldLocationInteriorCell::GetPathingShouldOrientAtEnd   bgsaiworldlocationcell.h:61
namespace f4m_140007b90 {
// Always answers false.
bool BGSAIWorldLocationInteriorCell_GetPathingShouldOrientAtEnd()
{
    return false;
}
}   // namespace f4m_140007b90

// @f4 0x140007ba0
// BGSAIWorldLocationInteriorCell::GetRadius   bgsaiworldlocationcell.h:59
namespace f4m_140007ba0 {
float BGSAIWorldLocationInteriorCell_GetRadius()
{
    return 2.2e+09f;
}
}   // namespace f4m_140007ba0

// @f4 0x140007bb0
// BGSAIWorldLocationInteriorCell::GetWorldSpace   bgsaiworldlocationcell.h:58
namespace f4m_140007bb0 {
int BGSAIWorldLocationInteriorCell_GetWorldSpace()
{
    return 0;
}
}   // namespace f4m_140007bb0

// @f4 0x140007bc0
// BGSAIWorldLocationInteriorCell::IsMobile   bgsaiworldlocationcell.h:60
namespace f4m_140007bc0 {
class BGSAIWorldLocationInteriorCell {
public:
    virtual bool BGSAIWorldLocationInteriorCell_IsMobile() const;
};

bool BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell_IsMobile() const
{
    return false;
}
}   // namespace f4m_140007bc0

// @f4 0x140007bd0
// AutoMemContext::Leave   memorycontexttracker.h:67
namespace f4m_140007bd0 {
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int g_146a8c9c0;  // src: TLS template + 0x9c0

struct WorldLocationThreadState  // src: field accessed at offset 0
{
    int locationIndex;
};

// AutoMemContext_Leave: publish the object's location index into thread-local storage.
void AutoMemContext_Leave(WorldLocationThreadState* self)
{
    g_146a8c9c0 = self->locationIndex;
}
}   // namespace f4m_140007bd0

// @f4 0x140007bf0
// BGSLoadGameBuffer::LoadData   bgsloadgamebuffer.h:90
namespace f4m_140007bf0 {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_140007bf0

// @f4 0x140007c00
// QMemContext   memorycontexttracker.h:45
namespace f4m_140007c00 {
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int g_146a8c9c0;  // src: TLS template + 0x9c0

// QMemContext_f: read the thread-local location index.
int QMemContext_f(void)
{
    return g_146a8c9c0;
}
}   // namespace f4m_140007c00

// @f4 0x140007c20
// BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::QType   bgstypeditem.h:46
namespace f4m_140007c20 {
extern unsigned char BGSTypedItem_TypeName[];

void* BGSTypedItem_QType()
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_140007c20

// @f4 0x140007c30
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.h:94
namespace f4m_140007c30 {
extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);
void BGSSaveGameBuffer_SaveDataEndian(void* self, const void* source, uint32_t size,
                  uint32_t alignment, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void AppendFloatTriple(void* self, const float* source, uint32_t size,
                       uint32_t flags)
{
    if (size == 12) {
        uint8_t* buffer = static_cast<uint8_t*>(self);
        uint32_t& used = *reinterpret_cast<uint32_t*>(buffer + 0x14);
        const uint32_t end = used + size;
        const float x = source[0];
        const float y = source[1];
        const float z = source[2];

        if (end > *reinterpret_cast<const uint32_t*>(buffer + 0x10))
            BGSSaveGameBuffer_ExpandBuffer(self, end);

        float* destination = reinterpret_cast<float*>(
            *reinterpret_cast<uint8_t**>(buffer + 8) + used);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        used = end;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, source, size, 4, flags);
    }
}
}   // namespace f4m_140007c30

// @f4 0x14299fde0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_14299fdf0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_14299fdf0

// @f4 0x14299fdf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_14299fe00 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_14299fe00

// @f4 0x14299fe00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_14299fe10 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_14299fe10

// @f4 0x14299fe10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_14299fe20 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_14299fe20

// @f4 0x14299fe20
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_14299fe30 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_14299fe30

// @f4 0x14299fe40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_14299fe50 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void*, int);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
    SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_14299fe50

// @f4 0x142b515d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b515e0 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b515e0

// @f4 0x142b515e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b515f0 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b515f0

// @f4 0x142b515f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b51600 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b51600

// @f4 0x142b51600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b51610 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b51610

// @f4 0x142b51610
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::TypeName''
namespace f4m_142b51620 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_dtor(void*);

void destroy_TypeName()
{
    BSFixedString_dtor(BGSTypedItem_TypeName);
}
}   // namespace f4m_142b51620
