#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include <functional>
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>
#include <vector>
#include <stdint.h>
#include <cstdint>
#include <memory>
#include <intrin.h>

// @f4 0x140b46020
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b46030 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b46030

// @f4 0x140b46070
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b46080 {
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
}   // namespace f4m_140b46080

// @f4 0x140b460c0
// CreationClubMenu::CreationClubMenu   creationclubmenu.cpp:3544
namespace f4m_140b460d0 {
// Builds the Creation Club menu: loads its movie, finds the panel clips it drives and
// registers each of them for the menu's shared panel updates.

extern const void* const DAT_142d1ef28[];   // CreationClubMenu vtable  src: RTTI
extern const void* const DAT_142d1efd8[];   // its input-user vtable
extern const void* const DAT_142d1f028[];   // its event-sink vtable

// The value a menu keeps for its root ActionScript object.
struct MenuRootObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// The object owning the event source the menu listens to.
struct MenuEventSourceOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* eventSource;   // 0x18
};

// The array of panel clips the menu updates together (a BSTArray of pointers).
struct MenuPanelArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Push(void* panel)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, 8);
        void** slot = (void**)allocator.data + index;
        if (slot)
            *slot = panel;
    }
};

// A base-class part of the menu: its vtable pointer and the field after it.
struct MenuVtablePart
{
    const void* const* vtable;   // 0x00
    void* unk08;
};

// The event-sink base part of the menu.
struct MenuEventSinkPart
{
    const void* const* vtable;   // 0x00
};

// The menu's layout as this constructor writes it.
struct CreationClubMenuLayout
{
    const void* const* vtable;            // 0x00
    void* unk08;
    MenuVtablePart inputUser;             // 0x10
    MenuRootObject menuObject;            // 0x20
    void* uiMovie;                        // 0x40
    void* unk48;
    void* unk50;
    uint32_t menuFlags;                   // 0x58
    uint32_t unk5c;
    uint32_t unk60;
    uint8_t depthPriority;                // 0x64
    uint32_t inputContext;                // 0x68
    MenuPanelArray panels;                // 0x70
    void* buttonHintBar;                  // 0x88
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    MenuEventSinkPart eventSink;          // 0xe0
    void* header;                         // 0xe8
    void* wallet;                         // 0xf0
    void* categoryList;                   // 0xf8
    void* details;                        // 0x100
    void* buttons;                        // 0x108
};

extern void* DAT_1459da210;
extern uint8_t CreationClub_bHasInitPurchaseCallback;
extern MenuEventSourceOwner* DAT_1458d0898;
extern float DAT_14377e8e0;
extern float DAT_14377e8f8;
extern void* DAT_1458de410;
extern void* DAT_1458d0ac8;
extern char NiColor_WHITE;

void GameMenuBase_ctor(CreationClubMenuLayout* menu);
void ControlMap_PushInputContext(void* manager, int flags);
void BSTEventSource_RegisterSink(void* source, void* sink);
bool BSScaleformManager_LoadMovie(void* scaleformManager, CreationClubMenuLayout* menu, void** movie, const char* fileName, const char* rootPath, int scaleMode, float backgroundAlpha);
void BSGFxObject_make_unique_ptr(void** out, void* movie, const char* path);
void BSGFxObject_make_unique_ptr_2(void** out, MenuRootObject* root, const char* name);
void BSGFxObject_make_unique_ptr_3(void** out, MenuRootObject* root, const char* name);
void BSGFxObject_make_unique_ptr_4(void** out, MenuRootObject* root, const char* name);
void BSGFxObject_make_unique_ptr_5(void** out, MenuRootObject* root, const char* name);
void GameMenuBase_SetUpButtonBar(CreationClubMenuLayout* menu, void* buttonHintBar, const char* name, int count);
void BSGFxShaderFXTarget_CreateAndSetFiltersToColor(void* clip, const void* key, float value);
void* InterfaceStrings_QCreationClubMenu();
void UIMessageQueue_AddMessage(void* manager, void* message, int type);

CreationClubMenuLayout* CreationClubMenu_ctor(CreationClubMenuLayout* menu)
{
    GameMenuBase_ctor(menu);
    menu->vtable = DAT_142d1ef28;
    MenuVtablePart* inputUser = &menu->inputUser;
    inputUser->vtable = DAT_142d1efd8;
    MenuEventSinkPart* eventSink = &menu->eventSink;
    eventSink->vtable = DAT_142d1f028;
    menu->header = 0;
    menu->wallet = 0;
    menu->categoryList = 0;
    menu->details = 0;
    menu->buttons = 0;
    menu->inputContext = 0x18;
    ControlMap_PushInputContext(DAT_1459da210, 0x20);
    menu->menuFlags |= 0x8008409;
    menu->depthPriority = 14;
    CreationClub_bHasInitPurchaseCallback = CreationClub_bHasInitPurchaseCallback ? CreationClub_bHasInitPurchaseCallback : 1;
    BSTEventSource_RegisterSink(&DAT_1458d0898->eventSource, &menu->eventSink);

    if (DAT_14377e8e0 > 60.0f)
        DAT_14377e8e0 = 60.0f;
    else if (!(DAT_14377e8e0 >= 5.0f))
        DAT_14377e8e0 = 5.0f;
    if (DAT_14377e8f8 > 300.0f)
        DAT_14377e8f8 = 300.0f;
    else if (!(DAT_14377e8f8 >= 0.0f))
        DAT_14377e8f8 = 0.0f;

    if (BSScaleformManager_LoadMovie(DAT_1458de410, menu, &menu->uiMovie, "Main_CreationClub", "root1.CreationClub_mc", 1, 0.0f))
    {
        BSGFxObject_make_unique_ptr(&menu->buttonHintBar, menu->uiMovie, "root1.CreationClub_mc");
        BSGFxObject_make_unique_ptr_2(&menu->header, &menu->menuObject, "Header_mc");
        menu->panels.Push(menu->header);
        BSGFxObject_make_unique_ptr_2(&menu->wallet, &menu->menuObject, "Wallet_mc");
        menu->panels.Push(menu->wallet);
        BSGFxObject_make_unique_ptr_3(&menu->categoryList, &menu->menuObject, "CategoryList_mc");
        menu->panels.Push(menu->categoryList);
        BSGFxObject_make_unique_ptr_4(&menu->details, &menu->menuObject, "Details_mc");
        menu->panels.Push(menu->details);
        BSGFxObject_make_unique_ptr_5(&menu->buttons, &menu->menuObject, "CCButtons_mc");
        menu->panels.Push(menu->buttons);
        GameMenuBase_SetUpButtonBar(menu, menu->buttonHintBar, "ButtonHintBar_mc", 3);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor(menu->header, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor(menu->wallet, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor(menu->categoryList, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor(menu->details, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor(menu->buttons, &NiColor_WHITE, 1.0f);
    }
    else
    {
        void* messageQueue = DAT_1458d0ac8;
        UIMessageQueue_AddMessage(messageQueue, InterfaceStrings_QCreationClubMenu(), 3);
    }
    return menu;
}
}   // namespace f4m_140b460d0

// @f4 0x140b464d0
// CreationClubMenu::~CreationClubMenu   creationclubmenu.cpp:3593
namespace f4m_140b464e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    Object7* me8; // +0xe8
    Object6* mf0; // +0xf0
    Object5* mf8; // +0xf8
    Object4* m100; // +0x100
    Object3* m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

extern Object2* DAT_1458d0898;
extern int DAT_145a67608;
extern unsigned char DAT_142cb9d28[];
extern unsigned char DAT_142d1ef28[];
extern unsigned char DAT_142d1efd8[];
extern unsigned char DAT_142d1f028[];
extern unsigned char CreationClub_bIsClosing;
extern void* DAT_1459da210;
extern void* CreationClub_ManagerObj;
extern void* DAT_145a67610;
void* BSTEventSource_UnregisterSink(void*, void*);
void GameMenuBase_dtor(void*);
void* CreationClub_CleanupRequests();
void* CreationClub_CleanupGFxValues();
void* CreationClub_CleanupTextureData();
void* ControlMap_PopInputContext(void*, int);
void* Value_ObjectInterface_Invoke(void*, void*, int, const char*, __int64, __int64, unsigned char);

void CreationClubMenu_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d1ef28;
    apArg1->m10 = DAT_142d1efd8;
    apArg1->me0 = DAT_142d1f028;
    BSTEventSource_UnregisterSink(&DAT_1458d0898->m18, &apArg1->me0);
    ControlMap_PopInputContext(DAT_1459da210, 0x20);
    if (CreationClub_bIsClosing == 0)
    {
        Value_ObjectInterface_Invoke(CreationClub_ManagerObj, DAT_145a67610, 0, "onConfirmCloseManager", 0, 0, ((DAT_145a67608 & 0x8f) == 0xa));
        CreationClub_CleanupRequests();
        CreationClub_CleanupGFxValues();
        CreationClub_CleanupTextureData();
    }
    CreationClub_bIsClosing = 0;
    if (apArg1->m108 != 0)
    {
        apArg1->m108->vf0(1);
    }
    if (apArg1->m100 != 0)
    {
        apArg1->m100->vf0(1);
    }
    if (apArg1->mf8 != 0)
    {
        apArg1->mf8->vf0(1);
    }
    if (apArg1->mf0 != 0)
    {
        apArg1->mf0->vf0(1);
    }
    if (apArg1->me8 != 0)
    {
        apArg1->me8->vf0(1);
    }
    apArg1->me0 = DAT_142cb9d28;
    GameMenuBase_dtor(apArg1);
}
}   // namespace f4m_140b464e0

// @f4 0x140b46620
// CreationClubMenu::MapCodeObjectFunctions   creationclubmenu.cpp:3639
namespace f4m_140b46630 {
// Registers the menu's ActionScript callbacks; the index is what the callback dispatcher receives.
struct CreationClubMenu
{
    void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(const char* name, uint32_t index);
    void CreationClubMenu_MapCodeObjectFunctions();
};

void CreationClubMenu::CreationClubMenu_MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("InitCreationClub", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("confirmCloseManager", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("attemptCloseManager", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("startEditText", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("endEditText", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onLoginScreenOpen", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onLoginScreenClose", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("attemptLogin", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PopulateEULA", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("AcceptLegalDoc", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("createQuickAccount", 10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("EnterDetailsScreen", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("EnterCreditsScreen", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PurchaseMod", 13);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayCancelSound", 14);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayOKSound", 15);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayFocusSound", 16);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayTabLeftSound", 17);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayTabRightSound", 18);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayPopupSound", 19);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("LoadThumbnail", 20);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UnregisterImage", 21);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onDisplayImage", 22);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("DownloadCreation", 23);
}
}   // namespace f4m_140b46630

// @f4 0x140b46d00
// CreationClubMenu::HandleEvent   creationclubmenu.cpp:3843
namespace f4m_140b46d10 {
extern "C" void CreationClubMenu_OnRightStickInput(void* self, float xmm1, float xmm2);

struct FUN_140b46d10_Struct {
    uint8_t unk00[0x24];
    uint32_t unk24;
    uint8_t unk28[0x08];
    uint32_t unk30;
    uint8_t unk34[0x04];
    float unk38;
    float unk3c;
};

extern "C" void CreationClubMenu_HandleEvent(void* self, FUN_140b46d10_Struct* obj)
{
    if (obj->unk30 == 0xC) {
        float f1 = obj->unk38;
        float f2 = obj->unk3c;
        CreationClubMenu_OnRightStickInput(reinterpret_cast<uint8_t*>(self) - 0x10, f1, f2);
    }
    obj->unk24 = 2;
}
}   // namespace f4m_140b46d10

// @f4 0x140b46d50
// CreationClubMenu::AdvanceMovie   creationclubmenu.cpp:3834
namespace f4m_140b46d60 {
struct CreationClubMenu;
extern unsigned int DAT_145a67608;

void IMenu_AdvanceMovie(CreationClubMenu* menu, float elapsed, unsigned int time);
void CreationClub_HandleAsyncCallbackResults();
void CreationClub_HandleQueuedActions();
void CreationClub_PollStoreDialog();

void CreationClubMenu_AdvanceMovie(CreationClubMenu* menu, float elapsed, unsigned int time) {
    IMenu_AdvanceMovie(menu, elapsed, time);
    const unsigned int kUpdateState = 10;
    const unsigned int kStateMask = 0x8F;
    const unsigned int state = DAT_145a67608 & kStateMask;
    if (state == kUpdateState) {
        CreationClub_HandleAsyncCallbackResults();
        CreationClub_HandleQueuedActions();
        CreationClub_PollStoreDialog();
    }
}
}   // namespace f4m_140b46d60

// @f4 0x140b46d90
// CreationClubMenu::UpdateCreationClub   creationclubmenu.cpp:3871
namespace f4m_140b46da0 {
extern "C" uint32_t DAT_145a67608;
extern "C" void CreationClub_HandleAsyncCallbackResults();
extern "C" void CreationClub_HandleQueuedActions();
extern "C" void CreationClub_PollStoreDialog();

// src: reasoned name
void CreationClubMenu_UpdateCreationClub()
{
    if ((DAT_145a67608 & 0x8f) == 0xa)
    {
        CreationClub_HandleAsyncCallbackResults();
        CreationClub_HandleQueuedActions();
        CreationClub_PollStoreDialog();
    }
}
}   // namespace f4m_140b46da0

// @f4 0x140b46dd0
// CreationClubMenu::UpdateCreationClub_RenderLock   creationclubmenu.cpp:3858
namespace f4m_140b46de0 {
// src: reasoned name

void CreationClub_ProcessPendingImageLoads();
void* CreationClub_TryCleanUpTextureData();

void* CreationClubMenu_UpdateCreationClub_RenderLock()
{
    CreationClub_ProcessPendingImageLoads();
    return CreationClub_TryCleanUpTextureData();
}
}   // namespace f4m_140b46de0

// @f4 0x140b46df0
// CreationClubMenu::PreDisplay   creationclubmenu.cpp:3864
namespace f4m_140b46e00 {
// src: reasoned name

void CreationClub_ProcessPendingImageLoads();
void* CreationClub_TryCleanUpTextureData();

void* CreationClubMenu_PreDisplay()
{
    CreationClub_ProcessPendingImageLoads();
    return CreationClub_TryCleanUpTextureData();
}
}   // namespace f4m_140b46e00

// @f4 0x140b46f20
// CreationClubMenu::ProcessEvent   creationclubmenu.cpp:3885
namespace f4m_140b46f30 {
char* InterfaceStrings_QConsoleNativeUIMenu();
void CreationClub_HandleStorePurchasesComplete(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t CreationClubMenu_ProcessEvent(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 - 0xA0));
    if (value1 != 0) {
        char* result2 = InterfaceStrings_QConsoleNativeUIMenu();
        char* value3 = *reinterpret_cast<char**>(result2);
        char* value4 = *reinterpret_cast<char**>(arg1);
        if (value4 == value3) {
            uint8_t value5 = *reinterpret_cast<uint8_t*>((arg1 + 0x8));
            if (value5 == 0) {
                CreationClub_HandleStorePurchasesComplete(value3);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140b46f30

// @f4 0x140b46f60
// stbi_load_from_memory   stb_image.h:1054
namespace f4m_140b46f70 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

uint8_t* stbi_load_flip(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_flip

// stbi__start_mem: reads from a memory buffer.
inline void StartMem(stbi__context* s, const uint8_t* buffer, int len)
{
    s->io.read = 0;
    s->read_from_callbacks = 0;
    s->img_buffer = s->img_buffer_original = (uint8_t*)buffer;
    s->img_buffer_end = (uint8_t*)buffer + len;
}

// stbi_load_from_memory
uint8_t* stbi_load_from_memory_f(const uint8_t* buffer, int len, int* x, int* y, int* comp, int req_comp)
{
    stbi__context s;
    StartMem(&s, buffer, len);
    return stbi_load_flip(&s, x, y, comp, req_comp);
}
}   // namespace f4m_140b46f70

// @f4 0x140b46fd0
// stbi_image_free   stb_image.h:908
namespace f4m_140b46fe0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi_image_free: releases an image returned by the loader (STBI_FREE is the game heap).  src: stb_image (public domain library)
void stbi_image_free_f(void* retval_from_stbi_load)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, retval_from_stbi_load, false);
}
}   // namespace f4m_140b46fe0

// @f4 0x140b47020
// stbi_zlib_decode_malloc_guesssize_headerflag   stb_image.h:3832
namespace f4m_140b47030 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (stb_image zbuf layout)
struct stbi__zbuf {
    unsigned char* zbuffer;
    unsigned char* zbuffer_end;
    int num_bits;
    unsigned int code_buffer;
    char* zout;
    char* zout_start;
    char* zout_end;
    int z_expandable;
    char huff[0x1000 - 0x38];
};

int stbi_parse_zlib(stbi__zbuf* a, int parse_header);

// src: reasoned
char* stbi_zlib_decode_malloc_guesssize_headerflag_f(const char* buffer, int len, int initial_size, int* outlen, int parse_header)
{
    stbi__zbuf a;
    char* p = (char*)GetMemoryManager().Allocate((size_t)initial_size, 0, false);
    if (p == 0) return 0;
    a.zbuffer = (unsigned char*)buffer;
    a.zbuffer_end = (unsigned char*)buffer + len;
    a.zout_start = p;
    a.zout = p;
    a.zout_end = p + initial_size;
    a.z_expandable = 1;
    if (stbi_parse_zlib(&a, parse_header)) {
        if (outlen) *outlen = (int)(a.zout - a.zout_start);
        return a.zout_start;
    }
    GetMemoryManager().Deallocate(a.zout_start, false);
    return 0;
}
}   // namespace f4m_140b47030

// @f4 0x140b47130
// stbi__refill_buffer   stb_image.h:1200
namespace f4m_140b47140 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
void stbi_refill_buffer(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}
}   // namespace f4m_140b47140

// @f4 0x140b471f0
// stbi__png_test   stb_image.h:4488
namespace f4m_140b47200 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

int stbi_check_png_header(stbi__context* s);  // stbi__check_png_header

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
int stbi_png_test(stbi__context* s)
{
    int r = stbi_check_png_header(s);
    Rewind(s);
    return r;
}
}   // namespace f4m_140b47200

// @f4 0x140b47220
// stbi__png_load   stb_image.h:4481
namespace f4m_140b47230 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

uint8_t* stbi_do_png(stbi__png* p, int* x, int* y, int* comp, int req_comp);  // stbi__do_png

// stbi__png_load
uint8_t* stbi_png_load(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png(&p, x, y, comp, req_comp);
}
}   // namespace f4m_140b47230

// @f4 0x140b47260
// stbi__malloc   stb_image.h:888
namespace f4m_140b47270 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi__malloc: allocates from the game heap (STBI_MALLOC).  src: stb_image (public domain library)
void* stbi_malloc_f(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_140b47270

// @f4 0x140b472b0
// stbi__load_main   stb_image.h:928
namespace f4m_140b472c0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

int stbi_check_png_header(stbi__context* s);                                                       // stbi__check_png_header
uint8_t* stbi_do_png(stbi__png* p, int* x, int* y, int* comp, int req_comp);             // stbi__do_png

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
inline int PngTest(stbi__context* s)
{
    int r = stbi_check_png_header(s);
    Rewind(s);
    return r;
}

// stbi__png_load
inline uint8_t* PngLoad(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png(&p, x, y, comp, req_comp);
}

// stbi__load_main (PNG only): decodes the image, or fails with "unknown image type".
uint8_t* stbi_load_main(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    if (PngTest(s))
        return PngLoad(s, x, y, comp, req_comp);
    stbi_g_failure_reason = "unknown image type";
    return 0;
}
}   // namespace f4m_140b472c0

// @f4 0x140b47340
// stbi__load_flip   stb_image.h:968
namespace f4m_140b47350 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

extern int stbi_vertically_flip_on_load;  // stbi__vertically_flip_on_load

uint8_t* stbi_load_main(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_main

// stbi__load_flip: loads the image, flipping it vertically when that option is set.
uint8_t* stbi_load_flip(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    uint8_t* result = stbi_load_main(s, x, y, comp, req_comp);

    if (stbi_vertically_flip_on_load && result != 0)
    {
        int w = *x, h = *y;
        int depth = req_comp ? req_comp : *comp;
        int row, col, z;
        uint8_t temp;

        for (row = 0; row < (h >> 1); row++)
        {
            for (col = 0; col < w; col++)
            {
                for (z = 0; z < depth; z++)
                {
                    temp = result[(row * w + col) * depth + z];
                    result[(row * w + col) * depth + z] = result[((h - row - 1) * w + col) * depth + z];
                    result[((h - row - 1) * w + col) * depth + z] = temp;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140b47350

// @f4 0x140b47430
// stbi__get8   stb_image.h:1216
namespace f4m_140b47440 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

void stbi_refill_buffer(stbi__context* s);  // stbi__refill_buffer

// stbi__get8: the next input byte, or 0 past the end.
uint8_t stbi_get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer(s);
        return *s->img_buffer++;
    }
    return 0;
}
}   // namespace f4m_140b47440

// @f4 0x140b47490
// stbi__skip   stb_image.h:1239
namespace f4m_140b474a0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__skip: skips n input bytes (to the end when n is negative).
void stbi_skip(stbi__context* s, int n)
{
    if (n < 0)
    {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            s->img_buffer = s->img_buffer_end;
            (s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}
}   // namespace f4m_140b474a0

// @f4 0x140b474f0
// stbi__getn   stb_image.h:1256
namespace f4m_140b47500 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__getn: reads n bytes into buffer; returns whether all of them were available.
int stbi_getn(stbi__context* s, uint8_t* buffer, int n)
{
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            int res, count;
            memcpy(buffer, s->img_buffer, blen);
            count = (s->io.read)(s->io_user_data, (char*)buffer + blen, n - blen);
            res = (count == (n - blen));
            s->img_buffer = s->img_buffer_end;
            return res;
        }
    }
    if (s->img_buffer + n <= s->img_buffer_end)
    {
        memcpy(buffer, s->img_buffer, n);
        s->img_buffer += n;
        return 1;
    }
    else
        return 0;
}
}   // namespace f4m_140b47500

// @f4 0x140b475c0
// stbi__get16be   stb_image.h:1280
namespace f4m_140b475d0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

void stbi_refill_buffer(stbi__context* s);  // stbi__refill_buffer

// stbi__get8 (stbi_inline): the next input byte, or 0 past the end.
__forceinline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__get16be: a big-endian 16-bit value.
int stbi_get16be(stbi__context* s)
{
    int z = Get8(s);
    return (z << 8) + Get8(s);
}
}   // namespace f4m_140b475d0

// @f4 0x140b47680
// stbi__get32be   stb_image.h:1286
namespace f4m_140b47690 {
struct stbi__context;

int stbi_get16be(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.  src: stb_image (public domain library)
uint32_t stbi_get32be(stbi__context* s)
{
    uint32_t z = stbi_get16be(s);
    return (z << 16) + stbi_get16be(s);
}
}   // namespace f4m_140b47690

// @f4 0x140b476e0
// stbi__convert_format   stb_image.h:1323
namespace f4m_140b476f0 {
// src: stb_image (public domain / MIT, Sean Barrett), stbi_convert_format: converts
// an 8-bit image between 1-4 channels, using the game's memory manager.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char* stbi_g_failure_reason;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static inline void* stbi_malloc(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline void stbi_free(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

static inline uint8_t compute_y(int r, int g, int b)
{
    return (uint8_t)(((r * 77) + (g * 150) + (29 * b)) >> 8);
}

uint8_t* stbi_convert_format(uint8_t* data, int img_n, int req_comp, unsigned int x, unsigned int y)
{
    int i, j;
    uint8_t* good;

    if (req_comp == img_n)
        return data;

    good = (uint8_t*)stbi_malloc(req_comp * x * y);
    if (good == 0) {
        stbi_free(data);
        stbi_g_failure_reason = "outofmem";
        return 0;
    }

    for (j = 0; j < (int)y; ++j) {
        uint8_t* src = data + j * x * img_n;
        uint8_t* dest = good + j * x * req_comp;

        switch (img_n * 8 + req_comp) {
        case 1 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 2) dest[0] = src[0], dest[1] = 255;
            break;
        case 1 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 1 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = 255;
            break;
        case 2 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 1) dest[0] = src[0];
            break;
        case 2 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 2 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = src[1];
            break;
        case 3 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 4) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2], dest[3] = 255;
            break;
        case 3 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 3 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = 255;
            break;
        case 4 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 4 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = src[3];
            break;
        case 4 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 3) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2];
            break;
        default:
            break;
        }
    }

    stbi_free(data);
    return good;
}
}   // namespace f4m_140b476f0

// @f4 0x140b47c50
// stbi__zbuild_huffman   stb_image.h:3473
namespace f4m_140b47c60 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image by Sean Barrett (public domain / MIT licence)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

// stbi__bitreverse16 (stbi_inline)
static inline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
static inline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__zbuild_huffman: builds the canonical Huffman table (and the 9-bit fast table) from code lengths.
int stbi_zbuild_huffman(stbi__zhuffman* z, uint8_t* sizelist, int num)
{
    int i, k = 0;
    int code, next_code[16], sizes[17];

    // memset(sizes, 0, sizeof(sizes)) in stb; split in two so it is expanded inline here.
    memset(sizes, 0, 32);
    memset(sizes + 8, 0, 36);
    memset(z->fast, 0, sizeof(z->fast));
    for (i = 0; i < num; ++i)
        ++sizes[sizelist[i]];
    sizes[0] = 0;
    for (i = 1; i < 16; ++i)
        if (sizes[i] > (1 << i))
            return Fail("bad sizes");
    code = 0;
    for (i = 1; i < 16; ++i)
    {
        next_code[i] = code;
        z->firstcode[i] = (uint16_t)code;
        z->firstsymbol[i] = (uint16_t)k;
        code = (code + sizes[i]);
        if (sizes[i])
            if (code - 1 >= (1 << i))
                return Fail("bad codelengths");
        z->maxcode[i] = code << (16 - i);
        code <<= 1;
        k += sizes[i];
    }
    z->maxcode[16] = 0x10000;
    for (i = 0; i < num; ++i)
    {
        int s = sizelist[i];
        if (s)
        {
            int c = next_code[s] - z->firstcode[s] + z->firstsymbol[s];
            uint16_t fastv = (uint16_t)((s << 9) | i);
            z->size[c] = (uint8_t)s;
            z->value[c] = (uint16_t)i;
            if (s <= 9)
            {
                int j = BitReverse(next_code[s], s);
                while (j < (1 << 9))
                {
                    z->fast[j] = fastv;
                    j += (1 << s);
                }
            }
            ++next_code[s];
        }
    }
    return 1;
}
}   // namespace f4m_140b47c60

// @f4 0x140b47fb0
// stbi__zhuffman_decode_slowpath   stb_image.h:3565
namespace f4m_140b47fc0 {
// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

// stb_image Huffman table (9-bit fast lookup).  src: stb_image
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stbi__bitreverse16 (stbi_inline)
__forceinline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
__forceinline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// stbi__zhuffman_decode_slowpath: decodes a code longer than the fast table covers.
int stbi_zhuffman_decode_slowpath(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s, k;
    k = BitReverse(a->code_buffer, 16);
    for (s = 9 + 1;; ++s)
        if (k < z->maxcode[s])
            break;
    if (s == 16)
        return -1;
    b = (k >> (16 - s)) - z->firstcode[s] + z->firstsymbol[s];
    a->code_buffer >>= s;
    a->num_bits -= s;
    return z->value[b];
}
}   // namespace f4m_140b47fc0

// @f4 0x140b48120
// stbi__zexpand   stb_image.h:3597
namespace f4m_140b48130 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Reallocate(MemoryManager* manager, void* memory, size_t size, uint32_t alignment, bool aligned);

// Resizes a game-heap block, setting the heap up first if needed (STBI_REALLOC).
inline void* GameHeapRealloc(void* memory, size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Reallocate(&DAT_1438cc980, memory, size, 0, false);
}

// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

// stbi__zexpand: makes room for n more output bytes, doubling the buffer as needed.
int stbi_zexpand(stbi__zbuf* z, char* zout, int n)
{
    char* q;
    int cur, limit;
    z->zout = zout;
    if (!z->z_expandable)
    {
        stbi_g_failure_reason = "output buffer limit";
        return 0;
    }
    cur = (int)(z->zout - z->zout_start);
    limit = (int)(z->zout_end - z->zout_start);
    while (cur + n > limit)
        limit *= 2;
    q = (char*)GameHeapRealloc(z->zout_start, limit);
    if (q == 0)
    {
        stbi_g_failure_reason = "outofmem";
        return 0;
    }
    z->zout_start = q;
    z->zout = q + cur;
    z->zout_end = q + limit;
    return 1;
}
}   // namespace f4m_140b48130

// @f4 0x140b48220
// stbi__parse_huffman_block   stb_image.h:3629
namespace f4m_140b48230 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image (public domain library)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
    stbi__zhuffman z_length;    // 0x34
    stbi__zhuffman z_distance;
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason
extern int stbi_zlength_base[31];      // stbi__zlength_base
extern int stbi_zlength_extra[31];      // stbi__zlength_extra
extern int stbi_zdist_base[32];      // stbi__zdist_base
extern int stbi_zdist_extra[32];      // stbi__zdist_extra

int stbi_zhuffman_decode_slowpath(stbi__zbuf* a, stbi__zhuffman* z);   // stbi__zhuffman_decode_slowpath
int stbi_zexpand(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__zhuffman_decode (stbi_inline)
__forceinline int ZHuffmanDecode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16)
        FillBits(a);
    b = z->fast[a->code_buffer & ((1 << 9) - 1)];
    if (b)
    {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath(a, z);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__parse_huffman_block: decodes one Huffman-coded deflate block into the output.
int stbi_parse_huffman_block(stbi__zbuf* a)
{
    char* zout = a->zout;
    for (;;)
    {
        int z = ZHuffmanDecode(a, &a->z_length);
        if (z < 256)
        {
            if (z < 0)
                return Fail("bad huffman code");
            if (zout >= a->zout_end)
            {
                if (!stbi_zexpand(a, zout, 1))
                    return 0;
                zout = a->zout;
            }
            *zout++ = (char)z;
        }
        else
        {
            uint8_t* p;
            int len, dist;
            if (z == 256)
            {
                a->zout = zout;
                return 1;
            }
            z -= 257;
            len = stbi_zlength_base[z];
            if (stbi_zlength_extra[z])
                len += ZReceive(a, stbi_zlength_extra[z]);
            z = ZHuffmanDecode(a, &a->z_distance);
            if (z < 0)
                return Fail("bad huffman code");
            dist = stbi_zdist_base[z];
            if (stbi_zdist_extra[z])
                dist += ZReceive(a, stbi_zdist_extra[z]);
            if (zout - a->zout_start < dist)
                return Fail("bad dist");
            if (zout + len > a->zout_end)
            {
                if (!stbi_zexpand(a, zout, len))
                    return 0;
                zout = a->zout;
            }
            p = (uint8_t*)(zout - dist);
            if (dist == 1)
            {
                uint8_t v = *p;
                if (len)
                {
                    do
                        *zout++ = v;
                    while (--len);
                }
            }
            else
            {
                if (len)
                {
                    do
                        *zout++ = *p++;
                    while (--len);
                }
            }
        }
    }
}
}   // namespace f4m_140b48230

// @f4 0x140b48540
// stbi__compute_huffman_codes   stb_image.h:3671
#pragma push_macro("STBI__ZFAST_BITS")
#pragma push_macro("STBI__ZFAST_MASK")
#pragma push_macro("stbi__err")
namespace f4m_140b48550 {
// stb_image's zlib decoder: reads the dynamic Huffman code lengths of a deflate block.
// src: the "bad codelengths" string in the executable; this is stb_image's stbi__compute_huffman_codes.

typedef unsigned char stbi_uc;
typedef unsigned short stbi__uint16;

#define STBI__ZFAST_BITS 9
#define STBI__ZFAST_MASK ((1 << STBI__ZFAST_BITS) - 1)

struct stbi__zhuffman
{
    stbi__uint16 fast[1 << STBI__ZFAST_BITS];  // 000
    stbi__uint16 firstcode[16];                // 400
    int maxcode[17];                           // 420
    stbi__uint16 firstsymbol[16];              // 464
    stbi_uc size[288];                         // 484
    stbi__uint16 value[288];                   // 5A4
};

struct stbi__zbuf
{
    stbi_uc* zbuffer;          // 00
    stbi_uc* zbuffer_end;      // 08
    int num_bits;              // 10
    unsigned int code_buffer;  // 14
    char* zout;                // 18
    char* zout_start;          // 20
    char* zout_end;            // 28
    int z_expandable;          // 30
    stbi__zhuffman z_length;   // 34
    stbi__zhuffman z_distance; // 818
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason
// length_dezigzag: { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 }
extern stbi_uc length_dezigzag_f[19];

int stbi_zbuild_huffman(stbi__zhuffman* z, stbi_uc* sizelist, int num);  // stbi__zbuild_huffman
int stbi_zhuffman_decode_slowpath(stbi__zbuf* a, stbi__zhuffman* z);               // stbi__zhuffman_decode_slowpath

static int stbi__err(const char* str)
{
    stbi_g_failure_reason = str;
    return 0;
}

#define stbi__err(x, y) stbi__err(x)

__forceinline static stbi_uc stbi__zget8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end) return 0;
    return *z->zbuffer++;
}

