#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ba0370
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba0380 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba0380

// @f4 0x140ba03c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba03d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba03d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba03d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba03d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140ba03d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140ba03d0** item)
{
    EntryManager140ba03d0* manager = DAT_1458cd0a0;
    Entry140ba03d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba03d0

// @f4 0x140ba0410
// PipboyWorkshopMenu::PipboyWorkshopMenu   pipboyworkshopmenu.cpp:16
namespace f4m_140ba0420 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void PipboySubMenu_ctor(ConstructedObject* object);

extern const char DAT_142d23eb8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* PipboyWorkshopMenu_ctor(ConstructedObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &DAT_142d23eb8;
    return object;
}
}   // namespace f4m_140ba0420

// @f4 0x140ba0440
// PipboyWorkshopMenu::UpdateData   pipboyworkshopmenu.cpp:22
namespace f4m_140ba0450 {
struct Object_140ba0450 {
    uint64_t unk00;                    
    void* field08;                     
};

struct MovieValue_140ba0450 {
    void* objectInterface;             
    uint32_t type;                     
    const char* string;                
};

struct MenuState_140ba0450 {
    Object_140ba0450* movie;            
    uint32_t flags;                    
    uint32_t unk0c;                    
    void* root;                        
};

struct Closure_140ba0450 {
    uint64_t unk00;                    
    MenuState_140ba0450* menu;         
};

struct ObjectWithValues_140ba0450 {
    uint8_t unk000[0x18];              
    void** entries;                    
};

struct Manager_140ba0450 {
    uint8_t unk000[0x680];             
    ObjectWithValues_140ba0450* values; 
};

extern uint8_t PipboyWorkshopMenu_ScaleformRootObjKeySC;
extern Manager_140ba0450* DAT_1458d0af0;

const char* BSFixedStringCS_QString(void* data);
void Value_ObjectInterface_GetMember(void* movie, void* root, const char* name, MovieValue_140ba0450* value, bool isDisplayObject);
void Value_ObjectInterface_RemoveElements(void* objectInterface, const char* data, int a, int b);
uint32_t PipboyArray_GetSize(ObjectWithValues_140ba0450* object);
void lambda_8ab4c576_op_call(void** array, void* entry);
void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140ba0450* value, const char* data);

void PipboyWorkshopMenu_UpdateData(Closure_140ba0450* closure)
{
    MovieValue_140ba0450 value;
    value.objectInterface = 0;
    value.type = 0;

    const char* name = BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRootObjKeySC);

    Value_ObjectInterface_GetMember(closure->menu->movie, closure->menu->root, name, &value, (closure->menu->flags & 0x8F) == 0xA);

    void* field08 = closure->menu->movie->field08;
    Value_ObjectInterface_RemoveElements(value.objectInterface, value.string, 0, -1);

    Manager_140ba0450* manager = DAT_1458d0af0;
    ObjectWithValues_140ba0450* values = manager->values;

    void* array[2];
    array[0] = &field08;
    array[1] = &value;

    uint32_t count = PipboyArray_GetSize(values);
    for (uint32_t index = 0; index < count; ++index) {
        lambda_8ab4c576_op_call(array, manager->values->entries[index]);
        count = PipboyArray_GetSize(manager->values);
    }

    if ((uint8_t)(value.type >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.string);
}
}   // namespace f4m_140ba0450

// @f4 0x140ba0e30
// <lambda_1dfd3c97bbd22c258cabfbc1150828e4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba0e40 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1dfd3c97_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba0e40

// @f4 0x140ba0eb0
// <lambda_d882f014badbcb321bf49a531984dd8d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba0ec0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d882f014_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba0ec0

// @f4 0x140ba0f40
// <lambda_75a744151d6b884de6b88026952b9c0d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba0f50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_75a74415_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba0f50

// @f4 0x140ba0f60
// <lambda_75a744151d6b884de6b88026952b9c0d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba0f70 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_75a74415(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba0f70

// @f4 0x140ba0fb0
// <lambda_551ad6aa4bf721f88862f07daa1b5656>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba0fc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba0fc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba0fc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba0fc0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140ba0fc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_551ad6aa_op_call(void* context, Entry140ba0fc0** item)
{
    EntryManager140ba0fc0* manager = DAT_1438ccfd0;
    Entry140ba0fc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba0fc0

// @f4 0x140ba1000
// <lambda_551ad6aa4bf721f88862f07daa1b5656>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba1010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_551ad6aa(ManagedObject* const& object)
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
}   // namespace f4m_140ba1010

// @f4 0x140ba1060
// PipboyWorkshopData::ForEachWorkshopEntry<<lambda_8ab4c5760bd1ef4f3f62ab9b631c4a3f> >   pipboyworkshopdata.h:95
namespace f4m_140ba1070 {
// Hands every item of the owner's list (+0xa8: items at +0x18, count read by ReadValue28) to lambda_8ab4c576_op_call with
// the given target; the count is re-read each step. Real names unknown.

// src: symbol map (ReadValue28 is bound; it reads the item count)
struct ObjectWithValue28
{
    char unk00[0x18];
    void** items;   // 18
};

unsigned int ReadValue28(const ObjectWithValue28* object);

struct Target140ba1070;
void lambda_8ab4c576_op_call(Target140ba1070* target, void* item);

struct Owner140ba1070
{
    void ForEachItem(Target140ba1070* target);

