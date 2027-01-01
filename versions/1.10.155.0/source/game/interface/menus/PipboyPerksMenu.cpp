#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140b986f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b98700 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b98700

// @f4 0x140b98740
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b98750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b98750

// @f4 0x140b98790
// PipboyPerksMenu::PipboyPerksMenu   pipboyperksmenu.cpp:30
namespace f4m_140b987a0 {
extern char DAT_142d23338;

struct VtableObject {
    void* vtable;
};

void PipboySubMenu_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PipboyPerksMenu_ctor(VtableObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &DAT_142d23338;
    return object;
}
}   // namespace f4m_140b987a0

// @f4 0x140b987c0
// PipboyPerksMenu::UpdateData   pipboyperksmenu.cpp:37
namespace f4m_140b987d0 {
namespace Scaleform
{
// Reference-counted render object (AddRef/Release are not inlined here).
class RefCountImpl_140b987d0
{
public:
    void Scaleform_RefCountImpl_AddRef() throw();       // AddRef
    void GFx_Movie_Release() throw();       // Release
};

template <class C>
class Ptr
{
public:
    explicit Ptr(C* object) throw()
    {
        if (object)
            object->Scaleform_RefCountImpl_AddRef();
        pObject = object;
    }
    ~Ptr() throw()
    {
        if (pObject)
            pObject->GFx_Movie_Release();
    }

    C* pObject;
};

namespace GFx
{

// src: Scaleform GFx 4 SDK (layout and type codes)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,

        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const throw();   // GetMember
        bool Value_ObjectInterface_RemoveElements(void* data, uint32_t index, int32_t count) throw();                               // RemoveElements
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data) throw();                                               // ObjectRelease

        void* vtable;                           // 0x00
        RefCountImpl_140b987d0* pMovieRoot;     // 0x08
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue);
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue, name, value, IsDisplayObject());
    }
    bool ClearElements() { return pObjectInterface->Value_ObjectInterface_RemoveElements(mValue, 0, -1); }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    void* mValue;                       // 0x10
};

}
}

// The player's perk list (src: symbol map name ReadValue28 / ObjectWithValue28).
struct ObjectWithValue28
{
    char pad00[0x18];
    void** perks;           // 0x18
};

uint32_t ReadValue28(const ObjectWithValue28* object) throw();     // perk count

struct PlayerCharacter_140b987d0
{
    char pad000[0x320];
    ObjectWithValue28* perkList;        // 0x320
};

extern PlayerCharacter_140b987d0* DAT_1458d0af0;   // the player

struct PerkEntryBuilder_140b987d0
{
    Scaleform::Ptr<Scaleform::RefCountImpl_140b987d0>* movie;
    Scaleform::GFx::Value* list;

    void lambda_9e60007a_op_call(void* perk) throw();       // appends one perk entry to the list
};

// src: RTTI (class name)
class PipboyPerksMenu
{
public:
    void PipboyPerksMenu_UpdateData();

    void* vtable;                           // 0x00
    Scaleform::GFx::Value* menuObject;      // 0x08
};

// Virtual slot 2: rebuilds the menu's "PerksList" array from the player's perks.
void PipboyPerksMenu::PipboyPerksMenu_UpdateData()
{
    Scaleform::GFx::Value perksList;
    PlayerCharacter_140b987d0* player = DAT_1458d0af0;
    menuObject->GetMember("PerksList", &perksList);
    if (perksList.IsArray())
    {
        perksList.ClearElements();
        Scaleform::Ptr<Scaleform::RefCountImpl_140b987d0> movie(perksList.pObjectInterface->pMovieRoot);
        PerkEntryBuilder_140b987d0 builder = { &movie, &perksList };
        for (uint32_t i = 0; i < ReadValue28(player->perkList); ++i)
            builder.lambda_9e60007a_op_call(player->perkList->perks[i]);
    }
}
}   // namespace f4m_140b987d0

// @f4 0x140b98f50
// <lambda_9ab6d898f025c799fedecfcd02841a30>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b98f60 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9ab6d898_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b98f60

// @f4 0x140b98fd0
// <lambda_a42429a160417f74a55f77c1cf1891d2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b98fe0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a42429a1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b98fe0

// @f4 0x140b99060
// <lambda_73022e627a692e5b69c8d161e8d1f32e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b99070 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_73022e62_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b99070

// @f4 0x140b99080
// <lambda_73022e627a692e5b69c8d161e8d1f32e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b99090 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_73022e62(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b99090

// @f4 0x140b990d0
// <lambda_263d3ae96c60af0d836c868020c4154a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b990e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_263d3ae9_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b990e0

// @f4 0x140b99120
// <lambda_263d3ae96c60af0d836c868020c4154a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b99130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_263d3ae9(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b99130