static void stbi__fill_bits(stbi__zbuf* z)
{
    do {
        z->code_buffer |= (unsigned int)stbi__zget8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

__forceinline static unsigned int stbi__zreceive(stbi__zbuf* z, int n)
{
    unsigned int k;
    if (z->num_bits < n) stbi__fill_bits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

__forceinline static int stbi__zhuffman_decode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16) stbi__fill_bits(a);
    b = z->fast[a->code_buffer & STBI__ZFAST_MASK];
    if (b) {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath(a, z);
}

int stbi_compute_huffman_codes(stbi__zbuf* a)
{
    stbi__zhuffman z_codelength;
    stbi_uc lencodes[286 + 32 + 137];  // padding for maximum single op
    stbi_uc codelength_sizes[19];
    int i, n;

    int hlit = stbi__zreceive(a, 5) + 257;
    int hdist = stbi__zreceive(a, 5) + 1;
    int hclen = stbi__zreceive(a, 4) + 4;

    memset(codelength_sizes, 0, sizeof(codelength_sizes));
    for (i = 0; i < hclen; ++i) {
        int s = stbi__zreceive(a, 3);
        codelength_sizes[length_dezigzag_f[i]] = (stbi_uc)s;
    }
    if (!stbi_zbuild_huffman(&z_codelength, codelength_sizes, 19)) return 0;

    n = 0;
    while (n < hlit + hdist) {
        int c = stbi__zhuffman_decode(a, &z_codelength);
        if (c >= 19 || c < 0) return stbi__err("bad codelengths", "Corrupt PNG");
        if (c < 16)
            lencodes[n++] = (stbi_uc)c;
        else if (c == 16) {
            c = stbi__zreceive(a, 2) + 3;
            memset(lencodes + n, lencodes[n - 1], c);
            n += c;
        } else if (c == 17) {
            c = stbi__zreceive(a, 3) + 3;
            memset(lencodes + n, 0, c);
            n += c;
        } else {
            c = stbi__zreceive(a, 7) + 11;
            memset(lencodes + n, 0, c);
            n += c;
        }
    }
    if (n != hlit + hdist) return stbi__err("bad codelengths", "Corrupt PNG");
    if (!stbi_zbuild_huffman(&a->z_length, lencodes, hlit)) return 0;
    if (!stbi_zbuild_huffman(&a->z_distance, lencodes + hlit, hdist)) return 0;
    return 1;
}
}   // namespace f4m_140b48550
#pragma pop_macro("STBI__ZFAST_BITS")
#pragma pop_macro("STBI__ZFAST_MASK")
#pragma pop_macro("stbi__err")

// @f4 0x140b48970
// stbi__parse_uncomperssed_block   stb_image.h:3717
namespace f4m_140b48980 {
// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

int stbi_zexpand(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline): the next compressed byte, or 0 past the end.
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits: tops the bit buffer up to more than 24 bits.
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline): takes the next n bits.
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__parse_uncompressed_block: copies a stored deflate block to the output.
int stbi_parse_uncomperssed_block(stbi__zbuf* a)
{
    uint8_t header[4];
    int len, nlen, k;
    if (a->num_bits & 7)
        ZReceive(a, a->num_bits & 7);
    k = 0;
    while (a->num_bits > 0)
    {
        header[k++] = (uint8_t)(a->code_buffer & 255);
        a->code_buffer >>= 8;
        a->num_bits -= 8;
    }
    while (k < 4)
        header[k++] = ZGet8(a);
    len = header[1] * 256 + header[0];
    nlen = header[3] * 256 + header[2];
    if (nlen != (len ^ 0xffff))
        return Fail("zlib corrupt");
    if (a->zbuffer + len > a->zbuffer_end)
        return Fail("read past buffer");
    if (a->zout + len > a->zout_end)
        if (!stbi_zexpand(a, a->zout, len))
            return 0;
    memcpy(a->zout, a->zbuffer, len);
    a->zbuffer += len;
    a->zout += len;
    return 1;
}
}   // namespace f4m_140b48980

// @f4 0x140b48af0
// stbi__parse_zlib_header   stb_image.h:3746
namespace f4m_140b48b00 {
// stb_image zlib input state; only the input window is used here.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;  // 0x08
};

extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

// stbi__zget8: the next compressed byte, or 0 past the end.
inline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason = reason;
    return 0;
}

// stbi__parse_zlib_header: checks the CMF/FLG pair of a zlib stream.
int stbi_parse_zlib_header(stbi__zbuf* a)
{
    int cmf = ZGet8(a);
    int cm = cmf & 15;
    int flg = ZGet8(a);
    if ((cmf * 256 + flg) % 31 != 0)
        return Fail("bad zlib header");
    if (flg & 32)
        return Fail("no preset dict");
    if (cm != 8)
        return Fail("bad compression");
    return 1;
}
}   // namespace f4m_140b48b00

// @f4 0x140b48ba0
// stbi__init_zdefaults   stb_image.h:3761
namespace f4m_140b48bb0 {
extern uint8_t stbi_zdefault_length[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance[32];   // stbi__zdefault_distance

// stbi__init_zdefaults: code lengths of the fixed deflate Huffman tables.  src: stb_image (public domain library)
void stbi_init_zdefaults()
{
    int i;
    for (i = 0; i <= 143; ++i) stbi_zdefault_length[i] = 8;
    for (; i <= 255; ++i) stbi_zdefault_length[i] = 9;
    for (; i <= 279; ++i) stbi_zdefault_length[i] = 7;
    for (; i <= 287; ++i) stbi_zdefault_length[i] = 8;

    for (i = 0; i <= 31; ++i) stbi_zdefault_distance[i] = 5;
}
}   // namespace f4m_140b48bb0

// @f4 0x140b48c60
// stbi__parse_zlib   stb_image.h:3772
namespace f4m_140b48c70 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image (public domain library)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
    stbi__zhuffman z_length;    // 0x34
    stbi__zhuffman z_distance;
};

extern uint8_t stbi_zdefault_length[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance[32];   // stbi__zdefault_distance

int stbi_parse_zlib_header(stbi__zbuf* a);                                         // stbi__parse_zlib_header
int stbi_parse_uncomperssed_block(stbi__zbuf* a);                                         // stbi__parse_uncompressed_block
void stbi_init_zdefaults();                                                     // stbi__init_zdefaults
int stbi_zbuild_huffman(stbi__zhuffman* z, uint8_t* sizelist, int num);        // stbi__zbuild_huffman
int stbi_compute_huffman_codes(stbi__zbuf* a);                                         // stbi__compute_huffman_codes
int stbi_parse_huffman_block(stbi__zbuf* a);                                         // stbi__parse_huffman_block

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__parse_zlib: inflates every deflate block of the stream.
int stbi_parse_zlib(stbi__zbuf* a, int parse_header)
{
    int final, type;
    if (parse_header)
        if (!stbi_parse_zlib_header(a))
            return 0;
    a->num_bits = 0;
    a->code_buffer = 0;
    do
    {
        final = ZReceive(a, 1);
        type = ZReceive(a, 2);
        if (type == 0)
        {
            if (!stbi_parse_uncomperssed_block(a))
                return 0;
        }
        else if (type == 3)
        {
            return 0;
        }
        else
        {
            if (type == 1)
            {
                if (!stbi_zdefault_distance[31])
                    stbi_init_zdefaults();
                if (!stbi_zbuild_huffman(&a->z_length, stbi_zdefault_length, 288))
                    return 0;
                if (!stbi_zbuild_huffman(&a->z_distance, stbi_zdefault_distance, 32))
                    return 0;
            }
            else
            {
                if (!stbi_compute_huffman_codes(a))
                    return 0;
            }
            if (!stbi_parse_huffman_block(a))
                return 0;
        }
    } while (!final);
    return 1;
}
}   // namespace f4m_140b48c70

// @f4 0x140b48df0
// stbi__get_chunk_header   stb_image.h:3904
namespace f4m_140b48e00 {
struct stbi__context;

// PNG chunk header.  src: stb_image (public domain library)
struct stbi__pngchunk
{
    uint32_t length;
    uint32_t type;
};

int stbi_get16be(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.
static uint32_t Get32be(stbi__context* s)
{
    uint32_t z = stbi_get16be(s);
    return (z << 16) + stbi_get16be(s);
}

// stbi__get_chunk_header: reads a chunk's length and type.
stbi__pngchunk stbi_get_chunk_header(stbi__context* s)
{
    stbi__pngchunk c;
    c.length = Get32be(s);
    c.type = Get32be(s);
    return c;
}
}   // namespace f4m_140b48e00

// @f4 0x140b48e50
// stbi__check_png_header   stb_image.h:3912
namespace f4m_140b48e60 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
};

extern const char* stbi_g_failure_reason;          // stbi__g_failure_reason
extern const uint8_t png_sig_f[8];     // png_sig: 137 80 78 71 13 10 26 10

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
static void RefillBuffer(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}

// stbi__get8: the next input byte, or 0 past the end.
inline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        RefillBuffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__check_png_header: verifies the eight-byte PNG signature.
int stbi_check_png_header(stbi__context* s)
{
    for (int i = 0; i < 8; ++i)
    {
        if (Get8(s) != png_sig_f[i])
        {
            stbi_g_failure_reason = "bad png sig";
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140b48e60

// @f4 0x140b48f50
// stbi__paeth   stb_image.h:3948
namespace f4m_140b48f60 {
// stbi__paeth: the PNG Paeth predictor.  src: stb_image (public domain library)
int stbi_paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc)
        return a;
    if (pb <= pc)
        return b;
    return c;
}
}   // namespace f4m_140b48f60

// @f4 0x140b48fc0
// stbi__create_png_image_raw   stb_image.h:3962
namespace f4m_140b48fd0 {
// src: stb_image by Sean Barrett (public domain / MIT licence), stbi__create_png_image_raw:
// undoes the PNG row filters into the output image, then expands 1/2/4-bit rows to bytes.
// The allocation goes through the game's memory manager.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char* stbi_g_failure_reason;                 // stbi__g_failure_reason
extern unsigned char first_row_filter_f[5];            // first_row_filter
extern unsigned char stbi_depth_scale_table[9];            // stbi__depth_scale_table
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

static inline void* stbi__malloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline int stbi__err(const char* str)
{
    stbi_g_failure_reason = str;
    return 0;
}

struct stbi__context
{
    stbi__uint32 img_x, img_y;
    int img_n, img_out_n;
};

struct stbi__png
{
    stbi__context* s;
    stbi_uc* idata;
    stbi_uc* expanded;
    stbi_uc* out;
};

enum {
    STBI__F_none = 0,
    STBI__F_sub = 1,
    STBI__F_up = 2,
    STBI__F_avg = 3,
    STBI__F_paeth = 4,
    // synthetic filters used for first scanline to avoid needing a dummy row of 0s
    STBI__F_avg_first,
    STBI__F_paeth_first
};

static inline int stbi__paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

static inline stbi_uc STBI__BYTECAST(int x) { return (stbi_uc) (x & 255); } // truncate int to byte without warnings

// src: PC_PDB_2019 0x140b48fd0
int stbi__create_png_image_raw(stbi__png* a, stbi_uc* raw, stbi__uint32 raw_len, int out_n, stbi__uint32 x, stbi__uint32 y, int depth, int color)
{
    stbi__context* s = a->s;
    stbi__uint32 i, j, stride = x * out_n;
    stbi__uint32 img_len, img_width_bytes;
    int k;
    int img_n = s->img_n; // copy it into a local for later

    a->out = (stbi_uc*) stbi__malloc(x * y * out_n); // extra bytes to write off the end into
    if (!a->out) return stbi__err("outofmem");

    img_width_bytes = (((img_n * x * depth) + 7) >> 3);
    img_len = (img_width_bytes + 1) * y;
    if (s->img_x == x && s->img_y == y) {
        if (raw_len != img_len) return stbi__err("not enough pixels");
    } else { // interlaced:
        if (raw_len < img_len) return stbi__err("not enough pixels");
    }

    for (j = 0; j < y; ++j) {
        stbi_uc* cur = a->out + stride * j;
        stbi_uc* prior = cur - stride;
        int filter = *raw++;
        int filter_bytes = img_n;
        int width = x;
        if (filter > 4)
            return stbi__err("invalid filter");

        if (depth < 8) {
            cur += x * out_n - img_width_bytes; // store output to the rightmost img_len bytes, so we can decode in place
            filter_bytes = 1;
            width = img_width_bytes;
        }

        // if first row, use special filter that doesn't sample previous row
        if (j == 0) filter = first_row_filter_f[filter];

        // handle first byte explicitly
        for (k = 0; k < filter_bytes; ++k) {
            switch (filter) {
            case STBI__F_none       : cur[k] = raw[k]; break;
            case STBI__F_sub        : cur[k] = raw[k]; break;
            case STBI__F_up         : cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg        : cur[k] = STBI__BYTECAST(raw[k] + (prior[k] >> 1)); break;
            case STBI__F_paeth      : cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(0, prior[k], 0)); break;
            case STBI__F_avg_first  : cur[k] = raw[k]; break;
            case STBI__F_paeth_first: cur[k] = raw[k]; break;
            }
        }

        if (depth == 8) {
            if (img_n != out_n)
                cur[img_n] = 255; // first pixel
            raw += img_n;
            cur += out_n;
            prior += out_n;
        } else {
            raw += 1;
            cur += 1;
            prior += 1;
        }

        // this is a little gross, so that we don't switch per-pixel or per-component
        if (depth < 8 || img_n == out_n) {
            int nk = (width - 1) * img_n;
            switch (filter) {
            // "none" filter turns into a memcpy here; make that explicit.
            case STBI__F_none:         memcpy(cur, raw, nk); break;
            case STBI__F_sub: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + cur[k - filter_bytes]); break;
            case STBI__F_up: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + ((prior[k] + cur[k - filter_bytes]) >> 1)); break;
            case STBI__F_paeth: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - filter_bytes], prior[k], prior[k - filter_bytes])); break;
            case STBI__F_avg_first: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + (cur[k - filter_bytes] >> 1)); break;
            case STBI__F_paeth_first: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - filter_bytes], 0, 0)); break;
            }
            raw += nk;
        } else {
            switch (filter) {
            case STBI__F_none:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = raw[k]; break;
            case STBI__F_sub:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + cur[k - out_n]); break;
            case STBI__F_up:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + ((prior[k] + cur[k - out_n]) >> 1)); break;
            case STBI__F_paeth:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - out_n], prior[k], prior[k - out_n])); break;
            case STBI__F_avg_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + (cur[k - out_n] >> 1)); break;
            case STBI__F_paeth_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - out_n], 0, 0)); break;
            }
        }
    }

    // we make a separate pass to expand bits to pixels; for performance,
    // this could run two scanlines behind the above code, so it won't
    // intefere with filtering but will still be in the cache.
    if (depth < 8) {
        for (j = 0; j < y; ++j) {
            stbi_uc* cur = a->out + stride * j;
            stbi_uc* in  = a->out + stride * j + x * out_n - img_width_bytes;
            // unpack 1/2/4-bit into a 8-bit buffer. allows us to keep the common 8-bit path optimal at minimal cost for 1/2/4-bit
            // png guarante byte alignment, if width is not multiple of 8/4/2 we'll decode dummy trailing data that will be skipped in the later loop
            stbi_uc scale = (color == 0) ? stbi_depth_scale_table[depth] : 1; // scale grayscale values to 0..255 range

            // note that the final byte might overshoot and write more data than desired.
            // we can allocate enough data that this never writes out of memory, but it
            // could also overwrite the next scanline. can it overwrite non-empty data
            // on the next scanline? yes, consider 1-pixel-wide scanlines with 1-bit-per-pixel.
            // so we need to explicitly clamp the final ones

            if (depth == 4) {
                for (k = x * img_n; k >= 2; k -= 2, ++in) {
                    *cur++ = scale * ((*in >> 4)       );
                    *cur++ = scale * ((*in     ) & 0x0f);
                }
                if (k > 0) *cur++ = scale * ((*in >> 4)       );
            } else if (depth == 2) {
                for (k = x * img_n; k >= 4; k -= 4, ++in) {
                    *cur++ = scale * ((*in >> 6)       );
                    *cur++ = scale * ((*in >> 4) & 0x03);
                    *cur++ = scale * ((*in >> 2) & 0x03);
                    *cur++ = scale * ((*in     ) & 0x03);
                }
                if (k > 0) *cur++ = scale * ((*in >> 6)       );
                if (k > 1) *cur++ = scale * ((*in >> 4) & 0x03);
                if (k > 2) *cur++ = scale * ((*in >> 2) & 0x03);
            } else if (depth == 1) {
                for (k = x * img_n; k >= 8; k -= 8, ++in) {
                    *cur++ = scale * ((*in >> 7)       );
                    *cur++ = scale * ((*in >> 6) & 0x01);
                    *cur++ = scale * ((*in >> 5) & 0x01);
                    *cur++ = scale * ((*in >> 4) & 0x01);
                    *cur++ = scale * ((*in >> 3) & 0x01);
                    *cur++ = scale * ((*in >> 2) & 0x01);
                    *cur++ = scale * ((*in >> 1) & 0x01);
                    *cur++ = scale * ((*in     ) & 0x01);
                }
                if (k > 0) *cur++ = scale * ((*in >> 7)       );
                if (k > 1) *cur++ = scale * ((*in >> 6) & 0x01);
                if (k > 2) *cur++ = scale * ((*in >> 5) & 0x01);
                if (k > 3) *cur++ = scale * ((*in >> 4) & 0x01);
                if (k > 4) *cur++ = scale * ((*in >> 3) & 0x01);
                if (k > 5) *cur++ = scale * ((*in >> 2) & 0x01);
                if (k > 6) *cur++ = scale * ((*in >> 1) & 0x01);
            }
            if (img_n != out_n) {
                // insert alpha = 255
                stbi_uc* cur = a->out + stride * j;
                int i;
                if (img_n == 1) {
                    for (i = x - 1; i >= 0; --i) {
                        cur[i * 2 + 1] = 255;
                        cur[i * 2 + 0] = cur[i];
                    }
                } else {
                    for (i = x - 1; i >= 0; --i) {
                        cur[i * 4 + 3] = 255;
                        cur[i * 4 + 2] = cur[i * 3 + 2];
                        cur[i * 4 + 1] = cur[i * 3 + 1];
                        cur[i * 4 + 0] = cur[i * 3 + 0];
                    }
                }
            }
        }
    }

    return 1;
}
}   // namespace f4m_140b48fd0

// @f4 0x140b49d00
// stbi__create_png_image   stb_image.h:4140
namespace f4m_140b49d10 {
struct ImageHeader {
    unsigned int width;
    unsigned int height;
    int bitsPerPixel;
};

struct Image {
    ImageHeader* header;
    uint8_t field_08[16];
    uint8_t* pixels;
};

struct HeapManager;

extern int DAT_1438cce00;
extern HeapManager DAT_1438cc980;

void MemoryManager_UpdateInitState(HeapManager* heap, int* initState);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, unsigned int alignment, bool flag);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, int alignment);
int stbi_create_png_image_raw(Image* image, uint8_t* source, int remaining, int elementSize, int columns, int rows, int param5, int param6);

static inline void* AllocMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

static inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Interlaced image: decode seven passes and scatter each into the full-size buffer.
int stbi_create_png_image(Image* image, uint8_t* source, int remaining, int elementSize, int param5, int param6, int interlaced)
{
    if (interlaced == 0)
        return stbi_create_png_image_raw(image, source, remaining, elementSize, image->header->width, image->header->height, param5, param6);

    size_t totalSize = image->header->height * image->header->width * elementSize;
    uint8_t* buffer = static_cast<uint8_t*>(AllocMemory(totalSize));

    for (int pass = 0; pass < 7; ++pass) {
        const int startColumn[7] = { 0, 4, 0, 2, 0, 1, 0 };
        const int startRow[7] = { 0, 0, 4, 0, 2, 0, 1 };
        const int columnStep[7] = { 8, 8, 4, 4, 2, 2, 1 };
        const int rowStep[7] = { 8, 8, 8, 4, 4, 2, 2 };

        int columns = (image->header->width - startColumn[pass] + columnStep[pass] - 1) / columnStep[pass];
        int rows = (image->header->height - startRow[pass] + rowStep[pass] - 1) / rowStep[pass];
        if (columns && rows) {
            unsigned int passSize = (((image->header->bitsPerPixel * columns * param5 + 7) >> 3) + 1) * rows;
            if (!stbi_create_png_image_raw(image, source, remaining, elementSize, columns, rows, param5, param6)) {
                FreeMemory(buffer);
                return 0;
            }

            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    memcpy(
                        buffer + (row * rowStep[pass] + startRow[pass]) * image->header->width * elementSize + (column * columnStep[pass] + startColumn[pass]) * elementSize,
                        image->pixels + (row * columns + column) * elementSize,
                        elementSize);
                }
            }

            FreeMemory(image->pixels);
            source += passSize;
            remaining -= passSize;
        }
    }
    image->pixels = buffer;
    return 1;
}
}   // namespace f4m_140b49d10

// @f4 0x140b4a0b0
// stbi__compute_transparency   stb_image.h:4182
namespace f4m_140b4a0c0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__compute_transparency: clears alpha where the pixel equals the tRNS colour tc.
int stbi_compute_transparency(stbi__png* z, uint8_t tc[3], int out_n)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (out_n == 2)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            p[1] = (p[0] == tc[0] ? 0 : 255);
            p += 2;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            if (p[0] == tc[0] && p[1] == tc[1] && p[2] == tc[2])
                p[3] = 0;
            p += 4;
        }
    }
    return 1;
}
}   // namespace f4m_140b4a0c0

// @f4 0x140b4a130
// stbi__expand_png_palette   stb_image.h:4207
namespace f4m_140b4a140 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Allocates from the game heap, setting the heap up first if needed (STBI_MALLOC).
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// stb_image decoder input state; only the image size is used here.  src: stb_image (public domain library)
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__expand_png_palette: replaces the palette indices in out with 3- or 4-byte palette colours.
int stbi_expand_png_palette(stbi__png* a, uint8_t* palette, int len, int pal_img_n)
{
    uint32_t i, pixel_count = a->s->img_x * a->s->img_y;
    uint8_t *p, *temp_out, *orig = a->out;

    p = (uint8_t*)GameHeapAlloc(pixel_count * pal_img_n);
    if (p == 0)
    {
        stbi_g_failure_reason = "outofmem";
        return 0;
    }

    temp_out = p;

    if (pal_img_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p += 3;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p[3] = palette[n + 3];
            p += 4;
        }
    }
    GameHeapFree(a->out);
    a->out = temp_out;

    (void)len;

    return 1;
}
}   // namespace f4m_140b4a140

// @f4 0x140b4a2a0
// stbi__de_iphone   stb_image.h:4257
namespace f4m_140b4a2b0 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

extern int stbi_unpremultiply_on_load;  // stbi__unpremultiply_on_load

// stbi__de_iphone: turns Apple's BGR(A) PNGs into RGB(A), unpremultiplying alpha when asked.
void stbi_de_iphone(stbi__png* z)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (s->img_out_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            uint8_t t = p[0];
            p[0] = p[2];
            p[2] = t;
            p += 3;
        }
    }
    else
    {
        if (stbi_unpremultiply_on_load)
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t a = p[3];
                uint8_t t = p[0];
                if (a)
                {
                    p[0] = p[2] * 255 / a;
                    p[1] = p[1] * 255 / a;
                    p[2] = t * 255 / a;
                }
                else
                {
                    p[0] = p[2];
                    p[2] = t;
                }
                p += 4;
            }
        }
        else
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t t = p[0];
                p[0] = p[2];
                p[2] = t;
                p += 4;
            }
        }
    }
}
}   // namespace f4m_140b4a2b0

