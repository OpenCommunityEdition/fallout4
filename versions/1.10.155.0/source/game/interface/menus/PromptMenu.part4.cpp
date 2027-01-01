#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140ba9040
// PromptMenu::AcquireRequestObject   promptmenu.cpp:140
namespace f4m_140ba9050 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PromptMenu_AcquireRequestObject(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg1);
        char* result4 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x100));
        char* value6 = *reinterpret_cast<char**>((result4 + 0x18));
        if (value6 != value5) {
            if (value6 != 0) {
                long value7 = _InterlockedIncrement(reinterpret_cast<long*>((value6 + 0x8)));
            }
            *reinterpret_cast<char**>((arg0 + 0x100)) = value6;
            if (value5 != 0) {
                long value8 = _InterlockedDecrement(reinterpret_cast<long*>((value5 + 0x8)));
                if (value8 == 0) {
                    char* value9 = *reinterpret_cast<char**>(value5);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
                }
            }
        }
    }
}
}   // namespace f4m_140ba9050

// @f4 0x140ba92f0
// PromptMenu::ShouldHandleEvent   promptmenu.cpp:209
namespace f4m_140ba9300 {
struct Object;
class Arg1;
struct Type2_f0;

struct Object
{
	char pad00[0x51];
	unsigned char u51;
	char pad52[0x9e];
	Type2_f0* pf0;
};

class Arg1
{

public:
	virtual void V0();
	virtual unsigned char V1();
	char pad08[0x20];
	unsigned __int64 u28;
};

struct Type2_f0
{
	char pad00[0x10];
	unsigned __int64 u10;
};



unsigned char PromptMenu_ShouldHandleEvent(Object* apThis, Arg1* apArg1)
{
	if (apThis->u51)
	{
	if (apThis->pf0)
	{
	unsigned char r0 = apArg1->V1();
	if ((unsigned char)r0)
	{
	Type2_f0* v0 = apThis->pf0;
	if (apArg1->u28 == apThis->pf0->u10)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140ba9300

// @f4 0x140ba9c30
// PromptMenu::`scalar deleting destructor'
namespace f4m_140ba9c40 {
extern "C" void PromptMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *PromptMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::PromptMenu_scalar_deleting_destructor(unsigned int flag)
{
    PromptMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140ba9c40

// @f4 0x142a8a0b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8a0c0 {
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
}   // namespace f4m_142a8a0c0

// @f4 0x142a8a0e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8a0f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8a0f0

// @f4 0x142a8a0f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8a100 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8a100()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8a100

// @f4 0x142a8a250
// `dynamic initializer for 'g_PromptMenuFactory''   promptmenu.cpp:23
namespace f4m_142a8a260 {
struct Menu;
struct MenuContext;
struct MenuRegistry;
struct MenuRegistryStorage;

typedef Menu* (*MenuCreator)(const MenuContext&);
typedef void (*MenuInitializer)(Menu&);

extern MenuRegistry* DAT_1458d0898;
extern MenuRegistryStorage DAT_145a66dd0;
MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
void UI_RegisterMenu(MenuRegistry* registry, const char* name, MenuCreator create, MenuInitializer initialize);
Menu* TMenuFactory_CreateMenu(const MenuContext& context);

void init_g_PromptMenuFactory()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);

    return UI_RegisterMenu(DAT_1458d0898, "PromptMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8a260

// @f4 0x142bcfbb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcfbc0 {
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
}   // namespace f4m_142bcfbc0

// @f4 0x142bcfcb0
// `PromptMenu::Call'::`7'::`dynamic atexit destructor for 'strtemp''
namespace f4m_142bcfcc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* strtemp_f;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void Call_7_destroy_strtemp()
{
    void* rbx = strtemp_f;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        strtemp_f = 0;
    }
}
}   // namespace f4m_142bcfcc0