// @f4 0x140b99180
// PipboyPerksData::ForEachPerkChain<<lambda_9e60007a9a4cfff6cd49e6d1294e8216> >   pipboyperksdata.h:88
namespace f4m_140b99190 {
extern "C" uint32_t PipboyArray_GetSize(const void* obj);
extern "C" void lambda_9e60007a_op_call(void* self, void* item);

struct ObjectWithValue28_140b99190 {
    uint64_t unk00[20];
    void* unkA0;
};

struct SubObject_140b99190 {
    uint64_t unk00[3];
    void** unk18;
};

extern "C" void PipboyPerksData_ForEachPerkChain(ObjectWithValue28_140b99190* self, void* param_rdx)
{
    uint32_t count = PipboyArray_GetSize(self->unkA0);
    uint32_t i = 0;
    if (count != 0) {
        do {
            SubObject_140b99190* obj = static_cast<SubObject_140b99190*>(self->unkA0);
            void* item = obj->unk18[i];
            lambda_9e60007a_op_call(param_rdx, item);
            ++i;
        } while (i < PipboyArray_GetSize(self->unkA0));
    }
}
}   // namespace f4m_140b99190

// @f4 0x140b99200
// PipboyObject::GetMember<PipboyArray>   pipboyobject.h:102
namespace f4m_140b99210 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b99210 { uint64_t key; void* value; ScatterEntry_140b99210* next; };

struct ScatterTable_140b99210 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b99210* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b99210* entries;

    __forceinline ScatterEntry_140b99210* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b99210* result = 0;
        if (entries) {
            ScatterEntry_140b99210* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b99210 {
    uint8_t pad0[0x20];
    ScatterTable_140b99210 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b99210(Owner_140b99210* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b99210* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b99210

// @f4 0x140b99290
// PipboyObject::GetPrimitiveMember<BSFixedStringCS>   pipboyobject.h:126
namespace f4m_140b992a0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b992a0 { uint64_t key; void* value; ScatterEntry_140b992a0* next; };

struct ScatterTable_140b992a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b992a0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b992a0* entries;

    __forceinline ScatterEntry_140b992a0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b992a0* result = 0;
        if (entries) {
            ScatterEntry_140b992a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b992a0 {
    uint8_t pad0[0x20];
    ScatterTable_140b992a0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b992a0(Owner_140b992a0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b992a0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b992a0

// @f4 0x140b99320
// PipboyObject::GetPrimitiveMember<bool>   pipboyobject.h:126
namespace f4m_140b99330 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b99330 { uint64_t key; void* value; ScatterEntry_140b99330* next; };

struct ScatterTable_140b99330 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b99330* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b99330* entries;

    __forceinline ScatterEntry_140b99330* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b99330* result = 0;
        if (entries) {
            ScatterEntry_140b99330* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b99330 {
    uint8_t pad0[0x20];
    ScatterTable_140b99330 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b99330(Owner_140b99330* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b99330* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b99330

// @f4 0x140b993c0
// PipboyPerksMenu::`scalar deleting destructor'
namespace f4m_140b993d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyPerksMenu@@)
class PipboyPerksMenu : public PipboySubMenu {
public:
    virtual ~PipboyPerksMenu() {}
};

// src: RTTI (slot 0 of PipboyPerksMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPerksMenu* object, unsigned int flags)
{
    object->PipboyPerksMenu::~PipboyPerksMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b993d0

// @f4 0x142a88790
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a887a0 {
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
}   // namespace f4m_142a887a0

// @f4 0x142a887c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a887d0 {
// src: reasoned - static-init thunk: hands the object at BSPointerHandleManager_HandleManagerLock to BSReadWriteLock_ctor.
extern "C" char BSPointerHandleManager_HandleManagerLock;
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a887d0

// @f4 0x142a887d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a887e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a887e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a887e0

// @f4 0x142a88820
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a88830 {
// src: reasoned - static-init thunk: hands the object at destroy_MaxKeyValue to atexit_f.
extern "C" char destroy_MaxKeyValue;
void atexit_f(void*);

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a88830

// @f4 0x142a88830
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a88840 {
// src: reasoned - static-init thunk: hands the object at destroy_MaxKeyValue_2 to atexit_f.
extern "C" char destroy_MaxKeyValue_2;
void atexit_f(void*);

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a88840

// @f4 0x142a88840
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a88850 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a88850

// @f4 0x142a88850
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a88860 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a88860

// @f4 0x142a88870
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a88880 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a88880

// @f4 0x142a88890
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a888a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a888a0

// @f4 0x142a888a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a888b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a888b0

// @f4 0x142a888c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a888d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a888d0

// @f4 0x142a888e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a888f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a888f0

// @f4 0x142a88900
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a88910 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a88910

// @f4 0x142a88920
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a88930 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68374;
extern float DAT_145a68378;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68374 = fBS2HkScaleSC_f;
    DAT_145a68378 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a88930

// @f4 0x142a88950
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a88960 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68364;
extern float DAT_145a68368;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68364 = fHk2BSScaleSC;
    DAT_145a68368 = fHk2BSScaleSC;
}
}   // namespace f4m_142a88960

// @f4 0x142bcf3b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf3c0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcf3c0

// @f4 0x142bcf410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcf420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bcf420

// @f4 0x142bcf420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcf430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bcf430

// @f4 0x142bcf430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcf440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcf440