// @f4 0x140b4a370
// stbi__parse_png_file   stb_image.h:4301
namespace f4m_140b4a380 {
// PNG header and chunk parser from the image loader.
// src: stb_image (public domain), stbi__parse_png_file

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

struct stbi__context {
    stbi__uint32 img_x, img_y;
    int img_n, img_out_n;
    struct {
        void *read;
        void *skip;
        void *eof;
    } io;
    void *io_user_data;
    int read_from_callbacks;
    int buflen;
    stbi_uc buffer_start[128];
    stbi_uc *img_buffer, *img_buffer_end;
    stbi_uc *img_buffer_original, *img_buffer_original_end;
};

struct stbi__png {
    stbi__context *s;
    stbi_uc *idata, *expanded, *out;
};

struct stbi__pngchunk {
    stbi__uint32 length;
    stbi__uint32 type;
};

extern const char *stbi_g_failure_reason;
extern int stbi_de_iphone_flag;
extern const unsigned char stbi_depth_scale_table[9];
extern char DAT_14377e928[];

void stbi_refill_buffer(stbi__context *s);
unsigned int stbi_get16be(stbi__context *s);
int stbi_getn(stbi__context *s, stbi_uc *out, int len);
void stbi_skip(stbi__context *s, int n);
int stbi_check_png_header(stbi__context *s);
void *stbi_zlib_decode_malloc_guesssize_headerflag_f(void *data, int len, int raw_len, int *out_len, int flag);
int stbi_create_png_image(stbi__png *z, stbi_uc *expanded, stbi__uint32 raw_len, int out_n, int depth, int color, int interlace);
int stbi_compute_transparency(stbi__png *z, stbi_uc *tc, int out_n);
int stbi_de_iphone(stbi__png *z);
int stbi_expand_png_palette(stbi__png *z, stbi_uc *palette, stbi__uint32 pal_len, int out_n);
void *ourRealloc(void *p, unsigned int size);
void ourFree(void *p);

static inline stbi__uint32 stbi__get16be(stbi__context *s)
{
    return stbi_get16be(s);
}

static inline stbi__uint32 stbi__get32be(stbi__context *s)
{
    stbi__uint32 z = stbi__get16be(s);
    return (z << 16) + stbi__get16be(s);
}

static inline stbi__pngchunk stbi__get_chunk_header(stbi__context *s)
{
    stbi__pngchunk c;
    c.length = stbi__get32be(s);
    c.type = stbi__get32be(s);
    return c;
}

static inline void stbi__skip_local(stbi__context *s, int n)
{
    if (n < 0) {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read) {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n) {
            s->img_buffer = s->img_buffer_end;
            ((void (*)(void *, int))s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}

static inline int stbi__err(const char *str, const char *detail)
{
    stbi_g_failure_reason = str;
    return 0;
}

int stbi_parse_png_file(stbi__png *z, int scan, int req_comp)
{
    stbi_uc palette[1024], pal_img_n = 0;
    stbi_uc has_trans = 0, tc[3];
    stbi__uint32 ioff = 0, idata_limit = 0, i, pal_len = 0;
    int first = 1, k, interlace = 0, color = 0, depth = 0, is_iphone = 0;
    stbi__context *s = z->s;

    z->expanded = 0;
    z->idata = 0;
    z->out = 0;

    if (!stbi_check_png_header(s)) return 0;

    if (scan == 1) return 1;

    for (;;) {
        stbi__pngchunk c = stbi__get_chunk_header(s);
        switch (c.type) {
        case 0x43674249u: // CgBI
            is_iphone = 1;
            stbi__skip_local(s, c.length);
            break;
        case 0x49484452u: { // IHDR
            int comp, filter;
            if (!first) return stbi__err("multiple IHDR", "Corrupt PNG");
            first = 0;
            if (c.length != 13) return stbi__err("bad IHDR len", "Corrupt PNG");
            s->img_x = stbi__get32be(s);
            if (s->img_x > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            s->img_y = stbi__get32be(s);
            if (s->img_y > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                depth = value;
            }
            if (depth != 1 && depth != 2 && depth != 4 && depth != 8)
                return stbi__err("1/2/4/8-bit only", "PNG not supported: 1/2/4/8-bit only");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                color = value;
            }
            if (color > 6) return stbi__err("bad ctype", "Corrupt PNG");
            if (color == 3) pal_img_n = 3;
            else if (color & 1) return stbi__err("bad ctype", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                comp = value;
            }
            if (comp) return stbi__err("bad comp method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                filter = value;
            }
            if (filter) return stbi__err("bad filter method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                interlace = value;
            }
            if (interlace > 1) return stbi__err("bad interlace method", "Corrupt PNG");
            if (!s->img_x || !s->img_y) return stbi__err("0-pixel image", "Corrupt PNG");
            if (!pal_img_n) {
                s->img_n = (color & 2 ? 3 : 1) + (color & 4 ? 1 : 0);
                if ((1u << 30) / s->img_x / s->img_n < s->img_y)
                    return stbi__err("too large", "Image too large to decode");
                if (scan == 2) return 1;
            } else {
                s->img_n = 1;
                if ((1u << 30) / s->img_x / 4 < s->img_y)
                    return stbi__err("too large", "Corrupt PNG");
            }
            break;
        }
        case 0x504c5445u: { // PLTE
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (c.length > 256 * 3) return stbi__err("invalid PLTE", "Corrupt PNG");
            pal_len = c.length / 3;
            if (pal_len * 3 != c.length) return stbi__err("invalid PLTE", "Corrupt PNG");
            for (i = 0; i < pal_len; ++i) {
                stbi_uc *p = palette + i * 4;
                stbi_uc *greenInput, *blueInput;
                {
                    stbi_uc value;
                    if (s->img_buffer < s->img_buffer_end) {
                        value = *s->img_buffer++;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    greenInput = s->img_buffer;
                    p[0] = value;
                }
                {
                    stbi_uc value;
                    if (greenInput < s->img_buffer_end) {
                        value = *greenInput;
                        s->img_buffer = greenInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    blueInput = s->img_buffer;
                    p[1] = value;
                }
                {
                    stbi_uc value;
                    if (blueInput < s->img_buffer_end) {
                        value = *blueInput;
                        s->img_buffer = blueInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    p[2] = value;
                }
                p[3] = 255;
            }
            break;
        }
        case 0x74524e53u: { // tRNS
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (z->idata) return stbi__err("tRNS after IDAT", "Corrupt PNG");
            if (pal_img_n) {
                if (scan == 2) { s->img_n = 4; return 1; }
                if (pal_len == 0) return stbi__err("tRNS before PLTE", "Corrupt PNG");
                if (c.length > pal_len) return stbi__err("bad tRNS len", "Corrupt PNG");
                pal_img_n = 4;
                for (i = 0; i < c.length; ++i)
                    {
                        stbi_uc value;
                        if (s->img_buffer < s->img_buffer_end) {
                            value = *s->img_buffer++;
                        } else if (s->read_from_callbacks) {
                            stbi_refill_buffer(s);
                            value = *s->img_buffer++;
                        } else {
                            value = 0;
                        }
                        palette[i * 4 + 3] = value;
                    }
            } else {
                if (!(s->img_n & 1)) return stbi__err("tRNS with alpha", "Corrupt PNG");
                if (c.length != (stbi__uint32)s->img_n * 2)
                    return stbi__err("bad tRNS len", "Corrupt PNG");
                has_trans = 1;
                for (k = 0; k < s->img_n; ++k)
                    tc[k] = (stbi_uc)(stbi_get16be(s) & 255) * stbi_depth_scale_table[depth];
            }
            break;
        }
        case 0x49444154u: { // IDAT
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (pal_img_n && !pal_len) return stbi__err("no PLTE", "Corrupt PNG");
            if (scan == 2) { s->img_n = pal_img_n; return 1; }
            if ((int)(ioff + c.length) < (int)ioff) return 0;
            if (ioff + c.length > idata_limit) {
                stbi_uc *p;
                if (idata_limit == 0) idata_limit = c.length > 4096 ? c.length : 4096;
                while (ioff + c.length > idata_limit)
                    idata_limit *= 2;
                p = (stbi_uc *)ourRealloc(z->idata, idata_limit);
                if (p == 0) return stbi__err("outofmem", "Out of memory");
                z->idata = p;
            }
            if (!stbi_getn(s, z->idata + ioff, c.length))
                return stbi__err("outofdata", "Corrupt PNG");
            ioff += c.length;
            break;
        }
        case 0x49454e44u: { // IEND
            stbi__uint32 raw_len, bpl;
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (scan != 0) return 1;
            if (z->idata == 0) return stbi__err("no IDAT", "Corrupt PNG");
            bpl = (s->img_x * depth + 7) / 8;
            raw_len = bpl * s->img_y * s->img_n + s->img_y;
            z->expanded = (stbi_uc *)stbi_zlib_decode_malloc_guesssize_headerflag_f(z->idata, ioff, raw_len, (int *)&raw_len, !is_iphone);
            if (z->expanded == 0) return 0;
            ourFree(z->idata);
            z->idata = 0;
            if ((req_comp == s->img_n + 1 && req_comp != 3 && !pal_img_n) || has_trans)
                s->img_out_n = s->img_n + 1;
            else
                s->img_out_n = s->img_n;
            if (!stbi_create_png_image(z, z->expanded, raw_len, s->img_out_n, depth, color, interlace))
                return 0;
            if (has_trans)
                if (!stbi_compute_transparency(z, tc, s->img_out_n)) return 0;
            if (is_iphone && stbi_de_iphone_flag && s->img_out_n > 2)
                stbi_de_iphone(z);
            if (pal_img_n) {
                s->img_n = pal_img_n;
                s->img_out_n = pal_img_n;
                if (req_comp >= 3) s->img_out_n = req_comp;
                if (!stbi_expand_png_palette(z, palette, pal_len, s->img_out_n))
                    return 0;
            }
            ourFree(z->expanded);
            z->expanded = 0;
            return 1;
        }
        default:
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if ((c.type & (1u << 29)) == 0) {
                DAT_14377e928[0] = (char)(c.type >> 24);
                DAT_14377e928[1] = (char)(c.type >> 16);
                DAT_14377e928[2] = (char)(c.type >> 8);
                DAT_14377e928[3] = (char)(c.type >> 0);
                return stbi__err(DAT_14377e928, "PNG not supported: unknown PNG chunk type");
            }
            stbi_skip(s, c.length);
            break;
        }
        stbi__get32be(s);
    }
}
}   // namespace f4m_140b4a380

// @f4 0x140b4ad80
// stbi__do_png   stb_image.h:4458
namespace f4m_140b4ad90 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* stbi_g_failure_reason;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// stb_image decoder input state; only the image description is used here.  src: stb_image (public domain library)
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;      // 0x08
    int img_out_n;  // 0x0c
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

enum
{
    STBI__SCAN_load = 0
};

int stbi_parse_png_file(stbi__png* z, int scan, int req_comp);                                          // stbi__parse_png_file
uint8_t* stbi_convert_format(uint8_t* data, int img_n, int req_comp, uint32_t x, uint32_t y);           // stbi__convert_format

// stbi__do_png: decodes the PNG, converting it to req_comp channels when asked.
uint8_t* stbi_do_png(stbi__png* p, int* x, int* y, int* n, int req_comp)
{
    uint8_t* result = 0;
    if (req_comp < 0 || req_comp > 4)
    {
        stbi_g_failure_reason = "bad req_comp";
        return 0;
    }
    if (stbi_parse_png_file(p, STBI__SCAN_load, req_comp))
    {
        result = p->out;
        p->out = 0;
        if (req_comp && req_comp != p->s->img_out_n)
        {
            result = stbi_convert_format(result, p->s->img_out_n, req_comp, p->s->img_x, p->s->img_y);
            p->s->img_out_n = req_comp;
            if (result == 0)
                return result;
        }
        *x = p->s->img_x;
        *y = p->s->img_y;
        if (n)
            *n = p->s->img_out_n;
    }
    GameHeapFree(p->out);
    p->out = 0;
    GameHeapFree(p->expanded);
    p->expanded = 0;
    GameHeapFree(p->idata);
    p->idata = 0;

    return result;
}
}   // namespace f4m_140b4ad90

// @f4 0x140b4af10
// CreationClubPluginUtility::GetManifestFilepath   creationclubmenu.cpp:131
namespace f4m_140b4af20 {
struct GFxValue;

struct GFxObjectInterface
{
    bool Value_ObjectInterface_GetMember(void* object, const char* name, GFxValue* value, bool isDisplayObject) const throw();
    void Value_ObjectInterface_ObjectRelease(GFxValue* value, void* object) throw();
};

struct GFxValue
{
    GFxObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t intValue;
        const char* string;
        const char** managedString;
    };
    uint64_t dataAux;

    GFxValue() : objectInterface(0), type(0)
    {
    }

    ~GFxValue()
    {
        if (IsManaged())
        {
            objectInterface->Value_ObjectInterface_ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const
    {
        return (type & 0x40) != 0;
    }

    uint32_t GetType() const
    {
        return type & 0x8F;
    }

    bool IsDisplayObject() const
    {
        return GetType() == 10;
    }

    int32_t GetInt() const
    {
        return intValue;
    }

    const char* GetString() const
    {
        return IsManaged() ? *managedString : string;
    }

    bool GetMember(const char* name, GFxValue* value) const
    {
        return objectInterface->Value_ObjectInterface_GetMember(object, name, value, IsDisplayObject());
    }
};

struct ManifestMembers
{
    GFxValue contentId;
    GFxValue version;
};

struct BSFixedString
{
    const void* entry;

    BSFixedString& BSFixedString_op_shift_left(const char* text) throw();
};

struct ManifestPathString
{
    char buffer[0x104];
    char* data;
    uint16_t size;
    uint16_t capacity;

    ManifestPathString() : data(0), size(0), capacity(0)
    {
    }

    void BSStringT_SPrintF(const char* format, ...) throw();

    const char* c_str() const
    {
        return data ? data : "";
    }
};

struct BSGameDataSystemUtility
{
    void** vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint32_t unk448;
    char dataPath[0x104];
};

BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance() throw();

extern const char* DAT_14377e808;

// Builds the manifest path of a Creation Club entry from its contentId and version members.
void CreationClubPluginUtility_GetManifestFilepath(const GFxValue* entry, BSFixedString* manifestPath)
{
    ManifestPathString path;
    ManifestMembers members;
    const char* id = 0;
    int32_t number = 0;
    bool found = false;
    if (entry->GetMember("contentId", &members.contentId) && entry->GetMember("localVersion", &members.version) && members.version.GetType() == 3)
    {
        number = members.version.GetInt();
        id = members.contentId.GetString();
        found = true;
    }
    else if (entry->GetMember("contentId", &members.contentId) && entry->GetMember("version", &members.version) && members.version.GetType() == 3)
    {
        number = members.version.GetInt();
        id = members.contentId.GetString();
        found = true;
    }
    if (found)
    {
        const char* prefix = DAT_14377e808;
        const char* dataPath = BSGameDataSystemUtility_QInstance()->dataPath;
        path.BSStringT_SPrintF("%s%s/%s-%d.manifest", dataPath, prefix, id, number);
    }
    manifestPath->BSFixedString_op_shift_left(path.c_str());
}
}   // namespace f4m_140b4af20

// @f4 0x140b4b720
// CreationClub::StandardBnetCallbackFn   creationclubmenu.cpp:746
namespace f4m_140b4b730 {
// The registry lock.  src: reasoned name
extern "C" BSSpinLock CreationClub_AsyncLogLock;

// One registered object; the identifier sits after its header.  src: reasoned name
struct RegisteredObject {
    char pad00[0x14];
    uint32_t id;      // +0x14
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" void* CreationClub_GetAsyncRequestByID(void* key);

// Stores the identifier on the object registered under the given key.
void CreationClub_StandardBnetCallbackFn(uint32_t id, void* key)
{
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    RegisteredObject* object = (RegisteredObject*)CreationClub_GetAsyncRequestByID(key);
    if (object != NULL)
        object->id = id;
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace f4m_140b4b730

// @f4 0x140b4b770
// CreationClub::BnetStringListCallbackFn   creationclubmenu.cpp:771
namespace f4m_140b4b780 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
    uint8_t unknown010[4];
    uint32_t index;
};

extern uint32_t DAT_145a67860;
extern Entry** CreationClub_AsyncRequestLog;
extern unsigned char CreationClub_AsyncLogLock[];

void BSReadWriteLock_LockForRead(void* object);
void BSReadWriteLock_UnlockRead(void* object);

void CreationClub_BnetStringListCallbackFn(uint32_t index, void* value)
{
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    uint32_t count = DAT_145a67860;
    uint32_t found = -1;
    uint32_t i = 0;
    if (count != 0)
    {
        Entry** entries = CreationClub_AsyncRequestLog;
        Entry** it = entries;
        do
        {
            if (found != -1)
                break;
            Entry* entry = *it;
            if (entry->value == value)
                found = i;
            ++i;
            ++it;
        } while (i < count);
        if (found != -1)
        {
            Entry* result = entries[found];
            result->index = index;
        }
    }
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace f4m_140b4b780

// @f4 0x140b4b7f0
// CreationClub::BnetInt32CallbackFn   creationclubmenu.cpp:783
namespace f4m_140b4b800 {
void BSReadWriteLock_LockForRead(char*);
char* CreationClub_GetAsyncRequestByID(char*);
void BSReadWriteLock_UnlockRead(char*);
extern char CreationClub_AsyncLogLock[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CreationClub_BnetInt32CallbackFn(uint32_t arg0, char* arg1, uint32_t arg2)
{
    BSReadWriteLock_LockForRead(CreationClub_AsyncLogLock);
    char* result2 = CreationClub_GetAsyncRequestByID(arg1);
    if (result2 != 0) {
        *reinterpret_cast<uint32_t*>((result2 + 0x14)) = arg0;
        *reinterpret_cast<uint32_t*>((result2 + 0x20)) = arg2;
    }
    BSReadWriteLock_UnlockRead(CreationClub_AsyncLogLock);
}
}   // namespace f4m_140b4b800

// @f4 0x140b4b850
// CreationClub::BnetCreationCallbackFn   creationclubmenu.cpp:1287
namespace f4m_140b4b860 {
char* CreationClub_GetAsyncRequestByID(char*);
void BSPlatform_BSCreation_op_assign(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CreationClub_BnetCreationCallbackFn(uint32_t arg0, char* arg1, char* arg2)
{
    char* result1 = CreationClub_GetAsyncRequestByID(arg1);
    if (result1 != 0) {
        *reinterpret_cast<uint32_t*>((result1 + 0x14)) = arg0;
        BSPlatform_BSCreation_op_assign((result1 + 0x30), arg2);
    }
}
}   // namespace f4m_140b4b860

// @f4 0x140b4b890
// CreationClub::BnetCreationListCallbackFn   creationclubmenu.cpp:1298
namespace f4m_140b4b8a0 {
void BSReadWriteLock_LockForRead(char*);
char* CreationClub_GetAsyncRequestByID(char*);
void BSTArray_CopyTo(char*, char*);
void BSReadWriteLock_UnlockRead(char*);
extern char CreationClub_AsyncLogLock[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CreationClub_BnetCreationListCallbackFn(uint32_t arg0, char* arg1, char* arg2)
{
    BSReadWriteLock_LockForRead(CreationClub_AsyncLogLock);
    char* result2 = CreationClub_GetAsyncRequestByID(arg1);
    if (result2 != 0) {
        BSTArray_CopyTo(arg2, (result2 + 0x20));
        *reinterpret_cast<uint32_t*>((result2 + 0x14)) = arg0;
    }
    BSReadWriteLock_UnlockRead(CreationClub_AsyncLogLock);
}
}   // namespace f4m_140b4b8a0

// @f4 0x140b4bc20
// CreationClub::GetLegalDocsCallbackFn   creationclubmenu.cpp:1665
namespace f4m_140b4bc30 {
// The Creation Club keeps its pending asynchronous requests in a locked array; each request carries
// the id the platform answers with and the result code it reports back.  src: reasoned name
struct AsyncModRequest {
    void* vtable;
    uint64_t requestID;   // +0x08
    uint32_t pad10;
    int32_t result;       // +0x14
};

struct AsyncModRequestArray {
    AsyncModRequest** data;
    uint32_t capacity;
    uint32_t capacityPad;
    uint32_t size;
};

struct CreationList {
    void* data;
    uint32_t capacity;
    uint32_t capacityPad;
    uint32_t size;
};

struct ReadWriteLock {
    uint32_t threadID;
    volatile int32_t lockValue;
};

extern AsyncModRequestArray CreationClub_AsyncRequestLog;
extern CreationList CreationClub_LegalDocsA;
extern ReadWriteLock CreationClub_AsyncLogLock;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);   // BSReadWriteLock::LockRead
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);   // BSReadWriteLock::UnlockRead
void BSTArray_CopyTo_2(const CreationList* from, CreationList* to);

// Called back when a creation-list request finishes: copies the received creations and stores the
// result code on the matching pending request.  src: reasoned name
void OnCreationListReceived(int32_t result, uint64_t requestID, const CreationList* creations)
{
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < CreationClub_AsyncRequestLog.size && index == 0xFFFFFFFF; ++i) {
        if (CreationClub_AsyncRequestLog.data[i]->requestID == requestID)
            index = i;
    }
    if (index != 0xFFFFFFFF) {
        if (creations->size != 0)
            BSTArray_CopyTo_2(creations, &CreationClub_LegalDocsA);
        CreationClub_AsyncRequestLog.data[index]->result = result;
    }
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace f4m_140b4bc30

// @f4 0x140b4bcd0
// CreationClub::StringStringBnetCallbackFn   creationclubmenu.cpp:757
namespace f4m_140b4bce0 {
struct Entry_140b4bce0 {
    char pad0[8];
    void* key;
    char pad10[4];
    uint32_t value;
    char pad18[8];
    char a[0x10];
    char b[0x10];
};

extern char CreationClub_AsyncLogLock;
extern Entry_140b4bce0** CreationClub_AsyncRequestLog;
extern uint32_t DAT_145a67860;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSStringT_Set(void* dst, void* src, int flag);

void CreationClub_StringStringBnetCallbackFn(uint32_t value, void* key, void* srcA, void* srcB) {
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    uint32_t n = DAT_145a67860;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n && found == 0xffffffff; ++i) {
        if (CreationClub_AsyncRequestLog[i]->key == key)
            found = i;
    }
    if (found != 0xffffffff) {
        Entry_140b4bce0* e = CreationClub_AsyncRequestLog[found];
        e->value = value;
        BSStringT_Set(e->a, srcA, 0);
        BSStringT_Set(e->b, srcB, 0);
    }
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace f4m_140b4bce0

// @f4 0x140b4bea0
// CreationClub::InitCreationClubMenu   creationclubmenu.cpp:897
#pragma push_macro("SF_INLINE")
namespace f4m_140b4beb0 {
// The game's heap.  src: PC_PDB_2019 (class name)
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void GFx_Movie_CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform





namespace BSPlatform {
    namespace BizInt {
        // What a tracking event reports.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum ClientTrackingEventType {
            kEventCreationClubOpened = 1,
        };
    }
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void SubmitBizIntClientTrackingEvent(BizInt::ClientTrackingEventType type);
    };
}
// The Bethesda.net service object.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// How often the menu polls Steam.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> fSteamPollDuration;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's movie values and state.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;
    extern Scaleform::GFx::Value CreationClub_LoginObj;
    extern Scaleform::GFx::Value CreationClub_CreationDataMap;
    extern Scaleform::GFx::Value CreationClub_LibraryPluginArray;
    extern float CreationClub_fSteamPollDurationTimer;
    extern int CreationClub_ModDataInitState;
    extern unsigned int CreationClub_QueuedActions;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void InitCreationClubMenu(Scaleform::GFx::Value& arManagerObj, Scaleform::GFx::Value& arLoginObj, Scaleform::GFx::Value& arPluginArray);
}

// Keeps the menu's movie values, makes its data object and shows the start-up spinner.  src: PC_PDB_2019 0x140b4beb0
void CreationClub::InitCreationClubMenu(Scaleform::GFx::Value& arManagerObj, Scaleform::GFx::Value& arLoginObj, Scaleform::GFx::Value& arPluginArray)
{
    DAT_145a679f0->SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::kEventCreationClubOpened);
    CreationClub_ManagerObj = arManagerObj;
    CreationClub_LoginObj = arLoginObj;
    CreationClub_LibraryPluginArray = arPluginArray;
    CreationClub_fSteamPollDurationTimer = fSteamPollDuration.uValue.f;
    CreationClub_ManagerObj.pObjectInterface->pMovieRoot->GFx_Movie_CreateObject(&CreationClub_CreationDataMap, 0, 0, 0);
    CreationClub_ModDataInitState = 0;
    ShowSpinnerText("$Initializing...");
    CreationClub_QueuedActions |= 1;
}
}   // namespace f4m_140b4beb0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c340
// CreationClub::ShowSpinnerText   creationclubmenu.cpp:1112
namespace f4m_140b4c350 {
struct GFxObjectInterface;
struct GFxValue;

bool Value_ObjectInterface_Invoke(GFxObjectInterface* objectInterface, void* object, GFxValue* result, const char* name,
                   const GFxValue* args, uint64_t argCount, bool isDisplayObject) throw();
void Value_ObjectInterface_ObjectRelease(GFxObjectInterface* objectInterface, GFxValue* value, const void* data) throw();

// Scaleform value: interface pointer, type tag (bit 6 marks managed values) and data.
struct GFxValue
{
    enum
    {
        kType_Null = 1,
        kType_String = 6,
        kType_DisplayObject = 10,
        kTypeMask = 0x8f,
        kManagedBit = 0x40,
    };

    GFxObjectInterface* objectInterface;  // 0x00
    uint32_t type;                        // 0x08
    const void* data;                     // 0x10

    GFxValue(const char* string) : objectInterface(0), type(kType_String), data(string) {}
    ~GFxValue()
    {
        if (IsManaged())
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
    }

    uint32_t GetType() const { return type & kTypeMask; }
    bool IsManaged() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return GetType() == kType_DisplayObject; }

    bool Invoke(const char* name, GFxValue* result, const GFxValue* args, uint64_t argCount)
    {
        return Value_ObjectInterface_Invoke(objectInterface, (void*)data, result, name, args, argCount, IsDisplayObject());
    }
};

extern GFxValue CreationClub_LoginObj;

// Calls ShowSpinner on the global movie object with the given text, when the object is set.
void CreationClub_ShowSpinnerText(const char* text)
{
    if (CreationClub_LoginObj.GetType() > GFxValue::kType_Null)
    {
        GFxValue argument(text);
        CreationClub_LoginObj.Invoke("ShowSpinner", 0, &argument, 1);
    }
}
}   // namespace f4m_140b4c350

// @f4 0x140b4c8d0
// CreationClub::ReturnToLoginAfterFailure   creationclubmenu.cpp:1184
namespace f4m_140b4c8e0 {
extern char DAT_142c4bb83[];        // the empty string a null string falls back to
extern const char DAT_142d1f6b4[];  // "_STEAM"
extern const char DAT_142d1f6c0[];  // "CClubMenu.AsyncRequestHandler: Did not handle: %s [ART: %u]"
extern const char DAT_142d1f700[];  // "BackToLogin"
extern const char DAT_142d1f710[];  // "ShowLoginScreen_AfterFailure"

extern const char* BSPlatform_BSBethesdaPlatform_GetBNetResultString(int aResult) throw();
extern void BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(unsigned int auLevel, unsigned __int64 auType, __int64 aResult, const char* apFormat,
                          const char* apMessage, unsigned int auType2) throw();
extern void BSPlatform_BSBethesdaPlatform_Logout(void* apPlatform) throw();
extern void BSPlatform_BSBethesdaPlatform_CancelRequest(void* apPlatform, __int64 auiRequestID) throw();
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock) throw();
extern void BSStringT_Set(void* apString, const char* apSource, unsigned int auiLength) throw();
extern void* BSStringT_op_add(void* apString, const char* apSource) throw();
extern bool Value_ObjectInterface_Invoke(void* apObjectInterface, void* apData, void* apMovie, const char* apMethod, void* apArgs,
                          unsigned __int64 auiNumArgs, bool abIsDisplayObject) throw();
extern void Value_ObjectInterface_ObjectRelease(void* apObjectInterface, void* apValue, void* apData) throw();

namespace BSPlatform
{
// src: PDB 1.10.155
enum BNetResult
{
    kBNetResult_None = 0
};
}

namespace CreationClub
{
// src: PDB 1.10.155
enum ASYNC_REQUEST_TYPE : unsigned int
{
    kAsyncRequest_None = 0
};
}

namespace Scaleform
{
namespace GFx
{

// A Scaleform value: a managed payload plus its type. Q5: not in the shared headers yet.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 0xA
    };

    union ValueUnion
    {
        const char* pString;
        void* pData;
    };

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == VT_DisplayObject; }

    void SetString(const char* apString)
    {
        pObjectInterface = 0;
        Type = VT_String;
        mValue.pString = apString;
    }

    void ReleaseManagedValue()
    {
        Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool Invoke(const char* apMethod, Value* apArgs, unsigned __int64 auiNumArgs)
    {
        return Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, 0, apMethod, apArgs, auiNumArgs, IsDisplayObject());
    }

    void* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

// src: reasoned
class DynamicMemoryManagementPol;

// The engine's heap-backed string, BSStringT<char,-1,DynamicMemoryManagementPol>.
// Q5: not in the shared headers yet.
template <class T, int N, class Pol>
class BSStringT;

template <class T, class Pol>
class BSStringT<T, -1, Pol>
{
public:
    const T* c_str() const throw() { return pString ? pString : reinterpret_cast<const T*>(DAT_142c4bb83); }

    void Set(const T* apSource, unsigned int auiLength) throw() { BSStringT_Set(this, apSource, auiLength); }
    BSStringT& operator+=(const T* apSource) throw()
    {
        BSStringT_op_add(this, apSource);
        return *this;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// A request still in flight; the array owns it and the platform holds its handle.
// src: reasoned
class AsyncRequest
{
public:
    virtual ~AsyncRequest();

    __int64 uiRequestID;
};

// src: reasoned
struct RequestArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Scaleform::GFx::Value CreationClub_ManagerObj;  // CreationClub::ManagerObj
extern Scaleform::GFx::Value CreationClub_LoginObj;  // CreationClub::LoginObj
extern int CreationClub_ModDataInitState;                    // CreationClub::ModDataInitState
extern unsigned char CreationClub_bDeletingMod;          // CreationClub::bDeletingMod

extern RequestArray CreationClub_QueuedDownloads;           // CreationClub::QueuedDownloads
extern RequestArray CreationClub_AsyncRequestLog;           // CreationClub::AsyncRequestLog
extern RequestArray CreationClub_PendingRequests;           // CreationClub::PendingRequests
extern RequestArray CreationClub_PendingImageLoads;

extern BSReadWriteLock CreationClub_AsyncLogLock;        // CreationClub::AsyncLogLock
extern BSReadWriteLock CreationClub_LoadImageLock;        // CreationClub::LoadImageLock
extern void* DAT_145a679f0;                  // BSPlatform::BSBethesdaPlatform::QInstance()

struct ValueIterator
{
    Scaleform::GFx::Value** pCurrent;

    bool operator!=(const ValueIterator& other) const { return pCurrent != other.pCurrent; }
    ValueIterator& operator++() { ++pCurrent; return *this; }
    Scaleform::GFx::Value* operator*() const { return *pCurrent; }
};

namespace CreationClub
{
// src: PC_PDB_2019 0x140b4c8e0
void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType)
{
    const char* pBnetResult = BSPlatform_BSBethesdaPlatform_GetBNetResultString(aResult);
    BSStringT<char, -1, DynamicMemoryManagementPol> pBnetResultString;
    pBnetResultString.pString = 0;
    pBnetResultString.sLen = 0;
    pBnetResultString.sMaxLen = 0;
    pBnetResultString.Set(pBnetResult, 0);
    if (aResult == 149 && aType == 4)
        pBnetResultString += DAT_142d1f6b4;

    char* pString = pBnetResultString.pString;
    BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(2, aType, aResult, DAT_142d1f6c0, pString ? pString : DAT_142c4bb83, aType);

    Scaleform::GFx::Value errorString;
    CreationClub_ManagerObj.Invoke(DAT_142d1f700, 0, 0);
    errorString.SetString(pString ? pString : DAT_142c4bb83);
    CreationClub_LoginObj.Invoke(DAT_142d1f710, &errorString, 1);

    CreationClub_ModDataInitState = 0;
    CreationClub_bDeletingMod = 0;
    BSReadWriteLock_LockForWrite(&CreationClub_AsyncLogLock);
    BSReadWriteLock_LockForWrite(&CreationClub_LoadImageLock);

    // Cancels the requests still in flight, then deletes them.
    AsyncRequest** pCancelBuffer = (AsyncRequest**)CreationClub_AsyncRequestLog.allocator.data;
    unsigned int uiCancelCount = CreationClub_AsyncRequestLog.base.size;
    AsyncRequest** pCancelBegin = !uiCancelCount ? 0 : pCancelBuffer;
    AsyncRequest** pCancelEnd = !uiCancelCount ? 0 : pCancelBuffer + uiCancelCount;
    while (pCancelBegin != pCancelEnd)
    {
        BSPlatform_BSBethesdaPlatform_CancelRequest(DAT_145a679f0, (*pCancelBegin)->uiRequestID);
        ++pCancelBegin;
    }

    AsyncRequest** pDeleteBuffer = (AsyncRequest**)CreationClub_AsyncRequestLog.allocator.data;
    unsigned int uiDeleteCount = CreationClub_AsyncRequestLog.base.size;
    AsyncRequest** pDeleteBegin = !uiDeleteCount ? 0 : pDeleteBuffer;
    AsyncRequest** pDeleteEnd = !uiDeleteCount ? 0 : pDeleteBuffer + uiDeleteCount;
    while (pDeleteBegin != pDeleteEnd)
    {
        AsyncRequest* pRequest = *pDeleteBegin;
        if (pRequest)
            delete pRequest;
        ++pDeleteBegin;
    }
    if (CreationClub_AsyncRequestLog.allocator.data)
    {
        CreationClub_AsyncRequestLog.allocator.Deallocate();
        CreationClub_AsyncRequestLog.base.size = 0;
    }

    AsyncRequest** pPendingBuffer = (AsyncRequest**)CreationClub_PendingRequests.allocator.data;
    unsigned int uiPendingCount = CreationClub_PendingRequests.base.size;
    AsyncRequest** pPendingBegin = !uiPendingCount ? 0 : pPendingBuffer;
    AsyncRequest** pPendingEnd = !uiPendingCount ? 0 : pPendingBuffer + uiPendingCount;
    while (pPendingBegin != pPendingEnd)
    {
        AsyncRequest* pRequest = *pPendingBegin;
        if (pRequest)
            delete pRequest;
        ++pPendingBegin;
    }
    if (CreationClub_PendingRequests.allocator.data)
    {
        CreationClub_PendingRequests.allocator.Deallocate();
        CreationClub_PendingRequests.base.size = 0;
    }

    Scaleform::GFx::Value** pValueBuffer = (Scaleform::GFx::Value**)CreationClub_QueuedDownloads.allocator.data;
    unsigned int uiValueCount = CreationClub_QueuedDownloads.base.size;
    ValueIterator itBegin;
    itBegin.pCurrent = !uiValueCount ? 0 : pValueBuffer;
    Scaleform::GFx::Value** pValueEnd = !uiValueCount ? 0 : pValueBuffer + uiValueCount;
    while (itBegin.pCurrent != pValueEnd)
    {
        Scaleform::GFx::Value* pValue = *itBegin;
        if (pValue)
        {
            pValue->SetUndefined();
            MemoryManager::Instance().Deallocate(pValue, false);
        }
        ++itBegin;
    }
    if (CreationClub_QueuedDownloads.allocator.data)
    {
        CreationClub_QueuedDownloads.allocator.Deallocate();
        CreationClub_QueuedDownloads.base.size = 0;
    }

    if (CreationClub_PendingImageLoads.allocator.data)
    {
        CreationClub_PendingImageLoads.allocator.Deallocate();
        CreationClub_PendingImageLoads.base.size = 0;
    }

    BSPlatform_BSBethesdaPlatform_Logout(DAT_145a679f0);
    BSReadWriteLock_UnlockWrite(&CreationClub_LoadImageLock);
    BSReadWriteLock_UnlockWrite(&CreationClub_AsyncLogLock);

    errorString.SetUndefined();
    if (pString)
        MemoryManager::Instance().Deallocate(pString, false);
}
}
}   // namespace f4m_140b4c8e0

// @f4 0x140b4cd40
// CreationClub::AddDataEntries   creationclubmenu.cpp:1310
namespace f4m_140b4cd50 {
namespace BSPlatform
{
    // src: PC_PDB_2019 class name. The search results use the creation's string key.
    class BSCreation
    {
        // Opaque portions of the record surround the script key.
        std::aligned_storage<0x98, 8>::type leadingData;

    public:
        const char* scriptKey;  // src: reasoned from the member lookup.

    private:
        std::aligned_storage<0x68, 8>::type trailingData;
    };
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 class layout and member names.
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool GetMember(void* object, const char* name, Value* result, bool isDisplayObject) const;
                void ObjectRelease(Value* value, void* object);
                bool PushBack(void* array, const Value& value);
            };

            enum ValueType : unsigned int
            {
                VT_Undefined = 0,
                VT_DisplayObject = 10,
                VT_TypeMask = 0x8F
            };

            union ValueUnion
            {
                void* pObject;
            };

            void ReleaseManagedValue()
            {
                if (static_cast<unsigned char>(Type >> 6) & 1)
                    pObjectInterface->ObjectRelease(this, mValue.pObject);
            }

            bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }

            bool GetMember(const char* name, Value* result) const
            {
                return pObjectInterface->GetMember(mValue.pObject, name, result, IsDisplayObject());
            }

            bool PushBack(const Value& value)
            {
                return pObjectInterface->PushBack(mValue.pObject, value);
            }

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;
        };
    }
}

// The script object that holds creation data keyed by creation name.
extern Scaleform::GFx::Value CreationClub_CreationDataMap;

namespace CreationClub
{
    // src: PC_PDB_2019 0x140b4df00
    void AddCreationInfoToMap(const BSPlatform::BSCreation& creation);

    // src: PC_PDB_2019 0x140b4cd50
    void AddDataEntries(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>& arSearchResults,
                        Scaleform::GFx::Value& arEntryArray)
    {
        typedef BSPlatform::BSCreation Creation;
        Scaleform::GFx::Value newObject;
        for (Creation* creation = arSearchResults.size == 0 ? 0 : static_cast<Creation*>(arSearchResults.data);
             creation != (arSearchResults.size == 0 ? 0 : static_cast<Creation*>(arSearchResults.data) + arSearchResults.size);
             ++creation)
        {
            AddCreationInfoToMap(*creation);

            // Q14: Read the lookup receiver before initializing its output value.
            void* object = CreationClub_CreationDataMap.mValue.pObject;
            Scaleform::GFx::Value::ObjectInterface* objectInterface = CreationClub_CreationDataMap.pObjectInterface;
            newObject.pObjectInterface = 0;
            newObject.Type = Scaleform::GFx::Value::VT_Undefined;
            const char* name = creation->scriptKey;
            if (!name)
                name = "";
            objectInterface->GetMember(object, name, &newObject, CreationClub_CreationDataMap.IsDisplayObject());
            if (CreationClub_CreationDataMap.GetMember(creation->scriptKey ? creation->scriptKey : "", &newObject))
                arEntryArray.PushBack(newObject);
            newObject.ReleaseManagedValue();
        }
    }
}
}   // namespace f4m_140b4cd50

// @f4 0x140b4dbb0
// CreationClub::RefreshDownloadedCreationsInfo   creationclubmenu.cpp:1514
namespace f4m_140b4dbc0 {
namespace Scaleform
{
namespace GFx
{

class Value
{
public:
    class ObjectInterface
    {
    public:
        // Q14: declared nothrow so the value locals need no unwind state.
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const throw();
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 0xA
    };

    union ValueUnion
    {
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    explicit Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == VT_DisplayObject; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

class FixedLengthMemoryManagementPol;

template <class T, unsigned int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const T* c_str() const { return pString ? pString : reinterpret_cast<const T*>(DAT_142c4bb83); }

    int SPrintF(const char* apFormat, ...) throw();

    T acBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...) throw();

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance() throw();

    void* pVftable;
    bool bBootCheck;
    bool bIsActive;
    bool bNewGameData;
    int eGameDataStatus;
    char cGameDataDir[1055];
    unsigned int uiTotalModSpaceKB;
    unsigned int uiErrNeedSizeKB;
    const char** pcCacheDrivePartitionPrefixesA;
    unsigned int uiNumCacheDrivePartitions;
    unsigned int uiAppType;
    unsigned int uiAttributes;
    char cModsStagingDirectory[260];
};

class BSSystemFile
{
public:
    enum ErrorCode
    {
        kErrorNone = 0
    };

    static ErrorCode DeleteFileA(const char* apPath) throw();
};

struct Win32FindDataA
{
    unsigned int dwFileAttributes;
    unsigned int ftCreationTime[2];
    unsigned int ftLastAccessTime[2];
    unsigned int ftLastWriteTime[2];
    unsigned int nFileSizeHigh;
    unsigned int nFileSizeLow;
    unsigned int dwReserved0;
    unsigned int dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

// Q14: nothrow declarations, as the engine's; a caller then needs no unwind state.
struct BSSystemDir
{
    BSSystemDir(const char* apPath) throw();
    ~BSSystemDir() throw();
    BSSystemFile::ErrorCode NextEntry(bool& abIsComplete) throw();

    char DirPath_[260];
    void* Handle_;
    Win32FindDataA FindData_;
    bool bFirstFile;
    BSSystemFile::ErrorCode eLastError;
    unsigned __int64 uiEntryPos;
};

enum BSContainer_ForEachResult
{
    kStop = 0,
    kContinue = 1
};

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142c57a60[];
extern const char DAT_142d1f844[];
extern const char DAT_142d1f8b4[];
extern const char DAT_142d20044[];
extern unsigned __int64 DAT_14377e808;
extern Scaleform::GFx::Value CreationClub_CreationCategoryArray;
extern const char* CreationClub_strCKMDownloadFolder;

// src: reasoned
struct CreationInfoCollector
{
    CreationInfoCollector(char* apstrTemp, bool* apwaitingOnInfo)
        : pstrTemp(apstrTemp), pwaitingOnInfo(apwaitingOnInfo) {}

    BSContainer_ForEachResult lambda_102b55c0_op_call(const char* apPath) throw();
    BSContainer_ForEachResult operator()(const char* apPath) { return lambda_102b55c0_op_call(apPath); }

    char* pstrTemp;
    bool* pwaitingOnInfo;
};

// src: reasoned
struct StaleModFileRemover
{
    BSContainer_ForEachResult operator()(const char* apPath)
    {
        const char* pext = strrchr(apPath, '.');
        if (pext && !_stricmp(pext, DAT_142d1f8b4))
            BSSystemFile::DeleteFileA(apPath);
        return kContinue;
    }

    bool bUnused;
};

template <class F>
__forceinline void ForEachFileInDir(const char* apPath, F&& arFunctor)
{
    BSContainer_ForEachResult eresult = kContinue;
    BSSystemDir kdir(apPath);
    if (kdir.eLastError == BSSystemFile::kErrorNone)
    {
        bool bisComplete = false;
        while (eresult == kContinue && !bisComplete && kdir.eLastError == BSSystemFile::kErrorNone)
        {
            if (kdir.NextEntry(bisComplete) == BSSystemFile::kErrorNone && !bisComplete &&
                (kdir.FindData_.dwFileAttributes & 0x2A0))
            {
                char acFullPath[260];
                BSsprintf(acFullPath, 0x104, DAT_142d20044, apPath, kdir.FindData_.cFileName);
                eresult = arFunctor(acFullPath);
            }
        }
    }
}

namespace CreationClub
{
// src: PC_PDB_2019 0x140b4dbc0
void RefreshDownloadedCreationsInfo()
{
    bool waitingOnInfo = false;
    // Q14: the scratch buffer is cleared from its second byte, as the code does.
    char strTemp[260];
    strTemp[0] = 0;
    memset(&strTemp[1], 0, sizeof(strTemp) - 1);

    BSStringT<char, 260, FixedLengthMemoryManagementPol> strPath;
    const char* pcreationsFolder = reinterpret_cast<const char*>(DAT_14377e808);
    strPath.SPrintF(DAT_142c57a60, BSGameDataSystemUtility::QInstance().cModsStagingDirectory, pcreationsFolder);

    ForEachFileInDir(strPath.c_str(), CreationInfoCollector(strTemp, &waitingOnInfo));

    // Q14: the stopper functor is value-initialised through an alias so that it keeps
    // a stack slot of its own, as the code does.
    StaleModFileRemover kRemover;
    StaleModFileRemover* apRemovers[1] = { &kRemover };
    *apRemovers[0] = StaleModFileRemover();
    const char* pckmFolder = CreationClub_strCKMDownloadFolder ? CreationClub_strCKMDownloadFolder : reinterpret_cast<const char*>(DAT_142c4bb83);
    ForEachFileInDir(pckmFolder, StaleModFileRemover());

    if (!waitingOnInfo)
    {
        Scaleform::GFx::Value entryArray;
        Scaleform::GFx::Value categoryObj;
        CreationClub_CreationCategoryArray.GetElement(1, &categoryObj);
        categoryObj.SetMember(DAT_142d1f844, Scaleform::GFx::Value(true));
        categoryObj.SetUndefined();
    }
}
}
}   // namespace f4m_140b4dbc0

// @f4 0x140b4f010
// CreationClub::EnterEulaScreen   creationclubmenu.cpp:1657
#pragma push_macro("EulaArray_140b6be60")
#pragma push_macro("ObjectInterface_140b6be60")
#pragma push_macro("Value_140b6be60")
namespace f4m_140b4f020 {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define Value_140b6be60 Value
#define ObjectInterface_140b6be60 ObjectInterface
#define EulaArray_140b6be60 EulaArray

namespace Scaleform {
namespace GFx {
class Value_140b6be60 {
public:
    class ObjectInterface_140b6be60 {
    public:
        bool Invoke(void* data, Value_140b6be60* result, const char* name, const Value_140b6be60* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    ObjectInterface_140b6be60* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t DAT_145a676b0;
extern Scaleform::GFx::Value_140b6be60 CreationClub_LoginObj;

struct EulaArray_140b6be60 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern EulaArray_140b6be60 CreationClub_DocsAcceptedA;

namespace ModManager {
void CreationClub_EnterEulaScreen();
}

void ModManager::CreationClub_EnterEulaScreen()
{
    if (CreationClub_DocsAcceptedA.alloc.data) {
        CreationClub_DocsAcceptedA.alloc.Deallocate();
        CreationClub_DocsAcceptedA.base.size = 0;
    }
    CreationClub_DocsAcceptedA.AddZeros(DAT_145a676b0);
    CreationClub_LoginObj.Invoke("onEULAPopulated");
}
}   // namespace f4m_140b4f020
#pragma pop_macro("EulaArray_140b6be60")
#pragma pop_macro("ObjectInterface_140b6be60")
#pragma pop_macro("Value_140b6be60")

// @f4 0x140b4f470
// CreationClub::AttemptToCloseCreationClub   creationclubmenu.cpp:1728
namespace f4m_140b4f480 {
void CreationClub_ShowSpinnerText(const char*);
void CreationClub_CloseCreationClub();
extern uint32_t CreationClub_QueuedActions;
extern uint8_t CreationClub_bIsClosing;
extern uint8_t CreationClub_bDeletingMod;
extern uint8_t CreationClub_bChangedPluginOrder;
extern uint8_t Main_bGameDataLoaded;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CreationClub_AttemptToCloseCreationClub()
{
    uint8_t value1 = Main_bGameDataLoaded;
    CreationClub_bIsClosing = 1;
    if (value1 == 0) {
        uint8_t value2 = CreationClub_bChangedPluginOrder;
        if (value2 == 0) {
            uint8_t value3 = CreationClub_bDeletingMod;
            if (value3 == 0) {
                CreationClub_CloseCreationClub();
                return true;
            }
            CreationClub_ShowSpinnerText("$Waiting for data...");
            CreationClub_QueuedActions |= 0x4;
            return false;
        }
        CreationClub_ShowSpinnerText("$Waiting for data...");
        CreationClub_QueuedActions |= 0x4;
        return false;
    }
    uint8_t value7 = CreationClub_bDeletingMod;
    if (value7 == 0) {
        CreationClub_CloseCreationClub();
        return true;
    }
    CreationClub_ShowSpinnerText("$Waiting for data...");
    CreationClub_QueuedActions |= 0x4;
    return false;
}
}   // namespace f4m_140b4f480

// @f4 0x140b4f4d0
// CreationClub::CloseCreationClub   creationclubmenu.cpp:1771
namespace f4m_140b4f4e0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;
// The login movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_LoginObj;
// The state flags of the Creation Club menu.  src: reasoned
extern uint32_t CreationClub_QueuedActions;
// The time until the menu may sign in again.  src: reasoned
extern int32_t CreationClub_NumFramesBeforeImageRelease;
// The wait before signing in again.  src: reasoned
extern const int32_t DAT_14377fea8;

namespace CreationClub {
// CreationClub::CleanupRequests  // src: modding community (Buffout 4 PDB)
void CreationClub_CleanupRequests();
// CreationClub::CleanupGFxValues  // src: modding community (Buffout 4 PDB)
void CreationClub_CleanupGFxValues();
// CreationClub::CloseCreationClub  // src: modding community (Buffout 4 PDB)
void CloseCreationClub();

// Drops the requests, returns the movies to the login screen and frees the values.
void CloseCreationClub()
{
    CreationClub_CleanupRequests();
    CreationClub_LoginObj.Invoke("HideSpinner", 0, 0, 0);
    CreationClub_ManagerObj.Invoke("BackToLogin", 0, 0, 0);
    CreationClub_CleanupGFxValues();
    CreationClub_QueuedActions |= 0x10;
    CreationClub_NumFramesBeforeImageRelease = DAT_14377fea8;
}
}
}   // namespace f4m_140b4f4e0

// @f4 0x140b4f580
// CreationClub::FinishClosingCreationClub   creationclubmenu.cpp:1814
namespace f4m_140b4f590 {
#pragma pack(push,1)
struct Target
{
    char pad000[0x25];
    unsigned short m_a : 8;
    unsigned short m_b : 8;
};
#pragma pack(pop)

extern "C" void* InterfaceStrings_QCreationClubMenu();
extern "C" void UIMessageQueue_AddMessage(void* a1, void* a2, int a3);
extern "C" void* DAT_1458d0ac8;
extern "C" char CreationClub_bChangedPluginOrder;
extern "C" void* appMain;

void CreationClub_FinishClosingCreationClub()
{
    void* manager = DAT_1458d0ac8;
    void* value = InterfaceStrings_QCreationClubMenu();
    UIMessageQueue_AddMessage(manager, value, 3);
    if (CreationClub_bChangedPluginOrder != 0)
    {
        Target* p = (Target*)appMain;
        p->m_a = 1;
        p->m_b = 1;
        CreationClub_bChangedPluginOrder = 0;
    }
}
}   // namespace f4m_140b4f590

// @f4 0x140b4f620
// CreationClub::ProcessPendingImageLoads   creationclubmenu.cpp:2896
namespace f4m_140b4f630 {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct ImageDownloadRequest
{
    char pad00[0x3c];
    int state;                      // 0x3c
};

struct ImageReceiver
{
};

namespace CreationClub
{
    class DownloadedTextureData : public ImageReceiver
    {
    public:
        char pad00[0x18];
        int inUse;                  // 0x18
        int useCount;               // 0x1c
    };

    DownloadedTextureData* GetFreeDownloadedTexture();
    void ProcessPendingImageLoads();
}

void LoadDownloadedPngForImageReceiver(ImageDownloadRequest* request, ImageReceiver* receiver);

extern BSReadWriteLock CreationClub_LoadImageLock;
extern BSTArrayHeapAllocator CreationClub_PendingImageLoads;
extern uint32_t DAT_145a678a0;

// src: PC_PDB_2019 0x140b4f630
void CreationClub::ProcessPendingImageLoads()
{
    CreationClub_LoadImageLock.LockForWrite();
    ImageDownloadRequest** data = (ImageDownloadRequest**)CreationClub_PendingImageLoads.data;
    ImageDownloadRequest** begin = DAT_145a678a0 == 0 ? 0 : data;
    ImageDownloadRequest** end = DAT_145a678a0 == 0 ? 0 : data + DAT_145a678a0;
    for (ImageDownloadRequest** it = begin; it != end; ++it)
    {
        ImageDownloadRequest* request = *it;
        DownloadedTextureData* texture = GetFreeDownloadedTexture();
        if (texture)
        {
            LoadDownloadedPngForImageReceiver(request, texture);
            ++texture->useCount;
            texture->inUse = 1;
            request->state = 2;
        }
        else
        {
            request->state = 3;
        }
    }
    if (CreationClub_PendingImageLoads.data)
    {
        CreationClub_PendingImageLoads.Deallocate();
        DAT_145a678a0 = 0;
    }
    CreationClub_LoadImageLock.UnlockWrite();
}
}   // namespace f4m_140b4f630

// @f4 0x140b4f700
// CreationClub::GetFreeDownloadedTexture   creationclubmenu.cpp:2922
namespace f4m_140b4f710 {
// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    void* pad00[3];
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE : unsigned int {
            kUnused = 2,
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound names)
        static DownloadedTextureData* GetBestDataToUse(DownloadedTextureData* first, DownloadedTextureData* second);
        void FreeTexture();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The menu's 125 texture slots.  src: reasoned
    extern DownloadedTextureData* CreationClub_DownloadedTexturesA;

    // src: PC_PDB_2019 (bound name)
    DownloadedTextureData* GetFreeDownloadedTexture();
}

// Picks the texture slot to reuse (a freed one, else the best one, else the oldest unused one), frees its texture
// and returns it.  src: PC_PDB_2019 0x140b4f710
CreationClub::DownloadedTextureData* CreationClub::GetFreeDownloadedTexture()
{
    DownloadedTextureData* textures = CreationClub_DownloadedTexturesA;
    DownloadedTextureData* best = 0;
    uint32_t oldest = 0;
    for (uint32_t i = 0; i < 125; ++i) {
        best = DownloadedTextureData::GetBestDataToUse(best, &textures[i]);
        if (best && best->_Usage == DownloadedTextureData::kFreed) {
            break;
        }
        if (textures[oldest]._Usage == DownloadedTextureData::kUnused && textures[oldest]._CurrAge > textures[i]._CurrAge) {
            oldest = i;
        }
    }
    if (!best) {
        best = &textures[oldest];
    }
    if (best) {
        best->FreeTexture();
    }
    return best;
}
}   // namespace f4m_140b4f710

// @f4 0x140b4fe90
// CreationClub::GetDownloadedTexture   creationclubmenu.cpp:2881
namespace f4m_140b4fea0 {
struct Entry {
    uint8_t data[0x28];
};

extern Entry* CreationClub_DownloadedTexturesA;
const char* BSScaleformExternalTexture_GetTextureName(Entry* entry);
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char* str1, const char* str2);

static inline bool IsEmpty(const char* s)
{
    return !s || !*s;
}

Entry* CreationClub_GetDownloadedTexture(const char* str)
{
    Entry* result = nullptr;
    for (uint32_t i = 0; !result && i < 0x7d; ++i) {
        Entry* entry = &CreationClub_DownloadedTexturesA[i];
        if ((!IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && _stricmp(BSScaleformExternalTexture_GetTextureName(entry), str) == 0) ||
            (IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && (!str || !*str)))
        {
            result = &CreationClub_DownloadedTexturesA[i];
        }
    }
    return result;
}
}   // namespace f4m_140b4fea0

// @f4 0x140b4ff50
// CreationClub::OnDisplayImage   creationclubmenu.cpp:2956
namespace f4m_140b4ff60 {
struct MovieValue_140b4ff60 {
    void* objectInterface; 
    uint32_t type;         
    union {
        bool boolean;
        const char* string;
    } data;                
};

struct MenuState_140b4ff60 {
    void* movie;           
    uint32_t flags;        
    uint32_t unk0c;
    void* root;            
};

struct TextureEntry_140b4ff60 {
    uint8_t unk00[0x18];
    uint32_t unk18;        
    uint32_t unk1c;
    uint32_t id;           
};

extern int CreationClub_DownloadedTextureData_AgeCounter_S;

void Value_ObjectInterface_GetMember(void* movie, void* root, const char* name, MovieValue_140b4ff60* value, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140b4ff60* value, const char* data);
TextureEntry_140b4ff60* CreationClub_GetDownloadedTexture(const char* name);

void CreationClub_OnDisplayImage(MenuState_140b4ff60* menu)
{
    MovieValue_140b4ff60 value;
    value.objectInterface = 0;
    value.type = 0;
    Value_ObjectInterface_GetMember(menu->movie, menu->root, "imageTextureName", &value, (menu->flags & 0x8F) == 0xA);

    if ((value.type & 0x8F) == 6)
    {
        const char* name;
        if ((uint8_t)(value.type >> 6) & 1)
            name = *(const char**)value.data.string;
        else
            name = value.data.string;

        TextureEntry_140b4ff60* entry = CreationClub_GetDownloadedTexture(name);
        if (entry != 0)
        {
            entry->unk18 = 0;
            entry->id = CreationClub_DownloadedTextureData_AgeCounter_S;
            ++CreationClub_DownloadedTextureData_AgeCounter_S;
        }
    }

    if ((uint8_t)(value.type >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.string);
}
}   // namespace f4m_140b4ff60

// @f4 0x140b50540
// CreationClub::QueueBundleDownload   creationclubmenu.cpp:3155
namespace f4m_140b50550 {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, MovieValue*, bool);
bool Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);
uint32_t Value_ObjectInterface_GetArraySize(ObjectInterface*, void*);
bool Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, MovieValue*);
void UIUtils_CreateManagedString(Movie*, MovieValue*, const char*);
void CreationClub_QueueCreationDownload(MovieValue* item);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, MovieValue& result) const {
        return Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* member, MovieValue& value) {
        Value_ObjectInterface_SetMember(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Release() {
        if (IsManaged()) Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    uint32_t Size() const { return Value_ObjectInterface_GetArraySize(objectInterface, data.object); }
    void At(uint32_t index, MovieValue& value) const { Value_ObjectInterface_GetElement(objectInterface, data.object, index, &value); }
};
extern MovieValue CreationClub_CreationDataMap;
extern MovieValue CreationClub_ManagerObj;

void CreationClub_QueueBundleDownload(MovieValue* bundle) {
    MovieValue ownerID, item, completed, version, localVersion, ids, contentID;
    {
        MovieValue zero(0u);
        bundle->Set("bundleDownloadsFinished", zero);
        zero.Release();
    }
    bundle->Get("bundleIDs", ids);
    for (uint32_t index = 0; index < ids.Size(); ++index) {
        ids.At(index, item);
        CreationClub_CreationDataMap.Get(item.String(), item);
        {
            MovieValue owned(true);
            item.Set("owned", owned);
            owned.Release();
        }
        bundle->Get("contentId", contentID);
        UIUtils_CreateManagedString(CreationClub_ManagerObj.objectInterface->movie, &ownerID, contentID.String());
        item.Set("bundleDownloadOwnerID", ownerID);
        if (item.Get("localVersion", localVersion) && localVersion.Type() == MovieValue::Number &&
            item.Get("version", version) && version.Type() == MovieValue::Number &&
            static_cast<int32_t>(localVersion.data.number) == static_cast<int32_t>(version.data.number)) {
            bundle->Get("bundleDownloadsFinished", completed);
            MovieValue count(completed.data.integer + 1);
            bundle->Set("bundleDownloadsFinished", count);
            count.Release();
        } else {
            CreationClub_QueueCreationDownload(&item);
        }
    }
    contentID.Clear();
    ids.Clear();
    localVersion.Clear();
    version.Clear();
    completed.Clear();
    item.Clear();
    ownerID.Clear();
}
}   // namespace f4m_140b50550

// @f4 0x140b514d0
// CreationClub::UninstallCreation_NoUpdate   creationclubmenu.cpp:3341
namespace f4m_140b514e0 {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

struct GFxValue {
    void* pObjectInterface;
    uint32_t type;
    union {
        uint64_t uVal;
        bool bVal;
    };
    uint64_t unk18;

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2), bVal(b) {}
    ~GFxValue();
    bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }
};

struct BSScrapArrayAllocator {
    void* allocator;
    void* data;
    uint32_t capacity;

    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}
};

struct ScrapArray {
    BSScrapArrayAllocator alloc;
    BSTArrayBase base;

    ScrapArray();
    ~ScrapArray();

    bool empty() const { return base.size == 0; }
    BSFixedString* begin() const { return empty() ? 0 : (BSFixedString*)alloc.data; }
    BSFixedString* end() const { return empty() ? 0 : (BSFixedString*)alloc.data + base.size; }
};

struct SomeObj {
    uint64_t unk[8];
};

struct TargetObj {
    void* p0;
    uint32_t flags;
    uint32_t padc;
    void* p10;

    void CreationClub_UninstallCreation_NoUpdate();
};

extern void* DAT_1458cf080;
extern uint8_t CreationClub_bDeletingMod;

void BSFixedString_ctor(BSFixedString*) throw();
const char* BSFixedString_QString(BSFixedString*) throw();
void CreationClubPluginUtility_GetManifestFilepath(TargetObj*, BSFixedString*) throw();
void BSSystemFileStorage_ctor(SomeObj*, const char*, int, int) throw();
bool BSSystemFileStorage_IsGood(SomeObj*) throw();
void BSSystemFileStorage_dtor(SomeObj*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
void CreationClubPluginUtility_GetPluginFilesFromManifest(SomeObj*, ScrapArray*) throw();
void* TESDataHandler_GetListFile(void*, const char*) throw();
void TESFile_SetChecked(void*, int) throw();
void Value_ObjectInterface_SetMember(void*, void*, const char*, const GFxValue&, bool) throw();
void Value_ObjectInterface_ObjectRelease(void*, GFxValue*, uint64_t) throw();

BSFixedString::BSFixedString() throw() {
    BSFixedString_ctor(this);
}

ScrapArray::ScrapArray() {
    BSTArrayBase_ctor(&base);
}

ScrapArray::~ScrapArray() {
    if (alloc.data) {
        BSFixedString* items = (BSFixedString*)alloc.data;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~BSFixedString();
        }
        BSScrapArrayAllocator_Deallocate(&alloc);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}

GFxValue::~GFxValue() {
    if (IsManagedValue()) {
        Value_ObjectInterface_ObjectRelease(pObjectInterface, this, uVal);
        pObjectInterface = 0;
    }
    type = 0;
}

void TargetObj::CreationClub_UninstallCreation_NoUpdate() {
    BSFixedString str;
    CreationClubPluginUtility_GetManifestFilepath(this, &str);
    SomeObj obj;
    BSSystemFileStorage_ctor(&obj, BSFixedString_QString(&str), 0, 0);
    if (BSSystemFileStorage_IsGood(&obj)) {
        ScrapArray arr;
        CreationClubPluginUtility_GetPluginFilesFromManifest(&obj, &arr);
        for (BSFixedString* it = arr.begin(); it != arr.end(); ++it) {
            void* found = TESDataHandler_GetListFile(DAT_1458cf080, BSFixedString_QString(it));
            if (found) {
                TESFile_SetChecked(found, 0);
            }
        }
        GFxValue val1;
        Value_ObjectInterface_SetMember(p0, p10, "installQueued", val1, (flags & 0x8f) == 0xa);
        Value_ObjectInterface_SetMember(p0, p10, "uninstallQueued", GFxValue(true), (flags & 0x8f) == 0xa);
    }
    CreationClub_bDeletingMod = 0;
    BSSystemFileStorage_dtor(&obj);
}
}   // namespace f4m_140b514e0

// @f4 0x140b516e0
// CreationClub::SetLoadedPlugins   creationclubmenu.cpp:3370
namespace f4m_140b516f0 {
extern "C" void CreationClub_PopulateLibraryPluginList();
extern "C" void TESDataHandler_SortAndLoadPluginsFromPluginsFile(void* self, bool flag);
extern "C" void* DAT_1458cf080;
extern "C" uint8_t CreationClub_bChangedPluginOrder;

extern "C" void CreationClub_SetLoadedPlugins(uint8_t flag)
{
    uint8_t saved = flag;
    if (flag) {
        CreationClub_PopulateLibraryPluginList();
    }
    TESDataHandler_SortAndLoadPluginsFromPluginsFile(DAT_1458cf080, true);
    if (!saved) {
        CreationClub_PopulateLibraryPluginList();
    }
    CreationClub_bChangedPluginOrder = 1;
}
}   // namespace f4m_140b516f0

// @f4 0x140b51720
// CreationClub::ShowDetailsPageError   creationclubmenu.cpp:1854
namespace f4m_140b51730 {
struct CCManager
{
    uint8_t pad0[0x8];
    void* movie;
};

struct BSString
{
    void* m0;
    uint32_t m8;
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern CCManager* volatile CreationClub_ManagerObj;
extern int DAT_145a67608;
extern void* DAT_145a67610;
extern unsigned char DAT_142c4bb83[];
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSStringT_Set(void* str, const char* src, int len);
void UIUtils_CreateManagedString(void* movie, void* value, const char* str);
void Value_ObjectInterface_Invoke(void* self, void* a, void* b, const char* name, void* value, int64_t count, uint8_t flag);
void MemoryManager_Deallocate(void* mgr, void* ptr, int flag);
void MemoryManager_UpdateInitState(void* mgr, void* ptr);
void Value_ObjectInterface_ObjectRelease(void* obj, void* value, void* data);

void CreationClub_ShowDetailsPageError(const char* astrErrorText, int aErrorType, int aErrorResult)
{
    BSString errorText;
    GFxValue errorTextVal;
    errorTextVal.m0 = 0;
    (&errorTextVal.m8)[0] = 0;
    errorText.m0 = 0;
    errorText.m8 = 0;
    BSStringT_Set(&errorText, astrErrorText, 0);

    const char* text = (const char*)errorText.m0;
    UIUtils_CreateManagedString(CreationClub_ManagerObj->movie, &errorTextVal,
                  text ? text : (const char*)DAT_142c4bb83);

    uint8_t flag = (uint8_t)((DAT_145a67608 & 0x8f) == 0xa);
    Value_ObjectInterface_Invoke(CreationClub_ManagerObj, DAT_145a67610, 0, "ShowDetailsPageError", &errorTextVal, 1, flag);

    if (text != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, (void*)text, 0);
    }
    if ((uint8_t)(errorTextVal.m8 >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease(errorTextVal.m0, &errorTextVal, (&errorTextVal.m10)[0]);
    }
}
}   // namespace f4m_140b51730

// @f4 0x140b51d70
// CreationClub::AddCreationDataToPluginArray   creationclubmenu.cpp:3506
namespace f4m_140b51d80 {
// Generic value record: object handle, type word with flags, and a data word.
struct GenericValue {
    void* obj;              // +0x00
    unsigned int type;      // +0x08 (low 5 bits: kind, bit 6: refcounted)
    unsigned int pad;       // +0x0c
    void* data;             // +0x10
    char tail[8];           // +0x18
};

extern GenericValue CreationClub_LibraryPluginArray;

static inline bool IsObjectKind(unsigned int t) { return (t & 0x8f) == 0xa; }
static inline bool IsRefcounted(unsigned int t) { return ((t >> 6) & 1) != 0; }

unsigned int Value_ObjectInterface_GetArraySize(void* obj, void* data);
void Value_ObjectInterface_GetElement(void* obj, void* data, unsigned int index, GenericValue* out);
void Value_ObjectInterface_GetMember(void* obj, void* data, const char* name, GenericValue* out, bool isObject);
void Value_ObjectInterface_SetMember(void* obj, void* data, const char* name, GenericValue* in, bool isObject);
void Value_ObjectInterface_ObjectRelease(void* obj, GenericValue* value, void* data);

// Walks a generic array; for each element whose filename matches, stores the source value into its dataObj member.
void CreationClub_AddCreationDataToPluginArray(const char* name, GenericValue* source)
{
    unsigned int count;
    if ((CreationClub_LibraryPluginArray.type & 0x8f) == 9)
        count = Value_ObjectInterface_GetArraySize(CreationClub_LibraryPluginArray.obj, CreationClub_LibraryPluginArray.data);
    else
        count = 0;

    for (unsigned int i = 0; i < count; ++i) {
        GenericValue elem;
        GenericValue field;
        GenericValue member;
        elem.obj = nullptr; elem.type = 0;
        field.obj = nullptr; field.type = 0;
        member.obj = nullptr; member.type = 0;

        Value_ObjectInterface_GetElement(CreationClub_LibraryPluginArray.obj, CreationClub_LibraryPluginArray.data, i, &elem);
        Value_ObjectInterface_GetMember(elem.obj, elem.data, "filename", &field, IsObjectKind(elem.type));
        void* fieldData = IsRefcounted(field.type) ? *static_cast<void**>(field.data) : field.data;
        if (_stricmp(name, static_cast<const char*>(fieldData)) == 0) {
            Value_ObjectInterface_GetMember(source->obj, source->data, "text", &member, IsObjectKind(source->type));
            Value_ObjectInterface_SetMember(elem.obj, elem.data, "text", &member, IsObjectKind(elem.type));
            Value_ObjectInterface_SetMember(elem.obj, elem.data, "dataObj", source, IsObjectKind(elem.type));
        }
        if (IsRefcounted(member.type)) {
            Value_ObjectInterface_ObjectRelease(member.obj, &member, member.data);
            member.obj = nullptr;
        }
        bool fieldRef = IsRefcounted(field.type);
        member.type = 0;
        if (fieldRef) {
            Value_ObjectInterface_ObjectRelease(field.obj, &field, field.data);
            field.obj = nullptr;
        }
        bool elemRef = IsRefcounted(elem.type);
        field.type = 0;
        if (elemRef) {
            Value_ObjectInterface_ObjectRelease(elem.obj, &elem, elem.data);
            elem.obj = nullptr;
        }
    }
}
}   // namespace f4m_140b51d80

// @f4 0x140b54510
// CreationClub::GetAsyncRequestByID   creationclubmenu.cpp:793
#pragma push_macro("SF_INLINE")
namespace f4m_140b54520 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
    };

    // The pending requests and the requests not sent yet.  src: reasoned
    extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> CreationClub_PendingRequests;

    // src: PC_PDB_2019 (bound name)
    AsyncModRequest* GetAsyncRequestByID(uint64_t aReqID);
}

// The pending or queued request with the given handle, or null.  src: PC_PDB_2019 0x140b54520
CreationClub::AsyncModRequest* CreationClub::GetAsyncRequestByID(uint64_t aReqID)
{
    AsyncModRequest* request = 0;
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < CreationClub_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (CreationClub_AsyncRequestLog[i]->handle == aReqID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        request = CreationClub_AsyncRequestLog[index];
    } else {
        index = (uint32_t)-1;
        for (uint32_t i = 0; i < CreationClub_PendingRequests.size; ++i) {
            if (index != (uint32_t)-1) {
                break;
            }
            if (CreationClub_PendingRequests[i]->handle == aReqID) {
                index = i;
            }
        }
        if (index != (uint32_t)-1) {
            request = CreationClub_PendingRequests[index];
        }
    }
    return request;
}
}   // namespace f4m_140b54520
#pragma pop_macro("SF_INLINE")

// @f4 0x140b545d0
// CreationClub::LoadPNGIntoScaleformTexture   creationclubmenu.cpp:2779
namespace f4m_140b545e0 {
// src: reasoned name from the downloaded image name and encoded payload.
struct ImageDownloadRequest {
    const void* vtable;
    uintptr_t reservedRequestHeader1;
    uintptr_t reservedRequestHeader2;
    uintptr_t reservedRequestHeader3;
    const char* name;
    uintptr_t reservedRequestHeader4;
    unsigned char* data;
    int size;
};

struct ImageReceiver;
struct TextureRenderer;
struct RendererTexture;

// src: reasoned name from the renderer texture stored in this object.
struct LoadedTexture {
    const void* vtable;
    uintptr_t reservedTextureHeader1;
    uintptr_t reservedTextureHeader2;
    uintptr_t reservedTextureHeader3;
    uintptr_t reservedTextureHeader4;
    uintptr_t reservedTextureHeader5;
    uintptr_t reservedTextureHeader6;
    RendererTexture* rendererTexture;
};

// src: reasoned names from the decoder's memory stream and PNG work buffers.
struct ImageCallbacks {
    int (*read)(void*, char*, int);
    void (*skip)(void*, int);
    int (*eof)(void*);
};

struct ImageDecodeContext {
    unsigned int width;
    unsigned int height;
    int inputComponents;
    int outputComponents;
    ImageCallbacks callbacks;
    void* callbackUserData;
    int readFromCallbacks;
    int bufferLength;
    unsigned char callbackBuffer[128];
    const unsigned char* next;
    const unsigned char* end;
    const unsigned char* start;
};

struct PngDecodeState {
    ImageDecodeContext* context;
    unsigned char* compressed;
    unsigned char* expanded;
    unsigned char* pixels;
};

// src: reasoned name from the aligned allocation holding the pixel copy.
typedef unsigned char* AlignedPixelBuffer;

// src: reasoned name from the BSFixedString constructor and destructor.
typedef const char* FixedStringStorage;

// src: RTTI.
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern int stbi_vertically_flip_on_load;
extern const char* stbi_g_failure_reason;
extern const char DAT_142c4bb83[];
extern const char DAT_142d1f038[];
extern TextureRenderer BSGraphics_gRenderer;

int stbi_check_png_header(ImageDecodeContext* context);
int stbi_parse_png_file(PngDecodeState* png, int scan, int requestedComponents);
void MemoryManager_AutoScrapBuffer_ctor(AlignedPixelBuffer* buffer, size_t size, int alignment);
void MemoryManager_AutoScrapBuffer_dtor(AlignedPixelBuffer* buffer);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
FixedStringStorage* BSFixedString_ctor_2(FixedStringStorage* name, const char* text);
void BSFixedString_dtor(FixedStringStorage* name);
LoadedTexture* NiTexture_CreateEmpty(const FixedStringStorage* name, void* source, bool dynamic);
RendererTexture* BSGraphics_Renderer_CreateTextureFromBuffer(TextureRenderer* renderer, int width, int height, const void* pixels,
                              bool generateMipmaps, bool renderTarget, int mipLevels, int format, bool dynamic);
void BSScaleformExternalTexture_SetTexture(ImageReceiver* receiver, LoadedTexture* texture);
void BSScaleformExternalTexture_QGamebryoTexture(ImageReceiver* receiver);

// src: reasoned name from the decoder's row count and pixel component count.
struct DecodedImageInfo {
    int height;
    int components;
};

// src: reasoned from PNG decoding and passing the loaded texture to the UI receiver.
void LoadDownloadedPngForImageReceiver(ImageDownloadRequest* request, ImageReceiver* receiver) {
    if (!request || !receiver) {
        return;
    }

    int width = 0;
    ImageDecodeContext context;
    const unsigned char* data = request->data;
    context.start = data;
    DecodedImageInfo info;
    info.height = 0;
    info.components = 0;
    context.callbacks.read = nullptr;
    context.readFromCallbacks = 0;
    context.end = data + request->size;
    context.next = data;

    const int isPng = stbi_check_png_header(&context);
    context.next = context.start;
    unsigned char* pixels = nullptr;
    if (isPng) {
        PngDecodeState png;
        png.context = &context;
        unsigned char* decoderOwnedPixels;
        if (stbi_parse_png_file(&png, 0, 0)) {
            pixels = png.pixels;
            decoderOwnedPixels = nullptr;
            width = png.context->width;
            int& components = info.components;
            components = png.context->outputComponents;
            info.height = png.context->height;
        } else {
            decoderOwnedPixels = png.pixels;
        }

        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, decoderOwnedPixels, false);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, png.expanded, false);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, png.compressed, false);
    } else {
        stbi_g_failure_reason = DAT_142d1f038;
    }

