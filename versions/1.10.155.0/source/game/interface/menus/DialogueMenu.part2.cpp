#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "Setting.h"
#include <memory>

// @f4 0x14126c0f0
// <lambda_0bb04cb04a9f0aae6436d596863b386e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126c100 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0bb04cb0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126c100

// @f4 0x14126c170
// <lambda_85d4e4bca0e27a66243fd48bab281630>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126c180 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_85d4e4bc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126c180

// @f4 0x14126c200
// <lambda_60169c075c076066988aec112395afbe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126c210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_60169c07_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14126c210

// @f4 0x14126c250
// <lambda_60169c075c076066988aec112395afbe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126c260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_60169c07(ManagedObject* const& object)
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
}   // namespace f4m_14126c260

// @f4 0x14126c2d0
// <lambda_861c666c72d764cd29243960c4bffe76>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126c2e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_861c666c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14126c2e0

// @f4 0x14126c2f0
// <lambda_861c666c72d764cd29243960c4bffe76>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126c300 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_861c666c(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14126c300

// @f4 0x14126c4a0
// TMenuFactory<DialogueMenu,&g_pDialogueMenuNameA>::TMenuFactory<DialogueMenu,&g_pDialogueMenuNameA>   tmenufactory.h:39
namespace f4m_14126c4b0 {
extern unsigned char g_pDialogueMenuNameA_f[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, g_pDialogueMenuNameA_f, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_14126c4b0

// @f4 0x14126c6e0
// DialogueMenu::`scalar deleting destructor'
namespace f4m_14126c6f0 {
extern "C" void DialogueMenu_dtor(void *obj);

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
    void *DialogueMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::DialogueMenu_scalar_deleting_destructor(unsigned int flag)
{
    DialogueMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14126c6f0

// @f4 0x14126cc70
// UserEvents::QMultiActivateA   usereventdefines.h:137
namespace f4m_14126cc80 {
extern int DAT_145adb618;
extern unsigned char DAT_145adb610[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateA_2_destroy_MultiActivateAStr();

void* UserEvents_QMultiActivateA()
{
    if ((DAT_145adb618 & 1) == 0)
    {
        DAT_145adb618 = DAT_145adb618 | 1;
        BSFixedString_ctor(DAT_145adb610, "MultiActivateA");
        atexit_f(QMultiActivateA_2_destroy_MultiActivateAStr);
    }
    return DAT_145adb610;
}
}   // namespace f4m_14126cc80

// @f4 0x14126ccd0
// UserEvents::QMultiActivateB   usereventdefines.h:138
namespace f4m_14126cce0 {
extern int DAT_145adb628;
extern unsigned char DAT_145adb620[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateB_2_destroy_MultiActivateBStr();

void* UserEvents_QMultiActivateB()
{
    if ((DAT_145adb628 & 1) == 0)
    {
        DAT_145adb628 = DAT_145adb628 | 1;
        BSFixedString_ctor(DAT_145adb620, "MultiActivateB");
        atexit_f(QMultiActivateB_2_destroy_MultiActivateBStr);
    }
    return DAT_145adb620;
}
}   // namespace f4m_14126cce0

// @f4 0x14126cd30
// UserEvents::QMultiActivateX   usereventdefines.h:139
namespace f4m_14126cd40 {
extern int DAT_145adb638;
extern unsigned char DAT_145adb630[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateX_2_destroy_MultiActivateXStr();

void* UserEvents_QMultiActivateX()
{
    if ((DAT_145adb638 & 1) == 0)
    {
        DAT_145adb638 = DAT_145adb638 | 1;
        BSFixedString_ctor(DAT_145adb630, "MultiActivateX");
        atexit_f(QMultiActivateX_2_destroy_MultiActivateXStr);
    }
    return DAT_145adb630;
}
}   // namespace f4m_14126cd40

// @f4 0x14126cd90
// UserEvents::QMultiActivateY   usereventdefines.h:140
namespace f4m_14126cda0 {
extern int DAT_145adb648;
extern unsigned char DAT_145adb640[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateY_2_destroy_MultiActivateYStr();

void* UserEvents_QMultiActivateY()
{
    if ((DAT_145adb648 & 1) == 0)
    {
        DAT_145adb648 = DAT_145adb648 | 1;
        BSFixedString_ctor(DAT_145adb640, "MultiActivateY");
        atexit_f(QMultiActivateY_2_destroy_MultiActivateYStr);
    }
    return DAT_145adb640;
}
}   // namespace f4m_14126cda0