    char unk00[0xa8];
    ObjectWithValue28* list;   // a8
};

void Owner140ba1070::ForEachItem(Target140ba1070* target)
{
    for (unsigned int i = 0; i < ReadValue28(list); ++i)
        lambda_8ab4c576_op_call(target, list->items[i]);
}
}   // namespace f4m_140ba1070

// @f4 0x140ba10d0
// PipboyWorkshopMenu::`scalar deleting destructor'
namespace f4m_140ba10e0 {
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

// src: RTTI (.?AVPipboyWorkshopMenu@@)
class PipboyWorkshopMenu : public PipboySubMenu {
public:
    virtual ~PipboyWorkshopMenu() {}
};

// src: RTTI (slot 0 of PipboyWorkshopMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyWorkshopMenu* object, unsigned int flags)
{
    object->PipboyWorkshopMenu::~PipboyWorkshopMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ba10e0

// @f4 0x142a899c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a899d0 {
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
}   // namespace f4m_142a899d0

// @f4 0x142a899f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a89a00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a89a00

// @f4 0x142a89a00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a89a10 {
union TransformPair
{
    uint64_t packed;
    float component[2];
};

struct TransformRow
{
    TransformPair xy, zTranslation;
};

struct IdentityTransform
{
    TransformRow xRow;
    TransformRow yRow;
    TransformRow zRow;
};

extern IdentityTransform Render_Matrix3x4_Identity;

void init_Identity()
{
    IdentityTransform& transform = Render_Matrix3x4_Identity;
    transform.xRow.xy.packed = 0;
    transform.yRow.xy.packed = 0;
    transform.zRow.zTranslation.packed = 0;
    transform.xRow.xy.component[0] = 1.0f;
    transform.yRow.xy.component[1] = 1.0f;
    transform.zRow.zTranslation.component[0] = 1.0f;
    transform.xRow.zTranslation.packed = 0;
    transform.yRow.zTranslation.packed = 0;
    transform.zRow.xy.packed = 0;
}
}   // namespace f4m_142a89a10

// @f4 0x142a89a50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a89a60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a89a60

// @f4 0x142a89a60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a89a70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a89a70

// @f4 0x142a89a70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a89a80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a89a80

// @f4 0x142a89a80
// `dynamic initializer for 'PipboyWorkshopMenu::ScaleformMapMarkerIDKeySC''   pipboyworkshopmenu.cpp:12
namespace f4m_142a89a90 {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformMapMarkerIDKeySC();
int atexit_f(void (*function)());

// Builds the global "mapMarkerID" string and schedules its release.  src: STRING "mapMarkerID"
int init_ScaleformMapMarkerIDKeySC()
{
    BSFixedStringCS_ctor(&PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC, "mapMarkerID");
    return atexit_f(destroy_ScaleformMapMarkerIDKeySC);
}
}   // namespace f4m_142a89a90

// @f4 0x142a89ab0
// `dynamic initializer for 'PipboyWorkshopMenu::ScaleformRaiderKeySC''   pipboyworkshopmenu.cpp:11
namespace f4m_142a89ac0 {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformRaiderKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformRaiderKeySC();
int atexit_f(void (*function)());

// Builds the global "raider" string and schedules its release.  src: STRING "raider"
int init_ScaleformRaiderKeySC()
{
    BSFixedStringCS_ctor(&PipboyWorkshopMenu_ScaleformRaiderKeySC, "raider");
    return atexit_f(destroy_ScaleformRaiderKeySC);
}
}   // namespace f4m_142a89ac0

// @f4 0x142a89ae0
// `dynamic initializer for 'PipboyWorkshopMenu::ScaleformRatingKeySC''   pipboyworkshopmenu.cpp:10
namespace f4m_142a89af0 {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformRatingKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformRatingKeySC();
int atexit_f(void (*function)());

// Builds the global "rating" string and schedules its release.  src: STRING "rating"
int init_ScaleformRatingKeySC()
{
    BSFixedStringCS_ctor(&PipboyWorkshopMenu_ScaleformRatingKeySC, "rating");
    return atexit_f(destroy_ScaleformRatingKeySC);
}
}   // namespace f4m_142a89af0

// @f4 0x142a89b10
// `dynamic initializer for 'PipboyWorkshopMenu::ScaleformRootObjKeySC''   pipboyworkshopmenu.cpp:6
namespace f4m_142a89b20 {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformRootObjKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformRootObjKeySC();
int atexit_f(void (*function)());

// Builds the global "WorkshopsList" string and schedules its release.  src: STRING "WorkshopsList"
int init_ScaleformRootObjKeySC()
{
    BSFixedStringCS_ctor(&PipboyWorkshopMenu_ScaleformRootObjKeySC, "WorkshopsList");
    return atexit_f(destroy_ScaleformRootObjKeySC);
}
}   // namespace f4m_142a89b20