    const int height = info.height;
    const int components = info.components;

    if (stbi_vertically_flip_on_load && pixels) {
        const int halfHeight = height >> 1;
        for (int row = 0; row < halfHeight; ++row) {
            for (int column = 0; column < width; ++column) {
                for (int channel = 0; channel < components; ++channel) {
                    const ptrdiff_t bottom =
                        ((static_cast<ptrdiff_t>(height) - row - 1) * width + column) * components + channel;
                    const ptrdiff_t top = (static_cast<ptrdiff_t>(row) * width + column) * components + channel;
                    const unsigned char sample = pixels[top];
                    pixels[top] = pixels[bottom];
                    pixels[bottom] = sample;
                }
            }
        }
    }

    const size_t size = components * height * width;
    AlignedPixelBuffer buffer;
    MemoryManager_AutoScrapBuffer_ctor(&buffer, size, 8);
    memcpy_s(buffer, size, pixels, size);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, pixels, false);

    LoadedTexture* texture;
    {
        FixedStringStorage name;
        const char* textureName = request->name ? request->name : DAT_142c4bb83;
        texture = NiTexture_CreateEmpty(BSFixedString_ctor_2(&name, textureName), nullptr, false);
        BSFixedString_dtor(&name);
    }

    const int rgbaComponents = 4;
    const int rgba8UnormFormat = 28;
    if (components == rgbaComponents) {
        texture->rendererTexture =
            BSGraphics_Renderer_CreateTextureFromBuffer(&BSGraphics_gRenderer, width, height, buffer, false, false, 0, rgba8UnormFormat, false);
    }

    BSScaleformExternalTexture_SetTexture(receiver, texture);
    BSScaleformExternalTexture_QGamebryoTexture(receiver);

    void* encodedData = request->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, encodedData, false);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
}
}   // namespace f4m_140b545e0

