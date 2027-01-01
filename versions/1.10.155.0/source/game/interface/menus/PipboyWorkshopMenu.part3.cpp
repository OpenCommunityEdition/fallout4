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
