#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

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