// @f4 0x140b54a70
// CreationClub::AddAsyncRequest_NoCreate   creationclubmenu.cpp:834
#pragma push_macro("SF_INLINE")
namespace f4m_140b54a80 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    bool IsWritingThread();
    bool IsLocked() const { return (lockValue & 0x0FFFFFFF) != 0; }
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name)
    struct AsyncModRequest;

    // The pending requests, the requests added while the list is being walked, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> CreationClub_PendingRequests;
    extern BSReadWriteLock CreationClub_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
}

// Adds a request to the pending list; when this thread already holds the list's lock for writing, the request waits
// in the second list.  src: PC_PDB_2019 0x140b54a80
void CreationClub::AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest)
{
    if (CreationClub_AsyncLogLock.IsLocked() && CreationClub_AsyncLogLock.IsWritingThread()) {
        CreationClub_PendingRequests.Add(apAddRequest);
    } else {
        CreationClub_AsyncLogLock.LockForWrite();
        CreationClub_AsyncRequestLog.Add(apAddRequest);
        CreationClub_AsyncLogLock.UnlockWrite();
    }
}
}   // namespace f4m_140b54a80
#pragma pop_macro("SF_INLINE")

// @f4 0x140b54e10
// CreationClub::DoLinkedLogin   creationclubmenu.cpp:919
namespace f4m_140b54e20 {
extern "C" void* DAT_145a679f0;
extern "C" void BSPlatform_BSBethesdaPlatform_Logout(void* self);
extern "C" void CreationClub_ShowSpinnerText(const char* text);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void CreationClub_SteamAuthLoginCallback();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);

extern "C" void CreationClub_DoLinkedLogin()
{
    BSPlatform_BSBethesdaPlatform_Logout(DAT_145a679f0);
    CreationClub_ShowSpinnerText("$Logging you in...");
    void* obj = BSSystemUtility_QInstance();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = reinterpret_cast<void*>(&CreationClub_SteamAuthLoginCallback);
    void* obj2 = BSSystemUtility_QInstance();
    BSSystemUtility_AuthenticateUser(obj2);
}
}   // namespace f4m_140b54e20

// @f4 0x140b54e60
// CreationClub::InitCreationStagingFolders   creationclubmenu.cpp:941
namespace f4m_140b54e70 {
// src: PDB 1.10.155
struct BSGameDataSystemUtility {
    void* __vftable;
    bool bBootCheck;
    bool bIsActive;
    bool bNewGameData;
    uint32_t eGameDataStatus_;
    char cGameDataDir[1055];
    unsigned int _TotalModSpaceKB;
    unsigned int uiErrNeedSizeKB;
    const char** pcCacheDrivePartitionPrefixesA;
    unsigned int uiNumCacheDrivePartitions;
    unsigned int uiAppType;
    unsigned int uiAttributes;
    char cModsStagingDirectory[260];
};

// src: PDB 1.10.155
struct FixedLengthMemoryManagementPol_260 {
    char pMemberString[260];
};

// src: PDB 1.10.155
struct BSStaticStringT_260 : FixedLengthMemoryManagementPol_260 {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStaticStringT_260() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c57a60[];  // "%s%s"
extern const char DAT_142d1f5ec[];  // "%sdata"
extern const char DAT_142d1f5f4[];  // "%s%s/"
extern const char* DAT_14377e808;
extern unsigned char CreationClub_strCKMDownloadFolder[];

extern BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance();
extern void BSStringT_SPrintF(void* dst, const char* fmt, ...);
extern bool BSSystemDir_MakeDir(const char* path);
extern void BSStringT_SPrintF_2(void* dst, const char* fmt, ...);

// CreationClub::InitCreationStagingFolders // src: PDB 1.10.155
void CreationClub_InitCreationStagingFolders(void* this_ptr) {
    const char* str = DAT_14377e808;
    BSStaticStringT_260 strPath;
    BSGameDataSystemUtility* utility = BSGameDataSystemUtility_QInstance();
    BSStringT_SPrintF(&strPath, DAT_142c57a60, utility->cModsStagingDirectory, str);
    const char* fallback = DAT_142c4bb83;
    const char* pString = strPath.pString != nullptr ? strPath.pString : fallback;
    BSSystemDir_MakeDir(pString);
    utility = BSGameDataSystemUtility_QInstance();
    BSStringT_SPrintF(&strPath, DAT_142d1f5ec, utility->cModsStagingDirectory);
    pString = strPath.pString != nullptr ? strPath.pString : fallback;
    BSSystemDir_MakeDir(pString);
    const char* downloadDir = DAT_14377e808;
    utility = BSGameDataSystemUtility_QInstance();
    BSStringT_SPrintF_2(CreationClub_strCKMDownloadFolder, DAT_142d1f5f4, utility->cModsStagingDirectory, downloadDir);
}
}   // namespace f4m_140b54e70

// @f4 0x140b55130
// <lambda_056534fdd24ac7a34d8aae2ee64d71a1>::operator()   creationclubmenu.cpp:1554
namespace f4m_140b55140 {
extern "C" void BSSystemFile_DeleteFileA(const char* path);

extern "C" int lambda_056534fd_op_call(void* self, const char* path)
{
    char* dot = const_cast<char*>(strrchr(path, '.'));
    if (dot != nullptr) {
        if (_stricmp(dot, ".ckm") == 0) {
            BSSystemFile_DeleteFileA(path);
        }
    }
    return 1;
}
}   // namespace f4m_140b55140

// @f4 0x140b55180
// <lambda_056534fdd24ac7a34d8aae2ee64d71a1>::<helper_func_cdecl>   creationclubmenu.cpp:1561
namespace f4m_140b55190 {
void BSSystemFile_DeleteFileA(const char* path);

int32_t lambda_056534fd(const char* path)
{
    const char* extension = strrchr(path, '.');
    if (extension && _stricmp(extension, ".ckm") == 0)
        BSSystemFile_DeleteFileA(path);
    return 1;
}
}   // namespace f4m_140b55190

// @f4 0x140b55300
// CreationClub::ConfirmCloseCC   creationclubmenu.cpp:1712
#pragma push_macro("SF_INLINE")
namespace f4m_140b55310 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* DAT_1458d0ae8;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // Resets the changed creations when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (0x10 bytes)
    class CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        CreationChanged_ConfirmResetCallback() : answer(0) {}
        int answer;
    };

    // The menu's movie root and whether creations were changed.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;
    extern bool CreationClub_bChangedPluginOrder;

    // src: PC_PDB_2019 (bound name)
    void ConfirmCloseCC();
}

// When creations were changed, asks the user to confirm resetting them; otherwise closes the menu.
// src: PC_PDB_2019 0x140b55310
void CreationClub::ConfirmCloseCC()
{
    if (CreationClub_bChangedPluginOrder) {
        DAT_1458d0ae8->CreateYesNoMessage("", "$ChangedCreations_ConfirmReset", new CreationChanged_ConfirmResetCallback(),
                                          kWarning_ModManager, false, false);
    } else {
        CreationClub_ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
    }
}
}   // namespace f4m_140b55310
#pragma pop_macro("SF_INLINE")