// @f4 0x142a89b40
// `dynamic initializer for 'PipboyWorkshopMenu::ScaleformSanctuaryInfoListKeySC''   pipboyworkshopmenu.cpp:9
namespace f4m_142a89b50 {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformSanctuaryInfoListKeySC();
int atexit_f(void (*function)());

// Builds the global "workshopData" string and schedules its release.  src: STRING "workshopData"
int init_ScaleformSanctuaryInfoListKeySC()
{
    BSFixedStringCS_ctor(&PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC, "workshopData");
    return atexit_f(destroy_ScaleformSanctuaryInfoListKeySC);
}
}   // namespace f4m_142a89b50

// @f4 0x142a89b70
// `dynamic initializer for 'PipboyWorkshopMenu::ScaleformTextKeySC''   pipboyworkshopmenu.cpp:7
namespace f4m_142a89b80 {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformTextKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformTextKeySC();
int atexit_f(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_ScaleformTextKeySC()
{
    BSFixedStringCS_ctor(&PipboyWorkshopMenu_ScaleformTextKeySC, "text");
    return atexit_f(destroy_ScaleformTextKeySC);
}
}   // namespace f4m_142a89b80

// @f4 0x142a89ba0
// `dynamic initializer for 'PipboyWorkshopMenu::ScaleformValueKeySC''   pipboyworkshopmenu.cpp:8
namespace f4m_142a89bb0 {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformValueKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_ScaleformValueKeySC();
int atexit_f(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_ScaleformValueKeySC()
{
    BSFixedStringCS_ctor(&PipboyWorkshopMenu_ScaleformValueKeySC, "value");
    return atexit_f(destroy_ScaleformValueKeySC);
}
}   // namespace f4m_142a89bb0

// @f4 0x142a89bd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a89be0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a89be0

// @f4 0x142a89bf0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a89c00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a89c00

// @f4 0x142a89c10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a89c20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a89c20

// @f4 0x142a89c20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a89c30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a89c30

// @f4 0x142a89c40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a89c50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a89c50

// @f4 0x142a89c60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a89c70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a89c70

// @f4 0x142a89c80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a89c90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a89c90

// @f4 0x142a89ca0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a89cb0 {
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC'' // src: PDB 1.10.155

extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68634;
extern float DAT_145a68638;

void bhkConvert_init_vBS2HkScaleSC()
{
    float scale = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = scale;
    DAT_145a68634 = scale;
    DAT_145a68638 = scale;
}
}   // namespace f4m_142a89cb0

// @f4 0x142a89cd0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a89ce0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68624;
extern float DAT_145a68628;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68624 = fHk2BSScaleSC;
    DAT_145a68628 = fHk2BSScaleSC;
}
}   // namespace f4m_142a89ce0

// @f4 0x142bcf940
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf950 {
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
void DestroyNiPtrArray_142bcf950() {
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
}   // namespace f4m_142bcf950

// @f4 0x142bcf9a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcf9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcf9b0

// @f4 0x142bcf9b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcf9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcf9c0

// @f4 0x142bcf9c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcf9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcf9d0

// @f4 0x142bcf9d0
// `dynamic atexit destructor for 'PipboyWorkshopMenu::ScaleformMapMarkerIDKeySC''
namespace f4m_142bcf9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformMapMarkerIDKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC); }
}   // namespace f4m_142bcf9e0

// @f4 0x142bcf9e0
// `dynamic atexit destructor for 'PipboyWorkshopMenu::ScaleformRaiderKeySC''
namespace f4m_142bcf9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformRaiderKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformRaiderKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformRaiderKeySC); }
}   // namespace f4m_142bcf9f0

// @f4 0x142bcf9f0
// `dynamic atexit destructor for 'PipboyWorkshopMenu::ScaleformRatingKeySC''
namespace f4m_142bcfa00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformRatingKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformRatingKeySC); }
}   // namespace f4m_142bcfa00

// @f4 0x142bcfa00
// `dynamic atexit destructor for 'PipboyWorkshopMenu::ScaleformRootObjKeySC''
namespace f4m_142bcfa10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformRootObjKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformRootObjKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformRootObjKeySC); }
}   // namespace f4m_142bcfa10

// @f4 0x142bcfa10
// `dynamic atexit destructor for 'PipboyWorkshopMenu::ScaleformSanctuaryInfoListKeySC''
namespace f4m_142bcfa20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformSanctuaryInfoListKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC); }
}   // namespace f4m_142bcfa20

// @f4 0x142bcfa20
// `dynamic atexit destructor for 'PipboyWorkshopMenu::ScaleformTextKeySC''
namespace f4m_142bcfa30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformTextKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformTextKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformTextKeySC); }
}   // namespace f4m_142bcfa30

// @f4 0x142bcfa30
// `dynamic atexit destructor for 'PipboyWorkshopMenu::ScaleformValueKeySC''
namespace f4m_142bcfa40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformValueKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_ScaleformValueKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformValueKeySC); }
}   // namespace f4m_142bcfa40