// @f4 0x140b55600
// CreationClub::CleanupGFxValues   creationclubmenu.cpp:1763
namespace f4m_140b55610 {
extern unsigned int DAT_145a67608;
extern unsigned __int64 DAT_145a67610;
extern unsigned __int64 CreationClub_ManagerObj;
extern unsigned int DAT_145a67628;
extern unsigned __int64 DAT_145a67630;
extern unsigned __int64 CreationClub_LoginObj;
extern unsigned int DAT_145a67648;
extern unsigned __int64 DAT_145a67650;
extern unsigned __int64 CreationClub_CreationCategoryArray;
extern unsigned int DAT_145a67668;
extern unsigned __int64 DAT_145a67670;
extern unsigned __int64 CreationClub_CreationDataMap;
extern unsigned int DAT_145a67688;
extern unsigned __int64 DAT_145a67690;
extern unsigned __int64 CreationClub_LibraryPluginArray;
void Value_ObjectInterface_ObjectRelease(unsigned __int64, void*, unsigned __int64);

void CreationClub_CleanupGFxValues()
{
	if (((unsigned char)(DAT_145a67608 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(CreationClub_ManagerObj, &CreationClub_ManagerObj, DAT_145a67610);
	CreationClub_ManagerObj = 0;
	}
	unsigned int v0 = DAT_145a67628;
	DAT_145a67608 = 1;
	if (((unsigned char)(v0 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(CreationClub_LoginObj, &CreationClub_LoginObj, DAT_145a67630);
	CreationClub_LoginObj = 0;
	}
	unsigned int v1 = DAT_145a67648;
	DAT_145a67628 = 1;
	if (((unsigned char)(v1 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(CreationClub_CreationCategoryArray, &CreationClub_CreationCategoryArray, DAT_145a67650);
	CreationClub_CreationCategoryArray = 0;
	}
	unsigned int v2 = DAT_145a67668;
	DAT_145a67648 = 1;
	if (((unsigned char)(v2 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(CreationClub_CreationDataMap, &CreationClub_CreationDataMap, DAT_145a67670);
	CreationClub_CreationDataMap = 0;
	}
	unsigned int v3 = DAT_145a67688;
	DAT_145a67668 = 1;
	if (((unsigned char)(v3 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(CreationClub_LibraryPluginArray, &CreationClub_LibraryPluginArray, DAT_145a67690);
	CreationClub_LibraryPluginArray = 0;
	}
	DAT_145a67688 = 1;
}
}   // namespace f4m_140b55610

// @f4 0x140b55730
// CreationClub::CleanupTextureData   creationclubmenu.cpp:1782
namespace f4m_140b55740 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Slot_140b55740 {
    char state[0x28];
};

extern int CreationClub_DownloadedTextureData_AgeCounter_S;
extern Slot_140b55740* CreationClub_DownloadedTexturesA;

void CreationClub_DownloadedTextureData_FreeTexture(Slot_140b55740* slot) throw();
void BSScaleformExternalTexture_dtor(Slot_140b55740* slot) throw();

void CreationClub_CleanupTextureData()
{
    CreationClub_DownloadedTextureData_AgeCounter_S = 0;
    for (int i = 0; i < 0x7d; ++i)
        CreationClub_DownloadedTextureData_FreeTexture(&CreationClub_DownloadedTexturesA[i]);
    Slot_140b55740* slots = CreationClub_DownloadedTexturesA;
    if (slots) {
        void* block = (char*)slots - 8;
        int count = *(int*)block;
        Slot_140b55740* slot = slots + count;
        while (--count >= 0) {
            --slot;
            BSScaleformExternalTexture_dtor(slot);
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(block, false);
    }
    CreationClub_DownloadedTexturesA = 0;
}
}   // namespace f4m_140b55740

// @f4 0x140b557f0
// CreationClub::TryCleanUpTextureData   creationclubmenu.cpp:1792
namespace f4m_140b55800 {
// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString;

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The queue of messages to the game's menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The message queue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QCreationClubMenu();
}

// An object whose two flags at +0x25 are set when changed creations need a reload.  src: reasoned
struct ReloadFlags {
    uint8_t pad00[0x25];
    bool reloadA;   // +25
    bool reloadB;   // +26
};
extern ReloadFlags* appMain;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kCleanup = 4,
    };

    // The queued actions, the updates left before the cleanup, and whether creations were changed.  src: reasoned
    extern uint32_t CreationClub_QueuedActions;
    extern int CreationClub_NumFramesBeforeImageRelease;
    extern bool CreationClub_bChangedPluginOrder;

    // src: PC_PDB_2019 (bound names)
    void CleanupTextureData();
    void TryCleanUpTextureData();
}

// When a cleanup is queued and its wait is over: frees the menu's textures, hides the menu and, when creations were
// changed, asks for a reload.  src: PC_PDB_2019 0x140b55800
void CreationClub::TryCleanUpTextureData()
{
    if (((CreationClub_QueuedActions >> kCleanup) & 1) ? true : false) {
        if (CreationClub_NumFramesBeforeImageRelease == 0) {
            CleanupTextureData();
            CreationClub_QueuedActions &= ~(1u << kCleanup);
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QCreationClubMenu(), kMessage_Hide);
            if (CreationClub_bChangedPluginOrder) {
                ReloadFlags* flags = appMain;
                flags->reloadA = true;
                flags->reloadB = true;
                CreationClub_bChangedPluginOrder = false;
            }
        } else {
            --CreationClub_NumFramesBeforeImageRelease;
        }
    }
}
}   // namespace f4m_140b55800

// @f4 0x140b56b40
// CreationClub::LinkAccount   creationclubmenu.cpp:2136
namespace f4m_140b56b50 {
// src: reasoned (a script/console context with a callback at 0xA8)
struct Context_140b56b50
{
    uint8_t unk00[0xA8];
    void (*callback)(); // 0xA8
};

Context_140b56b50* BSSystemUtility_QInstance(); // the context
void               CreationClub_SteamAuthLinkCallback(); // the callback
void               BSSystemUtility_AuthenticateUser(Context_140b56b50* context);

// Installs the callback on the context and starts it.
void CreationClub_LinkAccount()
{
    BSSystemUtility_QInstance()->callback = CreationClub_SteamAuthLinkCallback;
    BSSystemUtility_AuthenticateUser(BSSystemUtility_QInstance());
}
}   // namespace f4m_140b56b50

// @f4 0x140b56cb0
// CreationClub::VirtualKeyboardDone   creationclubmenu.cpp:2771
namespace f4m_140b56cc0 {
extern unsigned int CreationClub_QueuedActions;
extern char CreationClub_strEnteredText[];
unsigned __int64 BSStringT_Set(void*, unsigned __int64, unsigned int);

void CreationClub_VirtualKeyboardDone(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BSStringT_Set(CreationClub_strEnteredText, auiArg1, 0);
	unsigned __int64 v0 = r0;
	CreationClub_QueuedActions = CreationClub_QueuedActions | 8;
}
}   // namespace f4m_140b56cc0

// @f4 0x140b56eb0
// CreationClub::EmergencyCloseCreationClub   creationclubmenu.cpp:3146
namespace f4m_140b56ec0 {
extern void* CreationClub_ManagerObj;
extern uint32_t DAT_145a67608;
extern void* DAT_145a67610;

void CreationClub_CleanupRequests();
void CreationClub_CleanupGFxValues();
void CreationClub_CleanupTextureData();
void Value_ObjectInterface_Invoke(void*, void*, int, const char*, int64_t, int64_t, bool);

void CreationClub_EmergencyCloseCreationClub()
{
    Value_ObjectInterface_Invoke(CreationClub_ManagerObj, DAT_145a67610, 0, "onConfirmCloseManager", 0, 0, (DAT_145a67608 & 143) == 10);
    CreationClub_CleanupRequests();
    CreationClub_CleanupGFxValues();
    CreationClub_CleanupTextureData();
}
}   // namespace f4m_140b56ec0

// @f4 0x140b574f0
// <lambda_2d5c8dadeaadfd1d2d894dfd1c1e7190>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b57500 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2d5c8dad_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b57500

// @f4 0x140b57570
// <lambda_78608b075188f87f4903d1d7baa21bb2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b57580 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_78608b07_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b57580

// @f4 0x140b57600
// <lambda_c922539a66393f8e20e99439a03b1371>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b57610 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c922539a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b57610

// @f4 0x140b57620
// <lambda_c922539a66393f8e20e99439a03b1371>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b57630 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_c922539a(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b57630

// @f4 0x140b57670
// <lambda_790e136b8aacc6965a0d815fdc20256b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b57680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_790e136b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b57680

// @f4 0x140b576c0
// <lambda_790e136b8aacc6965a0d815fdc20256b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b576d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_790e136b(ManagedObject* const& object)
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
}   // namespace f4m_140b576d0

// @f4 0x140b57c80
// ClearArray<CreationClub::AsyncModRequest,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140b57c90 {
// ClearArray_f: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_f(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_f(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140b57c90

// @f4 0x140b57d10
// ClearArray<CreationClub::DownloadCreationData,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140b57d20 {
struct FUN_140b57d20_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_ForEach(FUN_140b57d20_Array* array, void* scratch);

// Destroys the elements, then clears the array, freeing its storage when requested.
void ClearArray_2(FUN_140b57d20_Array* array, bool release)
{
    void* scratch;
    BSTArray_ForEach(array, &scratch);
    if (array->allocator.data) {
        if (release) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140b57d20

// @f4 0x140b57db0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::ConstructItems<BSStringT<char,-1,DynamicMemoryManagementPol> const &>   bstarray.inl:1352
namespace f4m_140b57dc0 {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void BSStringT_Set(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_Set(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b57dc0
void BSTArray<String, BSTArrayHeapAllocator>::ConstructItems<const String&>(
    unsigned aiStartIndex, unsigned aiCount, const String& aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) String(aP0);
}
}   // namespace f4m_140b57dc0

// @f4 0x140b57e30
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::ConstructItems<BSPlatform::BNetImage const &>   bstarray.inl:1352
namespace f4m_140b57e40 {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void BSStringT_Set(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_Set(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

namespace BSPlatform {
class BNetImage {
    String imageName;
    unsigned __int64 imageData;
};
}

using BSPlatform::BNetImage;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b57e40
void BSTArray<BNetImage, BSTArrayHeapAllocator>::ConstructItems<const BNetImage&>(
    unsigned aiStartIndex, unsigned aiCount, const BNetImage& aP0)
{
    BNetImage* next = static_cast<BNetImage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BNetImage(aP0);
}
}   // namespace f4m_140b57e40

// @f4 0x140b57eb0
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::ConstructItems<BSPlatform::BSCreation const &>   bstarray.inl:1352
namespace f4m_140b57ec0 {
struct CreationText {
  char *data;
  unsigned short length, capacity;
  void BSStringT_Set(const char *value, unsigned length);
  CreationText(const CreationText &other) throw()
      : data(0), length(0), capacity(0) {
    BSStringT_Set(other.data ? other.data : "", 0);
  }
};

struct CreationFileList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor(const CreationFileList &other);
  CreationFileList(const CreationFileList &other) throw() {
    BSTArray_ctor(other);
  }
};
struct CreationCategoryList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_2(const CreationCategoryList &other);
  CreationCategoryList(const CreationCategoryList &other) throw() {
    BSTArray_ctor_2(other);
  }
};

namespace BSPlatform {
struct BSCreation {
  unsigned char owned, installed, enabled;
  CreationText title, description, author, identifier, thumbnail;
  unsigned __int64 contentID;
  CreationFileList files;
  unsigned revision;
  CreationCategoryList categories;
  CreationText platform;
  unsigned rating, ratingCount;
  CreationText displayPrice;
  unsigned char available, featured;
  CreationText version;
  unsigned size, price, credits;
  unsigned __int64 published;
  unsigned char status;
  unsigned flags;
  unsigned __int64 created, modified;
};
} // namespace BSPlatform

void BSTArray_ConstructItems(BSTArrayHeapAllocator &storage, unsigned index,
                   unsigned count, const BSPlatform::BSCreation &source) {
  BSPlatform::BSCreation *element =
      static_cast<BSPlatform::BSCreation *>(storage.data) + index;
  for (unsigned i = 0; i < count; ++i, ++element)
    new (element) BSPlatform::BSCreation(source);
}
}   // namespace f4m_140b57ec0

// @f4 0x140b58150
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::ConstructItems<BSPlatform::BSLegalDocument const &>   bstarray.inl:1352
namespace f4m_140b58160 {
void BSPlatform_BSLegalDocument_ctor(void* entry, void* context);

struct Entry64
{
    uint8_t unk00[0x40];
};

struct EntryTable
{
    Entry64* entries;
};

void BSTArray_ConstructItems_2(EntryTable* table, uint32_t index, uint32_t count, void* context)
{
    Entry64* entry = &table->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
            BSPlatform_BSLegalDocument_ctor(entry, context);
        ++entry;
    }
}
}   // namespace f4m_140b58160

// @f4 0x140b581a0
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSCreation,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140b581b0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b581b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The size of an element.
const uint64_t kUnknown140b581b0ItemSize = 0x108;

// An element of 0x108 bytes.
struct Unknown140b581b0Item {
    void BSPlatform_BSCreation_op_assign(const Unknown140b581b0Item* other);
};

// A position in an Unknown140b581b0Array.
struct Unknown140b581b0Iterator {
    explicit Unknown140b581b0Iterator(Unknown140b581b0Item* item) : item(item) {}
    Unknown140b581b0Item*& Get() { return item; }
    Unknown140b581b0Item& operator*() const { return *item; }
    Unknown140b581b0Iterator& operator++()
    {
        Get() = reinterpret_cast<Unknown140b581b0Item*>(reinterpret_cast<char*>(item) + kUnknown140b581b0ItemSize);
        return *this;
    }
    bool operator!=(const Unknown140b581b0Iterator& other) const { return item != other.item; }

    Unknown140b581b0Item* item;
};

// A BSTArray of Unknown140b581b0Item on the heap allocator.
struct Unknown140b581b0Array {
    Unknown140b581b0Item* At(uint32_t index) const
    {
        return reinterpret_cast<Unknown140b581b0Item*>(static_cast<char*>(allocator.data) + index * kUnknown140b581b0ItemSize);
    }
    Unknown140b581b0Iterator begin() const
    {
        Unknown140b581b0Item* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown140b581b0Item*>(allocator.data);
        }
        return Unknown140b581b0Iterator(first);
    }
    Unknown140b581b0Iterator end() const
    {
        Unknown140b581b0Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = At(base.size);
        }
        return Unknown140b581b0Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_SetSize(Unknown140b581b0Array* array, uint32_t count);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140b581b0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_ConstructItems(Unknown140b581b0Array* array, uint32_t index, uint32_t count, const Unknown140b581b0Item* item);

// Copies source into dest: assigns over dest's items when it already holds enough of them, otherwise reserves room,
// assigns over the items dest has and appends the rest. Returns false when the room cannot be had.
bool BSTArray_CopyTo(const Unknown140b581b0Array* source, Unknown140b581b0Array* dest)
{
    if (dest->base.size >= source->base.size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            dest->At(i++)->BSPlatform_BSCreation_op_assign(&item);
        }
        BSTArray_SetSize(dest, source->base.size);
        return true;
    }
    if (dest->allocator.capacity < source->base.size) {
        Unknown140b581b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest->allocator;
        if (!BSTArrayBase_SetAllocSize(&dest->base, functor, dest->allocator.capacity, source->base.size, 0x108)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t size = dest->base.size;
    for (auto& item : *source) {
        if (i < size) {
            dest->At(i++)->BSPlatform_BSCreation_op_assign(&item);
        } else {
            Unknown140b581b0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &dest->allocator;
            uint32_t index = dest->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), dest->allocator.capacity, 0x108);
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                BSTArray_ConstructItems(dest, index, 1, &item);
            }
        }
    }
    return true;
}
}   // namespace f4m_140b581b0

// @f4 0x140b58320
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140b58330 {
namespace BSPlatform {
    // A legal document shown by the platform service.
    class BSLegalDocument
    {
    public:
        BSLegalDocument& operator=(const BSLegalDocument& arRHS);
        uint8_t reserved[0x40];
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140b58330
template <>
template <>
bool BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPlatform::BSLegalDocument))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140b58330

// @f4 0x140b58440
// Find<CreationClub::AsyncModRequest *,<lambda_3c676674916e8f7f5d6297a795e47814>,BSTArrayHeapAllocator,unsigned __int64>   bstarrayalg.h:197
namespace f4m_140b58450 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_f(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140b58450

// @f4 0x140b58490
// Find<CreationClub::AsyncModRequest *,<lambda_62458e07d968ec7822e219350c4d8725>,BSTArrayHeapAllocator,unsigned __int64>   bstarrayalg.h:197
namespace f4m_140b584a0 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_2(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140b584a0

// @f4 0x140b584e0
// Find<CreationClub::AsyncModRequest *,<lambda_fec121779b5f1be1e64fd679ea85a69c>,BSTArrayHeapAllocator,unsigned __int64>   bstarrayalg.h:197
namespace f4m_140b584f0 {
// An 8-byte identifier used to look up an entry.
struct SearchKey {
    uint64_t id;
};

// The element type held by the searched array; its identifier is at +0x8.
struct SearchEntry {
    void* link;     // +0x00
    uint64_t id;    // +0x08
};

// The array object: the entry-pointer vector lives at +0x00 and the element
// count at +0x10.
struct SearchArray {
    SearchEntry** entries;  // +0x00
    uint32_t capacity;      // +0x08
    uint32_t reserved;      // +0x0C
    uint32_t count;         // +0x10
};

// Find_3: linear search for the first entry whose identifier matches
// the key, starting at startIndex.  Returns -1 when nothing matches.
int Find_3(const SearchArray* array, const SearchKey* key, uint32_t startIndex) {
    const uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = startIndex; i < count && found == -1; ++i) {
        if (array->entries[i]->id == key->id) {
            found = static_cast<int>(i);
        }
    }
    return found;
}
}   // namespace f4m_140b584f0

// @f4 0x140b58530
// Find<CreationClub::DownloadImageRequest *,ArrayEqualFunctor<CreationClub::DownloadImageRequest *,CreationClub::DownloadImageRequest *>,BSTArrayHeapAllocator,CreationClub::DownloadImageRequest *>   bstarrayalg.h:197
namespace f4m_140b58540 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_4(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b58540

// @f4 0x140b58580
// Find<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator,CreationClub::DownloadImageRequest *>   bstarrayalg.h:220
namespace f4m_140b58590 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_5(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b58590

// @f4 0x140b585d0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<CreationClub::AsyncModRequest> >   bstarray.h:676
namespace f4m_140b585e0 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_2();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_2()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b585e0

// @f4 0x140b58630
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<CreationClub::DownloadCreationData> >   bstarray.h:676
namespace f4m_140b58640 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAlignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019 (class and member names)
        class Value {
        public:
            class ObjectInterface {
            public:
                void ObjectRelease(Value* val, void* pobj);
            };

            ~Value()
            {
                if (IsManagedValue()) {
                    ReleaseManagedValue();
                }
                Type = 0;
            }
            bool IsManagedValue() const { return (Type >> 6) & 1; }
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = nullptr;
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            void* mValue;
        };
    }
}

namespace CreationClub {
    // src: PC_PDB_2019 (struct name).  Reasoned: the leading Scaleform value is the only member with a destructor.
    struct DownloadCreationData {
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        Scaleform::GFx::Value kValue;
    };
}

namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };

    // src: PC_PDB_2019 (struct name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& apElement) const
        {
            delete apElement;
            return Continue;
        }
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apItem) : pCurrent(apItem) {}
    T& operator*() const { return *pCurrent; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x140b58640
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    const auto first = begin();
    const auto last = end();
    for (auto item = first; item != last; ++item) {
        if (functor(*item) == BSContainer::Stop) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult
BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>::ForEach(
    BSContainer::ArrayElementDeleter<CreationClub::DownloadCreationData>& functor);
}   // namespace f4m_140b58640

// @f4 0x140b588a0
// BSSystemDir::ForEachFile<<lambda_102b55c0a0da10d6b9ca421581aed207> >   bssystemdir.h:94
namespace f4m_140b588b0 {
struct DirEntryIter_140b588b0 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b588b0 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b588b0* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b588b0* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b588b0* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b588b0* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_102b55c0_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b588b0(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b588b0 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b588b0 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b588b0(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_102b55c0_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b588b0

// @f4 0x140b58a50
// BSSystemDir::ForEachFile<<lambda_4cc1b7ebbb233c6074adad8e271d6326> >   bssystemdir.h:94
namespace f4m_140b58a60 {
struct DirEntryIter_140b58a60 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b58a60 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b58a60* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b58a60* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b58a60* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b58a60* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_4cc1b7eb_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b58a60(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b58a60 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b58a60 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b58a60(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_4cc1b7eb_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b58a60

// @f4 0x140b58c00
// BSSystemDir::ForEachFile<<lambda_b1f9f1be5bfa667e5816c3fc5490d7a8> >   bssystemdir.h:94
namespace f4m_140b58c10 {
struct DirEntryIter_140b58c10 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b58c10 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter_140b58c10* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter_140b58c10* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter_140b58c10* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf_140b58c10* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int lambda_b1f9f1be_op_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b58c10(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b58c10 iter;
    BSSystemDir_ctor(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (BSSystemDir_NextEntry(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b58c10 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b58c10(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = lambda_b1f9f1be_op_call(ctx, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&iter);
    return result;
}
}   // namespace f4m_140b58c10

// @f4 0x140b58db0
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int6   xmemory0:22
namespace f4m_140b58dc0 {
// std_Allocate: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58dc0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58dc0* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58dc0) < a_count ||
               (block = HeapAllocate_140b58dc0(a_count * sizeof(Item_140b58dc0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58dc0*>(block);
}
}   // namespace f4m_140b58dc0

// @f4 0x140b58e20
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const    xmemory0:22
namespace f4m_140b58e30 {
// std_Allocate_2: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58e30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58e30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58e30* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58e30) < a_count ||
               (block = HeapAllocate_140b58e30(a_count * sizeof(Item_140b58e30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58e30*>(block);
}
}   // namespace f4m_140b58e30

// @f4 0x140b58e90
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<st   xmemory0:22
namespace f4m_140b58ea0 {
// std_Allocate_3: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58ea0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58ea0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58ea0* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58ea0) < a_count ||
               (block = HeapAllocate_140b58ea0(a_count * sizeof(Item_140b58ea0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58ea0*>(block);
}
}   // namespace f4m_140b58ea0

// @f4 0x140b58f00
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocat   xmemory0:22
namespace f4m_140b58f10 {
// std_Allocate_4: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58f10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58f10(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58f10* std_Allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58f10) < a_count ||
               (block = HeapAllocate_140b58f10(a_count * sizeof(Item_140b58f10))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58f10*>(block);
}
}   // namespace f4m_140b58f10

// @f4 0x140b58f70
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatf   xmemory0:22
namespace f4m_140b58f80 {
// std_Allocate_5: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58f80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58f80(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58f80* std_Allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58f80) < a_count ||
               (block = HeapAllocate_140b58f80(a_count * sizeof(Item_140b58f80))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58f80*>(block);
}
}   // namespace f4m_140b58f80

// @f4 0x140b58fe0
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __   xmemory0:22
namespace f4m_140b58ff0 {
// std_Allocate_6: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58ff0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58ff0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58ff0* std_Allocate_6(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58ff0) < a_count ||
               (block = HeapAllocate_140b58ff0(a_count * sizeof(Item_140b58ff0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58ff0*>(block);
}
}   // namespace f4m_140b58ff0

// @f4 0x140b59050
// std::_Allocate<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,un   xmemory0:22
namespace f4m_140b59060 {
// std_Allocate_7: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b59060 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b59060(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b59060* std_Allocate_7(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b59060) < a_count ||
               (block = HeapAllocate_140b59060(a_count * sizeof(Item_140b59060))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b59060*>(block);
}
}   // namespace f4m_140b59060

// @f4 0x140b597a0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [10]>   bsgfxobject.h:91
namespace f4m_140b597b0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_2(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b597b0

// @f4 0x140b59860
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [16]>   bsgfxobject.h:91
namespace f4m_140b59870 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_3(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b59870

// @f4 0x140b59920
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [11]>   bsgfxobject.h:91
namespace f4m_140b59930 {
// BSGFxObject_make_unique_ptr_4: builds a GFx shader target object (0xb0 bytes, game-shared heap with a
// one-time init guard on the DAT_1438cce00 state dword) for a named movie element, then
// delivers it through the caller's destination pointer: the previously held target is
// destroyed first (vtable slot 0 with flag 1), and the new pointer is stored. If the
// destination aliases the internal staging slot, the freshly built target is destroyed
// instead of stored.

class GfxTarget // stand-in for the 0xb0-byte GFx target object; slot 0 destroys it
{
public:
    virtual void vt00(unsigned int flags); // flags & 1 frees the object after cleanup
};

extern unsigned char DAT_1438cc980; // shared memory heap object
extern unsigned int DAT_1438cce00;  // heap init state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
GfxTarget* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int align, unsigned int flags);
GfxTarget* BSGFxShaderFXTarget_ctor(GfxTarget* raw, void* a2, const char* a3);

void BSGFxObject_make_unique_ptr_4(GfxTarget** out, void* a2, const char* a3)
{
    GfxTarget* src;
    GfxTarget** staging = &src;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    GfxTarget* raw = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, 0);
    src = raw ? BSGFxShaderFXTarget_ctor(raw, a2, a3) : NULL;
    if (out != staging)
    {
        GfxTarget* old = *out;
        if (src != old)
        {
            if (old)
                old->vt00(1);
            *out = src;
        }
    }
    else if (src)
    {
        src->vt00(1);
    }
}
}   // namespace f4m_140b59930

// @f4 0x140b599e0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [13]>   bsgfxobject.h:91
namespace f4m_140b599f0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_5(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b599f0

// @f4 0x140b59b40
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59b50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59b50

// @f4 0x140b59b60
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59b70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59b70

// @f4 0x140b59b80
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59b90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59b90

// @f4 0x140b59cc0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59cd0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59cd0

// @f4 0x140b59ce0
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140b59cf0 {
namespace BSPlatform
{
    class BNetImage
    {
    public:
        char data[0x18];
    };
}

// Stand-ins for the out-of-line constructors (BSTArrayHeapAllocator_ctor, BSTArrayBase_ctor).
struct Alloc_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    Alloc_FUN_141b10fd0();
};

struct ArrayBase_FUN_141b10d00 : BSTArrayBase
{
    ArrayBase_FUN_141b10d00();
    bool InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

inline bool ArrayBase_FUN_141b10d00::InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize)
{
    return BSTArrayBase_InitialReserve(this, allocator, capacity, itemSize);
}

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator> : public Alloc_FUN_141b10fd0, public ArrayBase_FUN_141b10d00
{
public:
    BSTArray(const BSTArray& aCopy);
    uint32_t Add(const BSPlatform::BNetImage& aItem);

    const BSPlatform::BNetImage* begin() const { return size == 0 ? 0 : (const BSPlatform::BNetImage*)data; }
    const BSPlatform::BNetImage* end() const { return size == 0 ? 0 : (const BSPlatform::BNetImage*)data + size; }
};

// src: PC_PDB_2019 0x140b59cf0
BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::BSTArray(const BSTArray& aCopy)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, aCopy.size, sizeof(BSPlatform::BNetImage));
    const BSPlatform::BNetImage* it = aCopy.begin();
    const BSPlatform::BNetImage* last = aCopy.end();
    for (; it != last; ++it)
        Add(*it);
}
}   // namespace f4m_140b59cf0

// @f4 0x140b59d80
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59d90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59d90

// @f4 0x140b59da0
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59db0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59db0

// @f4 0x140b59ea0
// TMenuFactory<CreationClubMenu,&g_pCreationClubMenuNameA>::TMenuFactory<CreationClubMenu,&g_pCreationClubMenuNameA>   tmenufactory.h:39
namespace f4m_140b59eb0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the CreationClubMenu creator with the UI, creating the UI on first use.  src: STRING "CreationClubMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "CreationClubMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b59eb0

// @f4 0x140b5a230
// BSPlatform::BNetImage::BNetImage
namespace f4m_140b5a240 {
extern "C" void BSStringT_Set(void* self, const char* str, uint32_t flags);
extern "C" const char DAT_142c4bb83;

struct FUN_140b5a240_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" FUN_140b5a240_Struct* BSPlatform_BNetImage_ctor(FUN_140b5a240_Struct* self, FUN_140b5a240_Struct* src)
{
    self->unk00 = 0;
    self->unk08 = 0;
    const char* str = reinterpret_cast<const char*>(src->unk00);
    if (str == nullptr) {
        str = &DAT_142c4bb83;
    }
    BSStringT_Set(self, str, 0);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_140b5a240

// @f4 0x140b5a280
// BSPlatform::BSCreation::BSCreation
namespace f4m_140b5a290 {
// src: PC_PDB_2019 0x140b5a290 (function name)
// src: PDB 1.10.155 (members, the string's and the array's members, the enum)
// src: RTTI (BSPlatform::BSCreation, BSPlatform::BNetImage, BSTArray, BSStringT, DynamicMemoryManagementPol)
// Private stand-ins until include/ has these types.

template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    bool Set(const Character* apString, unsigned __int64 auiLength);

    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }

    const Character* QString() const { return pString ? pString : ""; }

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <class Item, class HeapAllocator>
class BSTArray : protected HeapAllocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arArray);

};

namespace BSPlatform
{
    enum BNetPlatform
    {
        BNET_WINDOWS = 0,
        BNET_PS4 = 1,
        BNET_XB1 = 2
    };

    class BNetImage
    {
    public:
        BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
        unsigned __int64 uiImageSize;
    };

    class BSCreation
    {
    public:
        BSCreation(const BSCreation& rhs);

        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;
        BNetImage PreviewImage;
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
        BNetPlatform Platform;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;
        BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;
        int iContentId;
        int iEntitlementId;
        BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        unsigned __int64 uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        unsigned __int64 uiOriginalPrice;
        unsigned __int64 uiCurrentPrice;
    };

    // The copy constructor, compiler-generated in the original (the PDB marks it so), written out member-wise as the
    // compiler builds it, because the checker binds only a definition.
    BSCreation::BSCreation(const BSCreation& rhs)
        : bIsBrief(rhs.bIsBrief), bIsOwned(rhs.bIsOwned), bIsBundle(rhs.bIsBundle), sTitle(rhs.sTitle),
          sDescription(rhs.sDescription), sAuthorName(rhs.sAuthorName), sAuthorEmail(rhs.sAuthorEmail),
          PreviewImage(rhs.PreviewImage), DetailedImages(rhs.DetailedImages), Platform(rhs.Platform),
          Categories(rhs.Categories), sContentId(rhs.sContentId), iContentId(rhs.iContentId),
          iEntitlementId(rhs.iEntitlementId), sCatalogItemId(rhs.sCatalogItemId), bIsPublished(rhs.bIsPublished),
          bIsPublic(rhs.bIsPublic), sLastUpdated(rhs.sLastUpdated), iProjectId(rhs.iProjectId),
          iBranchId(rhs.iBranchId), iVersion(rhs.iVersion), uiFileSize(rhs.uiFileSize), bOnSale(rhs.bOnSale),
          uiPriceId(rhs.uiPriceId), uiOriginalPrice(rhs.uiOriginalPrice), uiCurrentPrice(rhs.uiCurrentPrice)
    {
    }
}
}   // namespace f4m_140b5a290

// @f4 0x140b5a4c0
// BSPlatform::BSSearchParams::BSSearchParams   bsusercontent.h:413
namespace f4m_140b5a4d0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class BSTArray_140b5a4d0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140b5a4d0() throw() {}
};

struct Span_140b5a4d0
{
    void* data;
    uint32_t count;
    Span_140b5a4d0() throw() : data(0), count(0) {}
};

struct Limits_140b5a4d0
{
    uint32_t mode;
    uint32_t limit;
    uint32_t reserved;
    Limits_140b5a4d0() throw() : mode(1), limit(0x1f4), reserved(0) {}
};

class Config_140b5a4d0
{
public:
    Config_140b5a4d0() throw();

    Limits_140b5a4d0 limits;                        // 0x00
    Span_140b5a4d0 first;                           // 0x10
    Span_140b5a4d0 second;                          // 0x20
    BSTArray_140b5a4d0 items;                       // 0x30
};

Config_140b5a4d0::Config_140b5a4d0() throw()
{
}
}   // namespace f4m_140b5a4d0

// @f4 0x140b5a510
// CreationClub::BundleChildrenRequest::BundleChildrenRequest   creationclubmenu.cpp:603
namespace f4m_140b5a520 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140b5a520 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140b5a520() throw() {}
};

struct MemberC_FUN_14256e890 { MemberC_FUN_14256e890() throw(); char data[8]; };

namespace CreationClub
{
    class CreationListRequest
    {
    public:
        CreationListRequest(uint32_t type, void* owner, void* extra) throw()
            : owner(owner), type(type), code(0x145), extra(extra) {}
        virtual ~CreationListRequest() throw() {}

        void* owner;
        uint32_t type;
        uint32_t code;
        void* extra;
        BSTArray_140b5a520<void*> items;    // 0x20
    };

    class BundleChildrenRequest : public CreationListRequest
    {
    public:
        BundleChildrenRequest(uint32_t type, void* owner, void* extra) throw();
        virtual ~BundleChildrenRequest() throw() {}

        MemberC_FUN_14256e890 c;
    };

}

CreationClub::BundleChildrenRequest::BundleChildrenRequest(uint32_t type, void* owner, void* extra) throw()
    : CreationListRequest(type, owner, extra)
{
}
}   // namespace f4m_140b5a520

// @f4 0x140b5a640
// CreationClub::DownloadCreationData::DownloadCreationData   creationclubmenu.cpp:298
namespace f4m_140b5a650 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _140b5a650_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _140b5a650_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _140b5a650_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _140b5a650_Obj(const _140b5a650_Obj& o);
};

_140b5a650_Obj::_140b5a650_Obj(const _140b5a650_Obj& o) {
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
}   // namespace f4m_140b5a650

// @f4 0x140b5a700
// CreationClub::DownloadedTextureData::DownloadedTextureData   creationclubmenu.cpp:382
namespace f4m_140b5a710 {
// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    void* pad00[3];
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        DownloadedTextureData();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };
}

// An empty texture slot, not used by anything.  src: PC_PDB_2019 0x140b5a710
CreationClub::DownloadedTextureData::DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0)
{
}
}   // namespace f4m_140b5a710

// @f4 0x140b5a730
// CreationClub::GetCreationRequest::GetCreationRequest   creationclubmenu.cpp:623
namespace f4m_140b5a740 {
extern void* DAT_142d1f520[]; // ??_7GetCreationRequest@CreationClub@@6B@

void BSPlatform_BSCreation_ctor(void* member); // constructor

// src: RTTI (CreationClub::GetCreationRequest)
struct GetCreationRequest_140b5a740
{
    GetCreationRequest_140b5a740* CreationClub_GetCreationRequest_ctor(uint32_t id, void* a, void* b); // constructor

    void**   vtable; // 0x00
    struct Request
    {
        void Init(uint32_t i, void* x, void* y)
        {
            a = x;
            id = i;
            tag = 0x145;
            b = y;
        }
        void*    a;   // 0x08
        uint32_t id;  // 0x10
        uint32_t tag; // 0x14
        void*    b;   // 0x18
    } request;
    void*    unk20;  // 0x20
    uint32_t unk28;  // 0x28
    uint8_t  unk2C[4];
    uint8_t  member[8]; // 0x30
};

GetCreationRequest_140b5a740* GetCreationRequest_140b5a740::CreationClub_GetCreationRequest_ctor(uint32_t i, void* x, void* y)
{
    request.Init(i, x, y);
    vtable = DAT_142d1f520;
    unk20 = NULL;
    unk28 = 0;
    BSPlatform_BSCreation_ctor(member);
    return this;
}
}   // namespace f4m_140b5a740

// @f4 0x140b5a870
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::~BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a880 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b5a880

// @f4 0x140b5a8b0
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::~BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a8c0 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadCreationDataPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b5a8c0

// @f4 0x140b5a8f0
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::~BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a900 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadImageRequestPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b5a900

// @f4 0x140b5a930
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::~BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a940 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_4(uint64_t *argument1)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b5a940

// @f4 0x140b5a9e0
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::~BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a9f0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_5(uint64_t *argument1)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b5a9f0

// @f4 0x140b5aa90
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::~BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5aaa0 {
extern void BSPlatform_BSCreation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_6(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPlatform_BSCreation_dtor(data);
                data += 0x108;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b5aaa0

// @f4 0x140b5ab00
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::~BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5ab10 {
extern void BSPlatform_BSLegalDocument_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_7(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b5ab10

// @f4 0x140b5aca0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Fun   functional:516
namespace f4m_140b5acb0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5acb0

// @f4 0x140b5acd0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPla   functional:516
namespace f4m_140b5ace0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ace0

// @f4 0x140b5ad00
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum    functional:516
namespace f4m_140b5ad10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ad10

// @f4 0x140b5ad30
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatform::BNetResult,unsigned __int   functional:516
namespace f4m_140b5ad40 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ad40

// @f4 0x140b5ad60
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,   functional:516
namespace f4m_140b5ad70 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ad70

// @f4 0x140b5ad90
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,st   functional:516
namespace f4m_140b5ada0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_6(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ada0

// @f4 0x140b5adc0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Ni   functional:516
namespace f4m_140b5add0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_7(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5add0

// @f4 0x140b5ae60
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>   functional:637
namespace f4m_140b5ae70 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5ae70

// @f4 0x140b5aeb0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)>::~function<void __cdecl(enum BSPlatform:   functional:637
namespace f4m_140b5aec0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5aec0

// @f4 0x140b5af00
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __   functional:637
namespace f4m_140b5af10 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_3();
};

void ObjectStub::std_function_dtor_3()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5af10

// @f4 0x140b5af50
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsign   functional:637
namespace f4m_140b5af60 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_4();
};

void ObjectStub::std_function_dtor_4()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5af60

// @f4 0x140b5afa0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation con   functional:637
namespace f4m_140b5afb0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_5();
};

void ObjectStub::std_function_dtor_5()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5afb0

// @f4 0x140b5aff0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)>   functional:637
namespace f4m_140b5b000 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_6();
};

void ObjectStub::std_function_dtor_6()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5b000

// @f4 0x140b5b040
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>   functional:637
namespace f4m_140b5b050 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_7();
};

void ObjectStub::std_function_dtor_7()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5b050

// @f4 0x140b5b090
// std::unique_ptr<char [0],std::default_delete<char [0]> >::~unique_ptr<char [0],std::default_delete<char [0]> >   memory:1555
namespace f4m_140b5b0a0 {

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5b0a0

// @f4 0x140b5b0e0
// BSPlatform::BNetImage::~BNetImage
namespace f4m_140b5b0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSPlatform_BNetImage_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140b5b0f0

// @f4 0x140b5b140
// BSPlatform::BSBNetAccountInfo::~BSBNetAccountInfo
namespace f4m_140b5b150 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (BSTArray.h)

struct OwnedBuffer_140b5b150
{
    ~OwnedBuffer_140b5b150() throw()
    {
        void* block = memory;
        if (block)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            memory = 0;
        }
    }

    void* memory;
};

struct Array_140b5b150
{
    ~Array_140b5b150() throw()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

class Container_140b5b150
{
public:
    ~Container_140b5b150();

    OwnedBuffer_140b5b150 first;       // 0x00
    void* unknown08;                   // 0x08
    OwnedBuffer_140b5b150 second;      // 0x10
    char pad18[0x10];
    Array_140b5b150 items;             // 0x28
};

Container_140b5b150::~Container_140b5b150()
{
}
}   // namespace f4m_140b5b150

// @f4 0x140b5b200
// BSPlatform::BSCreation::~BSCreation
namespace f4m_140b5b210 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Members released by their own functions.
struct UnkMemberA_140b5b210
{
    uint64_t unk00;                    // 00
    uint64_t unk08;                    // 08
    uint64_t unk10;                    // 10
    uint64_t unk18;                    // 18
};

struct UnkMemberB_140b5b210
{
    uint64_t unk00;                    // 00
    uint64_t unk08;                    // 08
    uint64_t unk10;                    // 10
};

// A heap block owned by its holder: freed and cleared when released.
struct UnkHeapBlock_140b5b210
{
    void* data;

    void Release()
    {
        void* block = data;
        if (block)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            data = 0;
        }
    }
};

void BSTArray_dtor_4(UnkMemberB_140b5b210* member);
void BSTArray_dtor_5(UnkMemberA_140b5b210* member);

// The object being torn down: its heap blocks and two members with their own release.
struct UnkOwner_140b5b210
{
    uint64_t unk00;                    // 00
    UnkHeapBlock_140b5b210 block08;    // 08
    uint64_t unk10;                    // 10
    UnkHeapBlock_140b5b210 block18;    // 18
    uint64_t unk20;                    // 20
    UnkHeapBlock_140b5b210 block28;    // 28
    uint64_t unk30;                    // 30
    UnkHeapBlock_140b5b210 block38;    // 38
    uint64_t unk40;                    // 40
    UnkHeapBlock_140b5b210 block48;    // 48
    uint64_t unk50;                    // 50
    uint64_t unk58;                    // 58
    UnkMemberA_140b5b210 member60;     // 60
    UnkMemberB_140b5b210 member80;     // 80
    UnkHeapBlock_140b5b210 block98;    // 98
    uint64_t unkA0;                    // A0
    uint64_t unkA8;                    // A8
    UnkHeapBlock_140b5b210 blockB0;    // B0
    uint64_t unkB8;                    // B8
    uint64_t unkC0;                    // C0
    UnkHeapBlock_140b5b210 blockC8;    // C8
};

void BSPlatform_BSCreation_dtor(UnkOwner_140b5b210* owner)
{
    owner->blockC8.Release();
    owner->blockB0.Release();
    owner->block98.Release();
    BSTArray_dtor_4(&owner->member80);
    BSTArray_dtor_5(&owner->member60);
    owner->block48.Release();
    owner->block38.Release();
    owner->block28.Release();
    owner->block18.Release();
    owner->block08.Release();
}
}   // namespace f4m_140b5b210

// @f4 0x140b5b430
// BSPlatform::BSLegalDocument::~BSLegalDocument
namespace f4m_140b5b440 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSPlatform_BSLegalDocument_dtor(char* arg0)
{
    int value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x38));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value2, false);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    }
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value11 != 0) {
        int value12 = DAT_1438cce00;
        if (value12 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value11, false);
        *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    }
    char* value17 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value17 != 0) {
        int value18 = DAT_1438cce00;
        if (value18 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value17, false);
        *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    }
}
}   // namespace f4m_140b5b440

// @f4 0x140b5b540
// BSPlatform::BSSearchParams::~BSSearchParams
namespace f4m_140b5b550 {
// The memory manager state and the allocator singleton used by the free path.
extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor_4(void* obj);
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* ptr, unsigned char aligned);
}

// Layout of the object released by this destructor.
struct ReleaseTarget {
    uint64_t unk00;
    uint64_t unk08;
    void* ptr10;
    uint64_t unk18;
    void* ptr20;
    uint64_t unk28;
    uint64_t sub30;
    uint64_t sub38;
};

void BSPlatform_BSSearchParams_dtor(ReleaseTarget* self)
{
    BSTArray_dtor_4(&self->sub30);

    void* second = self->ptr20;
    if (second) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, second, 0);
        self->ptr20 = 0;
    }

    void* first = self->ptr10;
    if (first) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, first, 0);
        self->ptr10 = 0;
    }
}
}   // namespace f4m_140b5b550

// @f4 0x140b5b5e0
// CreationClub::BundleChildrenRequest::~BundleChildrenRequest   creationclubmenu.cpp:604
namespace f4m_140b5b5f0 {
struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member38 k38;
};
extern void* DAT_142d1f500[];
void BSPlatform_BSCreation_dtor(void* apThis);
extern void* DAT_142d1f4f0[];
void BSTArray_dtor_6(void* apThis);
extern void* DAT_142d1f4e0[];

void CreationClub_BundleChildrenRequest_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d1f500;
	BSPlatform_BSCreation_dtor(&apThis->k38);
	apThis->pVtable = DAT_142d1f4f0;
	BSTArray_dtor_6(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b5f0

// @f4 0x140b5b620
// CreationClub::CategorySearchRequest::~CategorySearchRequest   creationclubmenu.cpp:613
namespace f4m_140b5b630 {
void BSTArray_dtor_6(void* member);
extern char DAT_142d1f4f0[];
extern char DAT_142d1f4e0[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d1f4f0, destroys the member at offset 0x20
// with BSTArray_dtor_6, then restores the base vtable DAT_142d1f4e0).
void CreationClub_CategorySearchRequest_dtor(void** object)
{
    object[0] = DAT_142d1f4f0;
    BSTArray_dtor_6(reinterpret_cast<char*>(object) + 0x20);
    object[0] = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b630

// @f4 0x140b5b660
// CreationClub::CreationListRequest::~CreationListRequest   creationclubmenu.cpp:595
namespace f4m_140b5b670 {
void BSTArray_dtor_6(void* member);
extern char DAT_142d1f4f0[];
extern char DAT_142d1f4e0[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d1f4f0, destroys the member at offset 0x20
// with BSTArray_dtor_6, then restores the base vtable DAT_142d1f4e0).
void CreationClub_CreationListRequest_dtor(void** object)
{
    object[0] = DAT_142d1f4f0;
    BSTArray_dtor_6(reinterpret_cast<char*>(object) + 0x20);
    object[0] = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b670

// @f4 0x140b5b690
// CreationClub::DownloadCreationData::~DownloadCreationData
namespace f4m_140b5b6a0 {
extern "C" void Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void CreationClub_DownloadCreationData_dtor(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_140b5b6a0

// @f4 0x140b5b6d0
// CreationClub::DownloadCreationRequest::~DownloadCreationRequest   creationclubmenu.cpp:698
namespace f4m_140b5b6e0 {
struct PoolState { int state; };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
struct Buffer {
    void* p;
    void Free() {
        void* q = p;
        if (q) {
            if (DAT_1438cce00.state != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(q, false);
            p = 0;
        }
    }
};
namespace CreationClub {
class AsyncModRequest {
public:
    virtual ~AsyncModRequest() {}
};
class DownloadCreationRequest {
public:
    virtual ~DownloadCreationRequest() {}
    char pad[0x18]; Buffer buffer;
    void CreationClub_DownloadCreationRequest_dtor();
};
}
using namespace CreationClub;
void DownloadCreationRequest::CreationClub_DownloadCreationRequest_dtor() {
    this->DownloadCreationRequest::~DownloadCreationRequest();
    buffer.Free();
    reinterpret_cast<AsyncModRequest*>(this)->AsyncModRequest::~AsyncModRequest();
}
}   // namespace f4m_140b5b6e0

// @f4 0x140b5b750
// CreationClub::DownloadImageRequest::~DownloadImageRequest   creationclubmenu.cpp:653
namespace f4m_140b5b760 {
extern uint8_t DAT_142d1f4e0[];
extern uint8_t DAT_142d1f540[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void CreationClub_DownloadImageRequest_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d1f540;
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
    *argument1 = (uint64_t)DAT_142d1f4e0;
    return;
  }
  *argument1 = (uint64_t)DAT_142d1f4e0;
  return;
}
}   // namespace f4m_140b5b760

// @f4 0x140b5b7e0
// CreationClub::GetCreationRequest::~GetCreationRequest   creationclubmenu.cpp:624
namespace f4m_140b5b7f0 {
struct Object;

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
	char pad28[0x8];
	Member30_Object k30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d1f520[];
extern void* DAT_142d1f4e0[];
void BSPlatform_BSCreation_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);

void CreationClub_GetCreationRequest_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d1f520;
	BSPlatform_BSCreation_dtor(&apThis->k30);
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u20 = 0;
	}
	apThis->pVtable = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b7f0

// @f4 0x140b5b8d0
// CreationClub::StringStringRequest::~StringStringRequest   creationclubmenu.cpp:662
namespace f4m_140b5b8e0 {
extern uint8_t DAT_142d1f4e0[];
extern uint8_t DAT_142d1f550[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void CreationClub_StringStringRequest_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d1f550;
  value1 = argument1[6];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[6] = 0;
  }
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
  }
  *argument1 = (uint64_t)DAT_142d1f4e0;
  return;
}
}   // namespace f4m_140b5b8e0

// @f4 0x140b5bbc0
// BSContainer::ArrayElementDeleter<CreationClub::AsyncModRequest>::operator()   bstarrayalg.h:114
namespace f4m_140b5bbd0 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b5bbd0

// @f4 0x140b5bbf0
// BSContainer::ArrayElementDeleter<CreationClub::DownloadCreationData>::operator()   bstarrayalg.h:114
namespace f4m_140b5bc00 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void Value_ObjectInterface_ObjectRelease(unsigned __int64, Arg1*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_ArrayElementDeleter_op_call_2(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	if (((unsigned char)(apArg1->u8 >> 6) & 1))
	{
	Value_ObjectInterface_ObjectRelease(apArg1->u0, apArg1, apArg1->u10);
	apArg1->u0 = 0;
	}
	apArg1->u8 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
	return 1;
}
}   // namespace f4m_140b5bc00

// @f4 0x140b5bc70
// std::default_delete<char [0]>::operator()   memory:1169
namespace f4m_140b5bc80 {

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_default_delete_op_call(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5bc80

// @f4 0x140b5bcb0
// CreationClub::CreationChanged_ConfirmResetCallback::operator()   creationclubmenu.cpp:710
namespace f4m_140b5bcc0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;

namespace LooksMenuUtils {
// LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset  // src: modding community (Buffout 4 PDB)
void LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset();
}

namespace CreationClub {
// Answers the question asked when the loaded content changed.  src: modding community (Buffout 4 PDB)
struct CreationChanged_ConfirmResetCallback {
    // CreationClub::CreationChanged_ConfirmResetCallback::operator()  // src: modding community (Buffout 4 PDB)
    void CreationClub_CreationChanged_ConfirmResetCallback_op_call(char choice);
};

// The first button closes the manager and resets the looks menu; the other keeps it open.
void CreationChanged_ConfirmResetCallback::CreationClub_CreationChanged_ConfirmResetCallback_op_call(char choice)
{
    if (choice == 0) {
        CreationClub_ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
        LooksMenuUtils::LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset();
    } else {
        CreationClub_ManagerObj.Invoke("onDontCloseManager", 0, 0, 0);
    }
}
}
}   // namespace f4m_140b5bcc0

// @f4 0x140b5bd40
// CreationClub::DownloadedTextureData::`vector deleting destructor'
namespace f4m_140b5bd50 {
// CreationClub_DownloadedTextureData_vector_deleting_destructor: destroys one object or a counted run of objects, then releases the
// storage through the global manager.  // src: reasoned name
void BSScaleformExternalTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

void* CreationClub_DownloadedTextureData_vector_deleting_destructor(void* ptr, uint32_t flags)
{
    char* objects = static_cast<char*>(ptr);
    if (flags & 2) {
        int count = *reinterpret_cast<int*>(objects - 8);
        char* end = objects + static_cast<int64_t>(count) * 40;
        char* base = objects - 8;
        while (--count >= 0) {
            end -= 40;
            BSScaleformExternalTexture_dtor(end);
        }
        if (flags & 1) {
            if (DAT_1438cce00.owningThread != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, base, false);
        }
        return base;
    }
    BSScaleformExternalTexture_dtor(objects);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, objects, false);
    }
    return objects;
}
}   // namespace f4m_140b5bd50

// @f4 0x140b5be20
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scala
namespace f4m_140b5be30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fe88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d1fe88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5be30

// @f4 0x140b5be70
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140b5be80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff48[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d1ff48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5be80

// @f4 0x140b5bec0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destruc
namespace f4m_140b5bed0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d1ffc8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140b5bed0 {
    const void* const* vftable;

    EventSink140b5bed0* std_Func_base_scalar_deleting_destructor_3(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140b5bed0* EventSink140b5bed0::std_Func_base_scalar_deleting_destructor_3(uint32_t flags)
{
    vftable = DAT_142d1ffc8;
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
}   // namespace f4m_140b5bed0

// @f4 0x140b5bf10
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140b5bf20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142d1ff88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5bf20

// @f4 0x140b5bf60
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140b5bf70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fec8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_142d1fec8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5bf70

// @f4 0x140b5bfb0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140b5bfc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20008[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142d20008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5bfc0

// @f4 0x140b5c000
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140b5c010 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff08[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    *self = DAT_142d1ff08;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c010

// @f4 0x140b5c050
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std
namespace f4m_140b5c060 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d1ff08[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140b5c060 {
    const void* const* vftable;

    EventSink140b5c060* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140b5c060* EventSink140b5c060::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142d1ff08;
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
}   // namespace f4m_140b5c060

// @f4 0x140b5c0a0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>,std::allo
namespace f4m_140b5c0b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fe88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d1fe88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c0b0

// @f4 0x140b5c0f0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_class<
namespace f4m_140b5c100 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff48[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142d1ff48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c100

// @f4 0x140b5c140
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_c
namespace f4m_140b5c150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ffc8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142d1ffc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c150

// @f4 0x140b5c190
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult
namespace f4m_140b5c1a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;
}

typedef std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&> CallbackBase_140b5c1a0;

// A stored callback for a creation request result.
struct Callback_140b5c1a0 : CallbackBase_140b5c1a0
{
    Callback_140b5c1a0* std_Func_impl_scalar_deleting_destructor_5(uint32_t flags);
};

// Deleting destructor: runs the base destructor and frees the callback when bit 0 is set.
Callback_140b5c1a0* Callback_140b5c1a0::std_Func_impl_scalar_deleting_destructor_5(uint32_t flags)
{
    this->CallbackBase_140b5c1a0::~CallbackBase_140b5c1a0();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140b5c1a0

// @f4 0x140b5c1e0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::
namespace f4m_140b5c1f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fec8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142d1fec8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c1f0

// @f4 0x140b5c230
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,
namespace f4m_140b5c240 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20008[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    *self = DAT_142d20008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c240

// @f4 0x140b5c280
// CreationClub::AsyncModRequest::`scalar deleting destructor'
namespace f4m_140b5c290 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@CreationClub@@)
namespace CreationClub {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of CreationClub::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::AsyncModRequest* object, unsigned int flags)
{
    object->CreationClub::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c290

// @f4 0x140b5c2d0
// BSPlatform::BNetImage::`scalar deleting destructor'
namespace f4m_140b5c2e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140151790 {
    void* head;
};

extern "C" Cls_140151790* BSPlatform_BNetImage_scalar_deleting_destructor(Cls_140151790* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b5c2e0

// @f4 0x140b5c370
// BSPlatform::BSCreation::`scalar deleting destructor'
namespace f4m_140b5c380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSPlatform_BSCreation_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSPlatform_BSCreation_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSCreation_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b5c380

// @f4 0x140b5c3d0
// BSPlatform::BSLegalDocument::`scalar deleting destructor'
namespace f4m_140b5c3e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSPlatform_BSLegalDocument_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSPlatform_BSLegalDocument_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSLegalDocument_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b5c3e0

// @f4 0x140b5c430
// CreationClub::BundleChildrenRequest::`scalar deleting destructor'
namespace f4m_140b5c440 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member38 k38;
};
extern void* DAT_142d1f500[];
void BSPlatform_BSCreation_dtor(void* apThis);
extern void* DAT_142d1f4f0[];
void BSTArray_dtor_6(void* apThis);
extern void* DAT_142d1f4e0[];

Object* CreationClub_BundleChildrenRequest_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d1f500;
	BSPlatform_BSCreation_dtor(&apThis->k38);
	apThis->pVtable = DAT_142d1f4f0;
	BSTArray_dtor_6(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b5c440

// @f4 0x140b5c4c0
// CreationClub::CategorySearchRequest::`scalar deleting destructor'
namespace f4m_140b5c4d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142d1f4f0[];
void BSTArray_dtor_6(void* apThis);
extern void* DAT_142d1f4e0[];

Object* CreationClub_CategorySearchRequest_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d1f4f0;
	BSTArray_dtor_6(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b5c4d0

// @f4 0x140b5c530
// CreationClub::CreationChanged_ConfirmResetCallback::`scalar deleting destructor'
namespace f4m_140b5c540 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUCreationChanged_ConfirmResetCallback@CreationClub@@)
namespace CreationClub {
    struct CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~CreationChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of CreationClub::CreationChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::CreationChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->CreationClub::CreationChanged_ConfirmResetCallback::~CreationChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c540

// @f4 0x140b5c580
// CreationClubMenu::`scalar deleting destructor'
namespace f4m_140b5c590 {
extern "C" void CreationClubMenu_dtor(void *obj);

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
    void *CreationClubMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::CreationClubMenu_scalar_deleting_destructor(unsigned int flag)
{
    CreationClubMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b5c590

// @f4 0x140b5c5c0
// CreationClub::CreationListRequest::`scalar deleting destructor'
namespace f4m_140b5c5d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142d1f4f0[];
void BSTArray_dtor_6(void* apThis);
extern void* DAT_142d1f4e0[];

Object* CreationClub_CreationListRequest_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d1f4f0;
	BSTArray_dtor_6(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b5c5d0

// @f4 0x140b5c630
// CreationClub::DownloadCreationData::`scalar deleting destructor'
namespace f4m_140b5c640 {
// src: PC_PDB_2019 0x140b5c640
// Game/Interface/Menus/CreationClubMenu.cpp: CreationClub::DownloadCreationData::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* DataAux;
};
}
}

namespace CreationClub
{
struct DownloadCreationData
{
    Scaleform::GFx::Value Creation;
};
}

void* CreationClub_DownloadCreationData_scalar_deleting_destructor(CreationClub::DownloadCreationData* pData, unsigned int uiFlags)
{
    pData->~DownloadCreationData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pData, false);
    return pData;
}
}   // namespace f4m_140b5c640

// @f4 0x140b5c6b0
// CreationClub::DownloadCreationRequest::`scalar deleting destructor'
namespace f4m_140b5c6c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct DownloadCreationRequest;
}

void CreationClub_DownloadCreationRequest_dtor(CreationClub::DownloadCreationRequest* object);  // CreationClub::DownloadCreationRequest's destructor

// src: RTTI (slot 0 of CreationClub::DownloadCreationRequest's vtable, .?AUDownloadCreationRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::DownloadCreationRequest* object, unsigned int flags)
{
    CreationClub_DownloadCreationRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c6c0

// @f4 0x140b5c710
// CreationClub::DownloadImageRequest::`scalar deleting destructor'
namespace f4m_140b5c720 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct DownloadImageRequest;
}

void CreationClub_DownloadImageRequest_dtor(CreationClub::DownloadImageRequest* object);  // CreationClub::DownloadImageRequest's destructor

// src: RTTI (slot 0 of CreationClub::DownloadImageRequest's vtable, .?AUDownloadImageRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::DownloadImageRequest* object, unsigned int flags)
{
    CreationClub_DownloadImageRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c720

// @f4 0x140b5c770
// CreationClub::GetCreationRequest::`scalar deleting destructor'
namespace f4m_140b5c780 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct GetCreationRequest;
}

void CreationClub_GetCreationRequest_dtor(CreationClub::GetCreationRequest* object);  // CreationClub::GetCreationRequest's destructor

// src: RTTI (slot 0 of CreationClub::GetCreationRequest's vtable, .?AUGetCreationRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::GetCreationRequest* object, unsigned int flags)
{
    CreationClub_GetCreationRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c780

// @f4 0x140b5c7d0
// CreationClub::GetIntRequest::`scalar deleting destructor'
namespace f4m_140b5c7e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@CreationClub@@)
namespace CreationClub {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (.?AUGetIntRequest@CreationClub@@)
namespace CreationClub {
    struct GetIntRequest : public CreationClub::AsyncModRequest {
    public:
        virtual ~GetIntRequest() {}
    };
}

// src: RTTI (slot 0 of CreationClub::GetIntRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::GetIntRequest* object, unsigned int flags)
{
    object->CreationClub::GetIntRequest::~GetIntRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c7e0

// @f4 0x140b5c820
// CreationClub::SavedGFxValueRequest::`scalar deleting destructor'
namespace f4m_140b5c830 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d1f560[];
extern const void* const DAT_142d1f4e0[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace CreationClub
{
struct AsyncModRequest
{
    const void* const* requestVtable;
    unsigned char requestState[24];
};

struct SavedGFxValueRequest : AsyncModRequest
{
    Scaleform::GFx::Value _Value;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b5c830 (SavedGFxValueRequest scalar deleting destructor)
void* CreationClub::SavedGFxValueRequest::Destroy(unsigned int flags)
{
    requestVtable = DAT_142d1f560;
    _Value.Reset();
    requestVtable = DAT_142d1f4e0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b5c830

// @f4 0x140b5c8c0
// CreationClub::StringStringRequest::`scalar deleting destructor'
namespace f4m_140b5c8d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct StringStringRequest;
}

void CreationClub_StringStringRequest_dtor(CreationClub::StringStringRequest* object);  // CreationClub::StringStringRequest's destructor

// src: RTTI (slot 0 of CreationClub::StringStringRequest's vtable, .?AUStringStringRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::StringStringRequest* object, unsigned int flags)
{
    CreationClub_StringStringRequest_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c8d0

// @f4 0x140b5c920
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b5c930 {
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
}   // namespace f4m_140b5c930

// @f4 0x140b5c980
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140b5c990 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_2(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140b5c990

// @f4 0x140b5c9e0
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b5c9f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b5c9f0

// @f4 0x140b5cad0
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b5cae0 {
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c4a948[];
extern const unsigned char DAT_142c4bb83[];

extern void BSStringT_Set(void* destination, const char* source, int count);

// A platform network image: URL string plus decoded byte count.
struct BNetImage  // src: PDB 1.10.155
{
    char* sImageURL;           // 0x00
    uint32_t sImageURLLength;  // 0x08
    uint32_t pad0c;
    uint64_t uiImageSize;      // 0x10
};

struct BNetImageArray  // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation functor for the heap-backed array.
struct HeapAllocatorFunctor  // src: PDB 1.10.155
{
    const unsigned char* vftable;
    BNetImageArray* allocator;

    HeapAllocatorFunctor(BNetImageArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_4(BNetImageArray* aArray, const BNetImage* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x18);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFF)
    {
        BNetImage* slot = static_cast<BNetImage*>(aArray->allocator.data) + index;
        if (slot != nullptr)
        {
            slot->sImageURL = nullptr;
            slot->sImageURLLength = 0;
            const char* url = reinterpret_cast<const char*>(DAT_142c4bb83);
            if (aValue->sImageURL != nullptr)
                url = aValue->sImageURL;
            BSStringT_Set(slot, url, 0);
            slot->uiImageSize = aValue->uiImageSize;
        }
    }
    return index;
}
}   // namespace f4m_140b5cae0

// @f4 0x140b5cb70
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b5cb80 {
// src: modding community (BSTArray of 0x108-byte elements)
class BSTArray_140b5cb80 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_Add_5(const void* source);
    void     BSTArray_ConstructItems(uint32_t index, uint32_t count, const void* source); // constructs elements
};

// Adds one element built from the source; returns its index (0xFFFFFFFF on failure).
uint32_t BSTArray_140b5cb80::BSTArray_Add_5(const void* source)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x108);
    if (index != 0xFFFFFFFF)
        BSTArray_ConstructItems(index, 1, source);
    return index;
}
}   // namespace f4m_140b5cb80

// @f4 0x140b5cbe0
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b5cbf0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BSPlatform_BSLegalDocument_ctor(void* a_elem, const void* a_src);

struct Functor_140b5cbf0 {
    void* vftable;
    void* m_allocator;
};

struct Array_140b5cbf0 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_Add_6(Array_140b5cbf0* a_this, const void* a_src) {
    Functor_140b5cbf0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x40);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) << 6);
        if (elem) {
            BSPlatform_BSLegalDocument_ctor(elem, a_src);
        }
    }
    return idx;
}
}   // namespace f4m_140b5cbf0

// @f4 0x140b5cc60
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5cc70 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace f4m_140b5cc70

// @f4 0x140b5cca0
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5ccb0 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadCreationDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace f4m_140b5ccb0

// @f4 0x140b5cce0
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5ccf0 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadImageRequest*));
}
}   // namespace f4m_140b5ccf0

// @f4 0x140b5cd20
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5cd30 {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSTArrayHeapAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStringTChar1DynamicMemoryManagementPolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace f4m_140b5cd30

// @f4 0x140b5cd60
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5cd70 {
struct BSPlatform_BNetImage;  // BSPlatform::BNetImage

// BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>
struct BSPlatform_BNetImageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BNetImageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSPlatform::BNetImage) */);
}
}   // namespace f4m_140b5cd70

// @f4 0x140b5cda0
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5cdb0 {
struct BSPlatform_BSCreation;  // BSPlatform::BSCreation

// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>
struct BSPlatform_BSCreationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSCreationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 264  /* sizeof(BSPlatform::BSCreation) */);
}
}   // namespace f4m_140b5cdb0

// @f4 0x140b5cde0
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5cdf0 {
struct BSPlatform_BSLegalDocument;  // BSPlatform::BSLegalDocument

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSLegalDocumentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSPlatform::BSLegalDocument) */);
}
}   // namespace f4m_140b5cdf0

// @f4 0x140b5ce20
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5ce30 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_AsyncModRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce30

// @f4 0x140b5ce50
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5ce60 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadCreationDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce60

// @f4 0x140b5ce80
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5ce90 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadImageRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce90

// @f4 0x140b5ceb0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5cec0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(uint64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b5cec0

// @f4 0x140b5cf50
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5cf60 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_2(uint64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b5cf60

// @f4 0x140b5cff0
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5d000 {
// BSPlatform::BSCreation (264 bytes)
struct BSPlatform_BSCreation {
    // BSPlatform::BSCreation::~BSCreation  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSCreation_dtor();

    uint8_t bytes[264];
};

// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>
struct BSPlatform_BSCreationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSPlatform_BSCreationArray::Clear(bool freeMemory)
{
    if (data) {
        BSPlatform_BSCreation* items = static_cast<BSPlatform_BSCreation*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].BSPlatform_BSCreation_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5d000

// @f4 0x140b5d060
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5d070 {
extern "C" void BSPlatform_BSLegalDocument_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_3(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPlatform_BSLegalDocument_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140b5d070

// @f4 0x140b5d0e0
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140b5d0f0 {
struct Item_140b5d0f0;

void BSPlatform_BSCreation_ctor(Item_140b5d0f0* item); // constructor

struct Item_140b5d0f0
{
    uint64_t unk000[0x21]; // 0x108 bytes; layout not known yet
};

struct Array_140b5d0f0
{
    void BSTArray_ConstructDefaultItems(uint32_t index, uint32_t count);

    Item_140b5d0f0* items; // 0x00
};

// Constructs count items in place, starting at index.
void Array_140b5d0f0::BSTArray_ConstructDefaultItems(uint32_t index, uint32_t count)
{
    Item_140b5d0f0* item = &items[index];
    for (uint32_t i = 0; i < count; ++i, ++item)
    {
        if (item)
        {
            BSPlatform_BSCreation_ctor(item);
        }
    }
}
}   // namespace f4m_140b5d0f0

// @f4 0x140b5d130
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140b5d140 {
// BSPlatform::BSLegalDocument (64 bytes)
struct BSPlatform_BSLegalDocument {
    // BSPlatform::BSLegalDocument::BSLegalDocument  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSLegalDocument_ctor_2();

    uint8_t bytes[64];
};

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPlatform_BSLegalDocumentArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSLegalDocument* item = &static_cast<BSPlatform_BSLegalDocument*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSPlatform_BSLegalDocument_ctor_2();
        }
        ++item;
    }
}
}   // namespace f4m_140b5d140

// @f4 0x140b5d200
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d210 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140b5d210

// @f4 0x140b5d210
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d220 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140b5d220

// @f4 0x140b5d220
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d230 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140b5d230

// @f4 0x140b5d230
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d240 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Slot_140b5d240
{
    void Release() throw()
    {
        void* p = memory;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
            memory = 0;
        }
    }
    void* memory;
    void* extra;
};

struct SlotArray_140b5d240
{
    Slot_140b5d240* slots;

    void BSTArray_DestructItems_4(uint32_t first, uint32_t count);
};

void SlotArray_140b5d240::BSTArray_DestructItems_4(uint32_t first, uint32_t count)
{
    Slot_140b5d240* e = &slots[first];
    for (uint32_t i = 0; i < count; ++i)
        e[i].Release();
}
}   // namespace f4m_140b5d240

// @f4 0x140b5d2b0
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d2c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

template<class Char, int MaxLength> class DynamicMemoryManagementPol {};
template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(buffer, false);
            pString = 0;
        }
    }
};

namespace BSPlatform {
class BNetImage {
    BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
    unsigned __int64 uiImageSize;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140b5d2c0
void BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    BSPlatform::BNetImage* next = static_cast<BSPlatform::BNetImage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BNetImage();
}
}   // namespace f4m_140b5d2c0

// @f4 0x140b5d340
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d350 {
namespace BSPlatform { class BSCreation; }
extern void BSPlatform_BSCreation_dtor(BSPlatform::BSCreation* creation);

namespace BSPlatform {
class BSCreation {
    unsigned char creationData[264];
public:
    ~BSCreation() { BSPlatform_BSCreation_dtor(this); }
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140b5d350
void BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSPlatform::BSCreation Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_140b5d350

// @f4 0x140b5d380
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d390 {
// BSPlatform::BSLegalDocument (64 bytes)
struct BSPlatform_BSLegalDocument {
    // BSPlatform::BSLegalDocument::~BSLegalDocument  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSLegalDocument_dtor();

    uint8_t bytes[64];
};

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSLegalDocumentArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSLegalDocument* item = &static_cast<BSPlatform_BSLegalDocument*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPlatform_BSLegalDocument_dtor();
        ++item;
    }
}
}   // namespace f4m_140b5d390

// @f4 0x140b5d500
// CreationClub::DownloadedTextureData::GetBestDataToUse   creationclubmenu.cpp:439
namespace f4m_140b5d510 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class ModManager {
public:
    class DownloadedTextureData {
    public:
        enum USAGE : uint32_t {
            USAGE_0,
            USAGE_1,
            USAGE_2,
            USAGE_3,
        };

        static DownloadedTextureData* GetBestDataToUse_140b5d510(DownloadedTextureData* apData1, DownloadedTextureData* apData2);

        void* _SFTexture[3];   // +0x00
        USAGE _Usage;          // +0x18
        uint32_t _UserCount;   // +0x1C
        uint32_t _CurrAge;     // +0x20
    };
};

// Picks which of two downloaded textures to keep using: by usage first, then the one with fewer users, then the
// younger one.
ModManager::DownloadedTextureData* ModManager::DownloadedTextureData::GetBestDataToUse_140b5d510(DownloadedTextureData* apData1,
                                                                                         DownloadedTextureData* apData2)
// src: PC_PDB_2019 0x140b5d510
{
    DownloadedTextureData* result = 0;
    if (apData1) {
        if (apData2) {
            if (apData1->_Usage <= USAGE_1 && apData2->_Usage < USAGE_2) {
                return 0;
            }
            if (apData2->_Usage == USAGE_0 && apData1->_Usage != USAGE_0) {
                result = apData1;
            } else if (apData1->_Usage == USAGE_0 && apData2->_Usage != USAGE_0) {
                result = apData2;
            }
            if (apData2->_Usage == USAGE_1 && apData1->_Usage != USAGE_1) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_1 && apData2->_Usage != USAGE_1) {
                return apData2;
            }
            if (apData1->_Usage == USAGE_3 && apData2->_Usage == USAGE_2) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_2 && apData2->_Usage == USAGE_3) {
                return apData2;
            }
            if (!result) {
                if (apData1->_UserCount < apData2->_UserCount) {
                    return apData1;
                }
                if (apData2->_UserCount < apData1->_UserCount) {
                    return apData2;
                }
                if (apData1->_CurrAge < apData2->_CurrAge) {
                    return apData1;
                }
                result = apData2->_CurrAge < apData1->_CurrAge ? apData2 : apData1;
            }
        } else {
            result = apData1;
        }
    } else if (apData2) {
        return apData2;
    }
    return result;
}
}   // namespace f4m_140b5d510

// @f4 0x140b5d5b0
// CreationClubMenu::GetColorType   creationclubmenu.h:44
namespace f4m_140b5d5c0 {
// Returns the fixed count three.
int CreationClubMenu_GetColorType()
{
    return 3;
}
}   // namespace f4m_140b5d5c0

// @f4 0x140b5d5c0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140b5d5d0 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140b5d5d0

// @f4 0x140b5d5d0
// CreationClub::DownloadedTextureData::GetUsage   creationclubmenu.cpp:420
namespace f4m_140b5d5e0 {
// Reads the word at offset 0x18 of the object.
// src: reasoned name from the field offset it reads
int CreationClub_DownloadedTextureData_GetUsage(int* object)
{
    return object[6];
}
}   // namespace f4m_140b5d5e0

// @f4 0x140b5d5e0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140b5d5f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140b5d5f0

// @f4 0x140b5d620
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140b5d630 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_140b5d630

// @f4 0x140b5d6b0
// CreationClub::DownloadedTextureData::IsTextureNameMatch   creationclubmenu.cpp:477
namespace f4m_140b5d6c0 {
extern "C" char* BSScaleformExternalTexture_GetTextureName(void* self);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" bool CreationClub_DownloadedTextureData_IsTextureNameMatch(void* self, const char* other)
{
    char* a = BSScaleformExternalTexture_GetTextureName(self);
    if (a != nullptr && *a != '\0') {
        char* b = BSScaleformExternalTexture_GetTextureName(self);
        if (_stricmp(b, other) == 0) {
            return true;
        }
    }
    char* c = BSScaleformExternalTexture_GetTextureName(self);
    if (c == nullptr || *c == '\0') {
        if (other == nullptr || *other == '\0') {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140b5d6c0

// @f4 0x140b5d720
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b5d730 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_AsyncModRequestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace f4m_140b5d730

// @f4 0x140b5d750
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b5d760 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_DownloadCreationDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace f4m_140b5d760

// @f4 0x140b5d9e0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140b5d9f0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140b5d9f0

// @f4 0x140b5da40
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140b5da50 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140b5da50

// @f4 0x140b5daa0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140b5dab0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140b5dab0

// @f4 0x140b5db60
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::RemoveFirst   bstarray.h:588
namespace f4m_140b5db70 {
void BSTArrayBase_MoveItems(char*, char*, uint32_t, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_RemoveFirst(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    if (value1 == 1) {
        char* value5 = *reinterpret_cast<char**>(arg0);
        if (value5 != 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
            return;
        }
        return;
    }
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint32_t value3 = value1 - 1;
    BSTArrayBase_MoveItems((arg0 + 0x10), value2, 0, 1, value3, 0x8);
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) -= 1;
}
}   // namespace f4m_140b5db70

// @f4 0x140b5dbb0
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140b5dbc0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 264);
}
}   // namespace f4m_140b5dbc0

// @f4 0x140b5dbf0
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140b5dc00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 64);
}
}   // namespace f4m_140b5dc00

// @f4 0x140b5dc80
// Scaleform::GFx::Value::SetNull   gfx_player.h:945
namespace f4m_140b5dc90 {
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void GFx_Value_SetNull(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value1 >> 6)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        Value_ObjectInterface_ObjectRelease(value3, arg1, value2);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 1;
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 1;
    return;
}
}   // namespace f4m_140b5dc90

// @f4 0x140b5dce0
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140b5dcf0 {
// src: PC_PDB_2019 0x140b5dcf0
// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::SetSize

namespace BSPlatform
{
    class BSCreation
    {
    public:
        ~BSCreation();

        uint8_t data[0x108];
    };
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, unsigned int auiNewCount, unsigned int auiCopyCount,
                  unsigned int auiGapIndex, unsigned int auiGapSize, unsigned int auiItemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);

};

template <>
bool BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        BSPlatform::BSCreation* items = static_cast<BSPlatform::BSCreation*>(data);
        if (items)
        {
            if (size)
            {
                size_t count = size;
                do
                {
                    items->~BSCreation();
                    ++items;
                } while (--count);
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BSCreation));
        else
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSCreation));
        if (bResult)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140b5dcf0

// @f4 0x140b5ddd0
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140b5dde0 {
namespace BSPlatform
{
	// The element type named by the PDB declaration of SetSize. Its 64-byte size is inferred from the
	// element size this function uses; its fields are not known, so it is left opaque.
	class BSLegalDocument {
	public:
		~BSLegalDocument();

	private:
		unsigned char pData[64];
	};
}

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140b5dde0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> BSLegalDocumentArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140b5dde0
template <>
bool BSLegalDocumentArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPlatform::BSLegalDocument* pItems = static_cast<BSPlatform::BSLegalDocument*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSLegalDocument();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BSLegalDocument));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSLegalDocument));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_140b5dde0

// @f4 0x140b5dec0
// CreationClub::DownloadedTextureData::SetTexture   creationclubmenu.cpp:430
namespace f4m_140b5ded0 {
void BSScaleformExternalTexture_SetTexture(void*);
void BSScaleformExternalTexture_QGamebryoTexture(void*);

void CreationClub_DownloadedTextureData_SetTexture(void* apArg1)
{
    BSScaleformExternalTexture_SetTexture(apArg1);
    BSScaleformExternalTexture_QGamebryoTexture(apArg1);
}
}   // namespace f4m_140b5ded0

// @f4 0x140b5df10
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std   functional:239
namespace f4m_140b5df20 {
// The one-time setup guard and the engine's scrap-heap manager.  src: modding community
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Game allocator: manager pointer, byte count, alignment, aligned flag.
extern "C" void* MemoryManager_Allocate(void* mgr, uint32_t bytes, uint32_t align, uint32_t aligned);
// Local-static initializer: manager pointer and guard word.
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

// vtable of this std::_Func_impl specialization (callable void(BNetResult, uint64_t)).  src: RTTI/vtable
extern void* DAT_142d200d8;

// Clone the stored callable into dest, or into a fresh block when dest is null.
// Virtual slot 0 of std::_Func_impl for the BNetResult/uint64_t callable.  src: RTTI
void* std_Func_impl_Copy(void* self, void* dest)
{
    if (!dest) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        dest = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
        if (!dest)
            std::_Xbad_alloc();
    }
    void** out = (void**)dest;
    out[0] = &DAT_142d200d8;
    out[1] = ((void**)self)[1];
    return dest;
}
}   // namespace f4m_140b5df20

// @f4 0x140b5df80
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>,std::allo   functional:239
namespace f4m_140b5df90 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20058;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_2(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20058;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5df90

// @f4 0x140b5dff0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_class<   functional:239
namespace f4m_140b5e000 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20118;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_3(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20118;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e000

// @f4 0x140b5e060
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_c   functional:239
namespace f4m_140b5e070 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20198;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_4(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20198;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e070

// @f4 0x140b5e0d0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult   functional:239
namespace f4m_140b5e0e0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20158;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_5(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20158;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e0e0

// @f4 0x140b5e140
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::   functional:239
namespace f4m_140b5e150 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20098;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_6(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20098;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e150

// @f4 0x140b5e1b0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,   functional:239
namespace f4m_140b5e1c0 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct FUN_140b5e1c0_Callable {
    void** vtable;
    void* function;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern void* DAT_142d201d8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Clones the callable into the given storage (allocating it when none is supplied) and returns the copy.
FUN_140b5e1c0_Callable* std_Func_impl_Copy_7(FUN_140b5e1c0_Callable* source, FUN_140b5e1c0_Callable* destination)
{
    if (!destination) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        destination = (FUN_140b5e1c0_Callable*)MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
        if (!destination) {
            std::_Xbad_alloc();
        }
    }
    destination->vtable = DAT_142d201d8;
    destination->function = source->function;
    return destination;
}
}   // namespace f4m_140b5e1c0

// @f4 0x140b5e220
// std::unique_ptr<char [0],std::default_delete<char [0]> >::_Delete   memory:1614
namespace f4m_140b5e230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_Delete(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5e230

// @f4 0x140b5e260
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std   functional:239
namespace f4m_140b5e270 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetResultCallbackFuncImpl
{
    virtual BNetResultCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetResultCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetResultCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetResultCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e270

// @f4 0x140b5e2c0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>,std::allo   functional:239
namespace f4m_140b5e2d0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetStringArrayCallbackFuncImpl
{
    virtual BNetStringArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetStringArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* strings) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetStringArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetStringArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e2d0

// @f4 0x140b5e320
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_class<   functional:239
namespace f4m_140b5e330 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetCreationArrayCallbackFuncImpl
{
    virtual BNetCreationArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetCreationArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* creations) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetCreationArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetCreationArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e330

// @f4 0x140b5e380
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_c   functional:239
namespace f4m_140b5e390 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetLegalDocumentArrayCallbackFuncImpl
{
    virtual BNetLegalDocumentArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetLegalDocumentArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* documents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetLegalDocumentArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetLegalDocumentArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e390

// @f4 0x140b5e3e0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult   functional:239
namespace f4m_140b5e3f0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetCreationCallbackFuncImpl
{
    virtual BNetCreationCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetCreationCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* creation) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetCreationCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetCreationCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e3f0

// @f4 0x140b5e440
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::   functional:239
namespace f4m_140b5e450 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, int)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, int)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetIntCallbackFuncImpl
{
    virtual BNetIntCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetIntCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, int value) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetIntCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetIntCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e450

// @f4 0x140b5e4a0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,   functional:239
namespace f4m_140b5e4b0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const char*)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct BNetStringCallbackFuncImpl
{
    virtual BNetStringCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetStringCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetStringCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetStringCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e4b0

// @f4 0x140b5e500
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std   functional:239
namespace f4m_140b5e510 {
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct FUN_140b5e510_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object); // 0x08

    void* std_Func_impl_Do_call(const uint32_t* id, void* const* object) const;
};

void* FUN_140b5e510_Callback::std_Func_impl_Do_call(const uint32_t* id, void* const* object) const
{
    return function(*id, *object);
}
}   // namespace f4m_140b5e510

// @f4 0x140b5e510
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>,std::allo   functional:239
namespace f4m_140b5e520 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void std_Func_impl_Do_call_2(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e520

// @f4 0x140b5e530
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_class<   functional:239
namespace f4m_140b5e540 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void std_Func_impl_Do_call_3(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e540

// @f4 0x140b5e550
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_c   functional:239
namespace f4m_140b5e560 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void std_Func_impl_Do_call_4(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e560

// @f4 0x140b5e570
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult   functional:239
namespace f4m_140b5e580 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void std_Func_impl_Do_call_5(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e580

// @f4 0x140b5e590
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::   functional:239
namespace f4m_140b5e5a0 {
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct FUN_140b5e5a0_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object, uint32_t value); // 0x08

    void* std_Func_impl_Do_call_6(const uint32_t* id, void* const* object, const uint32_t* value) const;
};

void* FUN_140b5e5a0_Callback::std_Func_impl_Do_call_6(const uint32_t* id, void* const* object, const uint32_t* value) const
{
    return function(*id, *object, *value);
}
}   // namespace f4m_140b5e5a0

// @f4 0x140b5e5b0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,   functional:239
namespace f4m_140b5e5c0 {
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct FUN_140b5e5c0_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object, void* value); // 0x08

    void* std_Func_impl_Do_call_7(const uint32_t* id, void* const* object, void* const* value) const;
};

void* FUN_140b5e5c0_Callback::std_Func_impl_Do_call_7(const uint32_t* id, void* const* object, void* const* value) const
{
    return function(*id, *object, *value);
}
}   // namespace f4m_140b5e5c0

// @f4 0x140b5e5d0
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>::_Get   xrefwrap:321
namespace f4m_140b5e5e0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* std_Callable_base_Get(void* object)
{
    return object;
}
}   // namespace f4m_140b5e5e0

// @f4 0x140b5e5e0
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>::_Get   xrefwrap:321
namespace f4m_140b5e5f0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* std_Callable_base_Get_2(void* object)
{
    return object;
}
}   // namespace f4m_140b5e5f0

// @f4 0x140b5e5f0
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>::_Get   xrefwrap:321
namespace f4m_140b5e600 {
// Returns the object pointer it is given.
void* std_Callable_base_Get_3(void* object)
{
    return object;
}
}   // namespace f4m_140b5e600

// @f4 0x140b5e600
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>::_Get   xrefwrap:321
namespace f4m_140b5e610 {
// Returns the object it was handed unchanged.
void* std_Callable_base_Get_4(void* object)
{
    return object;
}
}   // namespace f4m_140b5e610

// @f4 0x140b5e610
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>::_Get   xrefwrap:321
namespace f4m_140b5e620 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b5e620;

UnkObject_140b5e620* std_Callable_base_Get_5(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5e620

// @f4 0x140b5e620
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>::_Get   xrefwrap:321
namespace f4m_140b5e630 {
struct UnkObject_140b5e620;

// Returns the object it was called on.
UnkObject_140b5e620* std_Callable_base_Get_6(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5e630

// @f4 0x140b5e630
// std::_Callable_base<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>::_Get   xrefwrap:321
namespace f4m_140b5e640 {
struct UnkObject_140b5e620;

// Returns the object it was called on.
UnkObject_140b5e620* std_Callable_base_Get_7(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5e640

// @f4 0x140b5e640
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std   functional:239
namespace f4m_140b5e650 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e650

// @f4 0x140b5e650
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>,std::allo   functional:239
namespace f4m_140b5e660 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e660

// @f4 0x140b5e660
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_class<   functional:239
namespace f4m_140b5e670 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e670

// @f4 0x140b5e670
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_c   functional:239
namespace f4m_140b5e680 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e680

// @f4 0x140b5e680
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult   functional:239
namespace f4m_140b5e690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e690

// @f4 0x140b5e690
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::   functional:239
namespace f4m_140b5e6a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e6a0

// @f4 0x140b5e6a0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,   functional:239
namespace f4m_140b5e6b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e6b0

// @f4 0x140b5e6b0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Loca   functional:516
namespace f4m_140b5e6c0 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6c0

// @f4 0x140b5e6c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b5e6d0 {
class NiPointer {
public:
    bool std_Func_class_Local_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_2()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6d0

// @f4 0x140b5e6d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b5e6e0 {
class NiPointer {
public:
    bool std_Func_class_Local_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_3()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6e0

// @f4 0x140b5e6e0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b5e6f0 {
class NiPointer {
public:
    bool std_Func_class_Local_4();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_4()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6f0

// @f4 0x140b5e6f0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b5e700 {
class NiPointer {
public:
    bool std_Func_class_Local_5();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_5()
{
    return pointer == this;
}
}   // namespace f4m_140b5e700

// @f4 0x140b5e700
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b5e710 {
class NiPointer {
public:
    bool std_Func_class_Local_6();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_6()
{
    return pointer == this;
}
}   // namespace f4m_140b5e710

// @f4 0x140b5e710
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140b5e720 {
class NiPointer {
public:
    bool std_Func_class_Local_7();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_7()
{
    return pointer == this;
}
}   // namespace f4m_140b5e720

// @f4 0x140b5e720
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std   functional:239
namespace f4m_140b5e730 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d200d8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d200d8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e730

// @f4 0x140b5e790
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>,std::allo   functional:239
namespace f4m_140b5e7a0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20058;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_2(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20058;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e7a0

// @f4 0x140b5e800
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_class<   functional:239
namespace f4m_140b5e810 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20118;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_3(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20118;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e810

// @f4 0x140b5e870
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_c   functional:239
namespace f4m_140b5e880 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20198;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_4(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20198;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e880

// @f4 0x140b5e8e0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult   functional:239
namespace f4m_140b5e8f0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20158;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_5(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20158;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e8f0

// @f4 0x140b5e950
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::   functional:239
namespace f4m_140b5e960 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_142d20098[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                          // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // src: PDB 1.10.155

// Callable stored by the std::function wrapper: vftable pointer, then the wrapped
// function pointer at offset eight.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;        // 0x00
    const void* callableObject; // 0x08
};

// std::_Func_impl<...>::_Move  // src: PDB 1.10.155
// Moves the wrapped callable into a heap storage block, allocating one when needed.
void* std_Func_impl_Move_6(FuncImpl* self, FuncImpl* where)
{
    if (where == nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        where = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
        if (where == nullptr)
        {
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    where->vftable = DAT_142d20098;
    where->callableObject = self->callableObject;
    return where;
}
}   // namespace f4m_140b5e960

// @f4 0x140b5e9c0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,   functional:239
namespace f4m_140b5e9d0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d201d8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_7(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d201d8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e9d0

// @f4 0x140b5eaa0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std   functional:239
namespace f4m_140b5eab0 {
extern char DAT_14377ea18;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type() const
{
    return &DAT_14377ea18;
}
}   // namespace f4m_140b5eab0

// @f4 0x140b5eab0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &),0>,std::allo   functional:239
namespace f4m_140b5eac0 {
extern char DAT_14377e950;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_2() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_2() const
{
    return &DAT_14377e950;
}
}   // namespace f4m_140b5eac0

// @f4 0x140b5eac0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_class<   functional:239
namespace f4m_140b5ead0 {
extern char DAT_14377ea50;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_3() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_3() const
{
    return &DAT_14377ea50;
}
}   // namespace f4m_140b5ead0

// @f4 0x140b5ead0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocator<std::_Func_c   functional:239
namespace f4m_140b5eae0 {
extern char DAT_14377eb20;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_4() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_4() const
{
    return &DAT_14377eb20;
}
}   // namespace f4m_140b5eae0

// @f4 0x140b5eae0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult   functional:239
namespace f4m_140b5eaf0 {
extern char DAT_14377ead0;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_5() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_5() const
{
    return &DAT_14377ead0;
}
}   // namespace f4m_140b5eaf0

// @f4 0x140b5eaf0
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::   functional:239
namespace f4m_140b5eb00 {
extern char DAT_14377e9e0;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_6() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_6() const
{
    return &DAT_14377e9e0;
}
}   // namespace f4m_140b5eb00

// @f4 0x140b5eb00
// std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,   functional:239
namespace f4m_140b5eb10 {
extern char DAT_14377eba0;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_7() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_7() const
{
    return &DAT_14377eba0;
}
}   // namespace f4m_140b5eb10

// @f4 0x140b5eb10
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b5eb20 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5eb20

// @f4 0x140b5eb40
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b5eb50 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5eb50

// @f4 0x140b5eb70
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b5eb80 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5eb80

// @f4 0x140b5eba0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b5ebb0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ebb0

// @f4 0x140b5ebd0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b5ebe0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ebe0

// @f4 0x140b5ec00
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b5ec10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_6(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ec10

// @f4 0x140b5ec30
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140b5ec40 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_7(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ec40

// @f4 0x140b5ec60
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int6   xmemory0:590
namespace f4m_140b5ec70 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ec70(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ec70

// @f4 0x140b5ecd0
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const    xmemory0:590
namespace f4m_140b5ece0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ece0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ece0

// @f4 0x140b5ed40
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<st   xmemory0:590
namespace f4m_140b5ed50 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ed50(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ed50

// @f4 0x140b5edb0
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocat   xmemory0:590
namespace f4m_140b5edc0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5edc0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5edc0

// @f4 0x140b5ee20
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatf   xmemory0:590
namespace f4m_140b5ee30 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ee30(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ee30

// @f4 0x140b5ee90
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __   xmemory0:590
namespace f4m_140b5eea0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5eea0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5eea0

// @f4 0x140b5ef00
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,un   xmemory0:590
namespace f4m_140b5ef10 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ef10

// @f4 0x140b5efd0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b5efe0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5efe0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_140b5efe0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5efe0

// @f4 0x140b5eff0
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b5f000 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f000 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_140b5f000* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f000

// @f4 0x140b5f010
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140b5f020 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f020 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_3(Owner_140b5f020* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f020

// @f4 0x140b5f030
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b5f040 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f040 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_4(Owner_140b5f040* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f040

// @f4 0x140b5f050
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140b5f060 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f060 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_5(Owner_140b5f060* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f060

// @f4 0x140b5f070
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140b5f080 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f080 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_6(Owner_140b5f080* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f080

// @f4 0x140b5f090
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int6   xmemory0:585
namespace f4m_140b5f0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f0a0

// @f4 0x140b5f0d0
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const    xmemory0:585
namespace f4m_140b5f0e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f0e0

// @f4 0x140b5f110
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &),0>,std::allocator<st   xmemory0:585
namespace f4m_140b5f120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f120

// @f4 0x140b5f150
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &),0>,std::allocat   xmemory0:585
namespace f4m_140b5f160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f160

// @f4 0x140b5f190
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &),0>,std::allocator<std::_Func_class<void,enum BSPlatf   xmemory0:585
namespace f4m_140b5f1a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f1a0

// @f4 0x140b5f1d0
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,int),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __   xmemory0:585
namespace f4m_140b5f1e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f1e0

// @f4 0x140b5f210
// std::allocator<std::_Func_impl<std::_Callable_fun<void (__cdecl*const)(enum BSPlatform::BNetResult,unsigned __int64,char const *),0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,un   xmemory0:585
namespace f4m_140b5f220 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f220

// @f4 0x140b5f2e0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b5f2f0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_140b5f2f0

// @f4 0x140b5f300
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b5f310 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = (uint64_t)count * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset * 8);
    }

    return dest;
}
}   // namespace f4m_140b5f310

// @f4 0x140b5f330
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140b5f340 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_end_3(SourceContainer* rcx, uint64_t* rdx)
{
    if (rcx->unk10 == 0)
    {
        *rdx = 0;
        return rdx;
    }

    uint64_t val = rcx->unk00 + (static_cast<uint64_t>(rcx->unk10) * 0x108);
    *rdx = val;
    return rdx;
}
}   // namespace f4m_140b5f340

// @f4 0x140b5f360
// BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b5f370 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_end_4(SourceContainer* rcx, uint64_t* rdx)
{
    if (rcx->unk10 == 0)
    {
        *rdx = 0;
        return rdx;
    }

    uint64_t val = rcx->unk00 + (static_cast<uint64_t>(rcx->unk10) * 0x108);
    *rdx = val;
    return rdx;
}
}   // namespace f4m_140b5f370

// @f4 0x140b5f390
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140b5f3a0 {
struct ArrayEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct EntryIterator
{
    ArrayEntry* current;

    EntryIterator(ArrayEntry* entry) : current(entry) {}
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EntryIterator BSTArray_end_5() const;
};

// Returns the iterator one past the last entry (null for an empty array).
EntryIterator EntryArray::BSTArray_end_5() const
{
    return EntryIterator(size == 0 ? 0 : static_cast<ArrayEntry*>(data) + size);
}
}   // namespace f4m_140b5f3a0

// @f4 0x140b5f3b0
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140b5f3c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_6(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk_0x00;
        uint64_t offset = static_cast<uint64_t>(count) << 6;
        *dest = base + offset;
    }

    return dest;
}
}   // namespace f4m_140b5f3c0

// @f4 0x140b5f3d0
// std::unique_ptr<char [0],std::default_delete<char [0]> >::get   memory:1565
namespace f4m_140b5f3e0 {
__int64 std_unique_ptr_get(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140b5f3e0

// @f4 0x140b5f3e0
// std::_Unique_ptr_base<char,std::default_delete<char [0]>,1>::get_deleter   memory:1264
namespace f4m_140b5f3f0 {
struct UnkObject_140b5e620;

// Returns the object it was called on.
UnkObject_140b5e620* std_Unique_ptr_base_get_deleter(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5f3f0

// @f4 0x142a858b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a858c0 {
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
}   // namespace f4m_142a858c0

// @f4 0x142a858e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a858f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a858f0

// @f4 0x142a858f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a85900 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a85900()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a85900

// @f4 0x142a85940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a85950 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a85950

// @f4 0x142a85950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a85960 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a85960

// @f4 0x142a85960
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a85970 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a85970

// @f4 0x142a85970
// CreationClub::`dynamic initializer for 'AsyncLogLock''   creationclubmenu.cpp:729
namespace f4m_142a85980 {
extern unsigned char CreationClub_AsyncLogLock[];
void BSReadWriteLock_ctor(void*);

void CreationClub_init_AsyncLogLock()
{
    BSReadWriteLock_ctor(CreationClub_AsyncLogLock);
}
}   // namespace f4m_142a85980

// @f4 0x142a85980
// CreationClub::`dynamic initializer for 'AsyncRequestLog''   creationclubmenu.cpp:727
namespace f4m_142a85990 {
extern unsigned char CreationClub_AsyncRequestLog[];
extern unsigned char DAT_145a67860[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void CreationClub_destroy_AsyncRequestLog();

void CreationClub_init_AsyncRequestLog()
{
    BSTArrayHeapAllocator_ctor(CreationClub_AsyncRequestLog);
    BSTArrayBase_ctor(DAT_145a67860);
    atexit_f(CreationClub_destroy_AsyncRequestLog);
}
}   // namespace f4m_142a85990

// @f4 0x142a859b0
// CreationClub::`dynamic initializer for 'CreationCategoryArray''   creationclubmenu.cpp:258
namespace f4m_142a859c0 {
void atexit_f(void (*)());
void CreationClub_destroy_CreationCategoryArray();

void CreationClub_init_CreationCategoryArray()
{
    atexit_f(CreationClub_destroy_CreationCategoryArray);
}
}   // namespace f4m_142a859c0

// @f4 0x142a859c0
// CreationClub::`dynamic initializer for 'CreationDataMap''   creationclubmenu.cpp:259
namespace f4m_142a859d0 {
void atexit_f(void (*)());
void CreationClub_destroy_CreationDataMap();

void CreationClub_init_CreationDataMap()
{
    atexit_f(CreationClub_destroy_CreationDataMap);
}
}   // namespace f4m_142a859d0

// @f4 0x142a859d0
// CreationClub::`dynamic initializer for 'CurrentCreation''   creationclubmenu.cpp:286
namespace f4m_142a859e0 {
struct GlobalObject;
extern GlobalObject CreationClub_CurrentCreation;
void BSPlatform_BSCreation_ctor(GlobalObject* object);
void CreationClub_destroy_CurrentCreation();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int CreationClub_init_CurrentCreation()
{
    BSPlatform_BSCreation_ctor(&CreationClub_CurrentCreation);
    return atexit_f(CreationClub_destroy_CurrentCreation);
}
}   // namespace f4m_142a859e0

// @f4 0x142a859f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a85a00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a85a00

// @f4 0x142a85a00
// CreationClub::`dynamic initializer for 'LibraryPluginArray''   creationclubmenu.cpp:260
namespace f4m_142a85a10 {
void atexit_f(void (*)());
void CreationClub_destroy_LibraryPluginArray();

void CreationClub_init_LibraryPluginArray()
{
    atexit_f(CreationClub_destroy_LibraryPluginArray);
}
}   // namespace f4m_142a85a10

// @f4 0x142a85a10
// CreationClub::`dynamic initializer for 'LoadImageLock''   creationclubmenu.cpp:731
namespace f4m_142a85a20 {
extern unsigned char CreationClub_LoadImageLock[];
void BSReadWriteLock_ctor(void*);

void CreationClub_init_LoadImageLock()
{
    BSReadWriteLock_ctor(CreationClub_LoadImageLock);
}
}   // namespace f4m_142a85a20

// @f4 0x142a85a20
// CreationClub::`dynamic initializer for 'LoginObj''   creationclubmenu.cpp:257
namespace f4m_142a85a30 {
void atexit_f(void (*)());
void CreationClub_destroy_LoginObj();

void CreationClub_init_LoginObj()
{
    atexit_f(CreationClub_destroy_LoginObj);
}
}   // namespace f4m_142a85a30

// @f4 0x142a85a30
// CreationClub::`dynamic initializer for 'ManagerObj''   creationclubmenu.cpp:256
namespace f4m_142a85a40 {
void atexit_f(void (*)());
void CreationClub_destroy_ManagerObj();

void CreationClub_init_ManagerObj()
{
    atexit_f(CreationClub_destroy_ManagerObj);
}
}   // namespace f4m_142a85a40

// @f4 0x142a85a40
// CreationClub::`dynamic initializer for 'PendingImageLoads''   creationclubmenu.cpp:732
namespace f4m_142a85a50 {
extern unsigned char CreationClub_PendingImageLoads[];
extern unsigned char DAT_145a678a0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void CreationClub_destroy_PendingImageLoads();

void CreationClub_init_PendingImageLoads()
{
    BSTArrayHeapAllocator_ctor(CreationClub_PendingImageLoads);
    BSTArrayBase_ctor(DAT_145a678a0);
    atexit_f(CreationClub_destroy_PendingImageLoads);
}
}   // namespace f4m_142a85a50

// @f4 0x142a85a70
// CreationClub::`dynamic initializer for 'PendingRequests''   creationclubmenu.cpp:728
namespace f4m_142a85a80 {
extern unsigned char CreationClub_PendingRequests[];
extern unsigned char DAT_145a67878[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void CreationClub_destroy_PendingRequests();

void CreationClub_init_PendingRequests()
{
    BSTArrayHeapAllocator_ctor(CreationClub_PendingRequests);
    BSTArrayBase_ctor(DAT_145a67878);
    atexit_f(CreationClub_destroy_PendingRequests);
}
}   // namespace f4m_142a85a80

// @f4 0x142a85aa0
// CreationClub::`dynamic initializer for 'QueuedDownloads''   creationclubmenu.cpp:300
namespace f4m_142a85ab0 {
extern unsigned char CreationClub_QueuedDownloads[];
extern unsigned char DAT_145a67848[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void CreationClub_destroy_QueuedDownloads();

void CreationClub_init_QueuedDownloads()
{
    BSTArrayHeapAllocator_ctor(CreationClub_QueuedDownloads);
    BSTArrayBase_ctor(DAT_145a67848);
    atexit_f(CreationClub_destroy_QueuedDownloads);
}
}   // namespace f4m_142a85ab0

// @f4 0x142a85ad0
// CreationClub::`dynamic initializer for '_DocsAcceptedA''   creationclubmenu.cpp:263
namespace f4m_142a85ae0 {
extern unsigned char CreationClub_DocsAcceptedA[];
extern unsigned char DAT_145a676c8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void CreationClub_destroy_DocsAcceptedA();

void CreationClub_init_DocsAcceptedA()
{
    BSTArrayHeapAllocator_ctor(CreationClub_DocsAcceptedA);
    BSTArrayBase_ctor(DAT_145a676c8);
    atexit_f(CreationClub_destroy_DocsAcceptedA);
}
}   // namespace f4m_142a85ae0

// @f4 0x142a85b00
// CreationClub::`dynamic initializer for '_LegalDocsA''   creationclubmenu.cpp:262
namespace f4m_142a85b10 {
extern unsigned char CreationClub_LegalDocsA[];
extern unsigned char DAT_145a676b0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void CreationClub_destroy_LegalDocsA();

void CreationClub_init_LegalDocsA()
{
    BSTArrayHeapAllocator_ctor(CreationClub_LegalDocsA);
    BSTArrayBase_ctor(DAT_145a676b0);
    atexit_f(CreationClub_destroy_LegalDocsA);
}
}   // namespace f4m_142a85b10

// @f4 0x142a85c10
// `dynamic initializer for 'g_CreationClubMenuFactory''   creationclubmenu.cpp:122
namespace f4m_142a85c20 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_CreationClubMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "CreationClubMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a85c20

// @f4 0x142a85fb0
// CreationClub::`dynamic initializer for 'strCKMDownloadFolder''   creationclubmenu.cpp:264
namespace f4m_142a85fc0 {
void atexit_f(void (*)());
void CreationClub_destroy_strCKMDownloadFolder();

void CreationClub_init_strCKMDownloadFolder()
{
    atexit_f(CreationClub_destroy_strCKMDownloadFolder);
}
}   // namespace f4m_142a85fc0

// @f4 0x142a85fc0
// CreationClub::`dynamic initializer for 'strCurrentCreationId''   creationclubmenu.cpp:287
namespace f4m_142a85fd0 {
void atexit_f(void (*)());
void CreationClub_destroy_strCurrentCreationId();

void CreationClub_init_strCurrentCreationId()
{
    atexit_f(CreationClub_destroy_strCurrentCreationId);
}
}   // namespace f4m_142a85fd0

// @f4 0x142a85fd0
// CreationClub::`dynamic initializer for 'strDefaultEmail''   creationclubmenu.cpp:289
namespace f4m_142a85fe0 {
void atexit_f(void (*)());
void CreationClub_destroy_strDefaultEmail();

void CreationClub_init_strDefaultEmail()
{
    atexit_f(CreationClub_destroy_strDefaultEmail);
}
}   // namespace f4m_142a85fe0

// @f4 0x142a85fe0
// CreationClub::`dynamic initializer for 'strEnteredText''   creationclubmenu.cpp:276
namespace f4m_142a85ff0 {
void atexit_f(void (*)());
void CreationClub_destroy_strEnteredText();

void CreationClub_init_strEnteredText()
{
    atexit_f(CreationClub_destroy_strEnteredText);
}
}   // namespace f4m_142a85ff0

// @f4 0x142a85ff0
// CreationClub::`dynamic initializer for 'strLastPassword''   creationclubmenu.cpp:279
namespace f4m_142a86000 {
void atexit_f(void (*)());
void CreationClub_destroy_strLastPassword();

void CreationClub_init_strLastPassword()
{
    atexit_f(CreationClub_destroy_strLastPassword);
}
}   // namespace f4m_142a86000

// @f4 0x142a86000
// CreationClub::`dynamic initializer for 'strLastUsername''   creationclubmenu.cpp:278
namespace f4m_142a86010 {
void atexit_f(void (*)());
void CreationClub_destroy_strLastUsername();

void CreationClub_init_strLastUsername()
{
    atexit_f(CreationClub_destroy_strLastUsername);
}
}   // namespace f4m_142a86010

// @f4 0x142bcd0c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcd0d0 {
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
void DestroyNiPtrArray_142bcd0d0() {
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
}   // namespace f4m_142bcd0d0

// @f4 0x142bcd120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcd130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcd130

// @f4 0x142bcd130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcd140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcd140

// @f4 0x142bcd140
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcd150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcd150

// @f4 0x142bcd150
// CreationClub::`dynamic atexit destructor for 'AsyncRequestLog''
namespace f4m_142bcd160 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_AsyncRequestLog;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void CreationClub_destroy_AsyncRequestLog()
{
    if (CreationClub_AsyncRequestLog.heap.data) {
        BSTArray_DestructItems(&CreationClub_AsyncRequestLog, 0, CreationClub_AsyncRequestLog.base.size);
        CreationClub_AsyncRequestLog.heap.Deallocate();
        CreationClub_AsyncRequestLog.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_AsyncRequestLog.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_AsyncRequestLog.heap);
}
}   // namespace f4m_142bcd160

// @f4 0x142bcd1b0
// CreationClub::`dynamic atexit destructor for 'CreationCategoryArray''
namespace f4m_142bcd1c0 {
extern void* CreationClub_CreationCategoryArray;
extern uint32_t DAT_145a67648;
extern void* DAT_145a67650;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void CreationClub_destroy_CreationCategoryArray()
{
    const bool isSet = (DAT_145a67648 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(CreationClub_CreationCategoryArray, &CreationClub_CreationCategoryArray, DAT_145a67650);
        CreationClub_CreationCategoryArray = 0;
    }
    DAT_145a67648 = 0;
}
}   // namespace f4m_142bcd1c0

// @f4 0x142bcd200
// CreationClub::`dynamic atexit destructor for 'CreationDataMap''
namespace f4m_142bcd210 {
extern void* CreationClub_CreationDataMap;
extern uint32_t DAT_145a67668;
extern void* DAT_145a67670;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void CreationClub_destroy_CreationDataMap()
{
    const bool isSet = (DAT_145a67668 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(CreationClub_CreationDataMap, &CreationClub_CreationDataMap, DAT_145a67670);
        CreationClub_CreationDataMap = 0;
    }
    DAT_145a67668 = 0;
}
}   // namespace f4m_142bcd210

// @f4 0x142bcd250
// CreationClub::`dynamic atexit destructor for 'CurrentCreation''
namespace f4m_142bcd260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CreationClub_CurrentCreation;
void BSPlatform_BSCreation_dtor(void *object);

void CreationClub_destroy_CurrentCreation() { BSPlatform_BSCreation_dtor(&CreationClub_CurrentCreation); }
}   // namespace f4m_142bcd260

// @f4 0x142bcd260
// CreationClub::`dynamic atexit destructor for 'LibraryPluginArray''
namespace f4m_142bcd270 {
extern void* CreationClub_LibraryPluginArray;
extern uint32_t DAT_145a67688;
extern void* DAT_145a67690;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void CreationClub_destroy_LibraryPluginArray()
{
    const bool isSet = (DAT_145a67688 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(CreationClub_LibraryPluginArray, &CreationClub_LibraryPluginArray, DAT_145a67690);
        CreationClub_LibraryPluginArray = 0;
    }
    DAT_145a67688 = 0;
}
}   // namespace f4m_142bcd270

// @f4 0x142bcd2b0
// CreationClub::`dynamic atexit destructor for 'LoginObj''
namespace f4m_142bcd2c0 {
extern void* CreationClub_LoginObj;
extern uint32_t DAT_145a67628;
extern void* DAT_145a67630;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void CreationClub_destroy_LoginObj()
{
    const bool isSet = (DAT_145a67628 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(CreationClub_LoginObj, &CreationClub_LoginObj, DAT_145a67630);
        CreationClub_LoginObj = 0;
    }
    DAT_145a67628 = 0;
}
}   // namespace f4m_142bcd2c0

// @f4 0x142bcd300
// CreationClub::`dynamic atexit destructor for 'ManagerObj''
namespace f4m_142bcd310 {
extern void* CreationClub_ManagerObj;
extern uint32_t DAT_145a67608;
extern void* DAT_145a67610;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void CreationClub_destroy_ManagerObj()
{
    const bool isSet = (DAT_145a67608 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(CreationClub_ManagerObj, &CreationClub_ManagerObj, DAT_145a67610);
        CreationClub_ManagerObj = 0;
    }
    DAT_145a67608 = 0;
}
}   // namespace f4m_142bcd310

// @f4 0x142bcd350
// CreationClub::`dynamic atexit destructor for 'PendingImageLoads''
namespace f4m_142bcd360 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_PendingImageLoads;
void BSTArray_DestructItems_3(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void CreationClub_destroy_PendingImageLoads()
{
    if (CreationClub_PendingImageLoads.heap.data) {
        BSTArray_DestructItems_3(&CreationClub_PendingImageLoads, 0, CreationClub_PendingImageLoads.base.size);
        CreationClub_PendingImageLoads.heap.Deallocate();
        CreationClub_PendingImageLoads.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_PendingImageLoads.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_PendingImageLoads.heap);
}
}   // namespace f4m_142bcd360

// @f4 0x142bcd3b0
// CreationClub::`dynamic atexit destructor for 'PendingRequests''
namespace f4m_142bcd3c0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_PendingRequests;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void CreationClub_destroy_PendingRequests()
{
    if (CreationClub_PendingRequests.heap.data) {
        BSTArray_DestructItems(&CreationClub_PendingRequests, 0, CreationClub_PendingRequests.base.size);
        CreationClub_PendingRequests.heap.Deallocate();
        CreationClub_PendingRequests.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_PendingRequests.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_PendingRequests.heap);
}
}   // namespace f4m_142bcd3c0

// @f4 0x142bcd410
// CreationClub::`dynamic atexit destructor for 'QueuedDownloads''
namespace f4m_142bcd420 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_QueuedDownloads;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void CreationClub_destroy_QueuedDownloads()
{
    if (CreationClub_QueuedDownloads.heap.data) {
        BSTArray_DestructItems_2(&CreationClub_QueuedDownloads, 0, CreationClub_QueuedDownloads.base.size);
        CreationClub_QueuedDownloads.heap.Deallocate();
        CreationClub_QueuedDownloads.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_QueuedDownloads.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_QueuedDownloads.heap);
}
}   // namespace f4m_142bcd420

// @f4 0x142bcd470
// CreationClub::`dynamic atexit destructor for '_DocsAcceptedA''
namespace f4m_142bcd480 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_DocsAcceptedA;
void BSTArray_DestructItems_5(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void CreationClub_destroy_DocsAcceptedA()
{
    if (CreationClub_DocsAcceptedA.heap.data) {
        BSTArray_DestructItems_5(&CreationClub_DocsAcceptedA, 0, CreationClub_DocsAcceptedA.base.size);
        CreationClub_DocsAcceptedA.heap.Deallocate();
        CreationClub_DocsAcceptedA.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_DocsAcceptedA.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_DocsAcceptedA.heap);
}
}   // namespace f4m_142bcd480

// @f4 0x142bcd4d0
// CreationClub::`dynamic atexit destructor for '_LegalDocsA''
namespace f4m_142bcd4e0 {
extern BSTArrayHeapAllocator CreationClub_LegalDocsA;
extern BSTArrayBase DAT_145a676b0;
void BSPlatform_BSLegalDocument_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a676a0: its items (BSPlatform_BSLegalDocument_dtor), its block, then the base and allocator.
void CreationClub_destroy_LegalDocsA()
{
    char* item = static_cast<char*>(CreationClub_LegalDocsA.data);
    if (item) {
        uint32_t count = DAT_145a676b0.size;
        if (count) {
            size_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(item);
                item += 0x40;
            } while (--n);
        }
        CreationClub_LegalDocsA.Deallocate();
        DAT_145a676b0.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a676b0);
    BSTArrayHeapAllocator_dtor(&CreationClub_LegalDocsA);
}
}   // namespace f4m_142bcd4e0

// @f4 0x142bcd800
// CreationClub::`dynamic atexit destructor for 'strCKMDownloadFolder''
namespace f4m_142bcd810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* CreationClub_strCKMDownloadFolder;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CreationClub_destroy_strCKMDownloadFolder()
{
    void* rbx = CreationClub_strCKMDownloadFolder;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        CreationClub_strCKMDownloadFolder = 0;
    }
}
}   // namespace f4m_142bcd810

// @f4 0x142bcd860
// CreationClub::`dynamic atexit destructor for 'strCurrentCreationId''
namespace f4m_142bcd870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* CreationClub_strCurrentCreationId;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CreationClub_destroy_strCurrentCreationId()
{
    void* rbx = CreationClub_strCurrentCreationId;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        CreationClub_strCurrentCreationId = 0;
    }
}
}   // namespace f4m_142bcd870

// @f4 0x142bcd8c0
// CreationClub::`dynamic atexit destructor for 'strDefaultEmail''
namespace f4m_142bcd8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* CreationClub_strDefaultEmail;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CreationClub_destroy_strDefaultEmail()
{
    void* rbx = CreationClub_strDefaultEmail;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        CreationClub_strDefaultEmail = 0;
    }
}
}   // namespace f4m_142bcd8d0

// @f4 0x142bcd920
// CreationClub::`dynamic atexit destructor for 'strEnteredText''
namespace f4m_142bcd930 {
// Exit-time teardown: frees the global block at CreationClub_strEnteredText to the game heap and clears the pointer.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void* CreationClub_strEnteredText;

void CreationClub_destroy_strEnteredText()
{
	void* block = CreationClub_strEnteredText;
	if (block) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(block, false);
		CreationClub_strEnteredText = 0;
	}
}
}   // namespace f4m_142bcd930

// @f4 0x142bcd980
// CreationClub::`dynamic atexit destructor for 'strLastPassword''
namespace f4m_142bcd990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* CreationClub_strLastPassword;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CreationClub_destroy_strLastPassword()
{
    void* rbx = CreationClub_strLastPassword;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        CreationClub_strLastPassword = 0;
    }
}
}   // namespace f4m_142bcd990

// @f4 0x142bcd9e0
// CreationClub::`dynamic atexit destructor for 'strLastUsername''
namespace f4m_142bcd9f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* CreationClub_strLastUsername;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CreationClub_destroy_strLastUsername()
{
    void* rbx = CreationClub_strLastUsername;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        CreationClub_strLastUsername = 0;
    }
}
}   // namespace f4m_142bcd9f0
