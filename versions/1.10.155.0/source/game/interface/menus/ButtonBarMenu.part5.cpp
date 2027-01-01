#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b04cc0
// nsButtonBarMenu::SetButtonHintData   buttonbarmenu.cpp:43
namespace f4m_140b04cd0 {
extern void* DAT_145a67030;
extern char DAT_145a67040;
extern char* DAT_1458cec18;

void* BSTGlobalEvent_EventSource_ctor(char* registry, char* base);
void BSTEventSource_Notify(void* target, void* value);

struct ValueHolder_140b04cd0 {
    void* value;
    uint32_t flags;
};

void nsButtonBarMenu_SetButtonHintData(void* value)
{
    ValueHolder_140b04cd0 holder;
    holder.value = value;
    holder.flags = 0;

    void* instance = DAT_145a67030;

    if (instance == 0)
    {
        instance = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, DAT_1458cec18 + 0x10);
        DAT_145a67030 = instance;
    }

    BSTEventSource_Notify((char*)instance + 0x10, &holder);
}
}   // namespace f4m_140b04cd0

// @f4 0x140b04d20
// nsButtonBarMenu::HideButtons   buttonbarmenu.cpp:48
namespace f4m_140b04d30 {
extern "C" void* DAT_145a67030;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a67040;
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* a, void* b);
extern "C" void BSTEventSource_Notify(void* a, void* b);

struct Cls_140b04d30 {
    void* ptr;
    uint32_t flag;
};

extern "C" void nsButtonBarMenu_HideButtons(void* self)
{
    void* p = DAT_145a67030;
    Cls_140b04d30 local;
    local.ptr = self;
    local.flag = 1;
    if (p == nullptr) {
        p = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a67030 = p;
    }
    BSTEventSource_Notify(static_cast<uint8_t*>(p) + 0x10, &local);
}
}   // namespace f4m_140b04d30

// @f4 0x140b04e10
// ButtonHintData::ButtonHintData   buttonbarmenu.cpp:225
namespace f4m_140b04e20 {
void BSGFxObject_ctor();
char* BSGFxObject_GetMemberString(char*, const char*);
void BSFixedStringCS_ctor(char*, char*);
uint32_t BSGFxObject_GetMemberUInt(char*, const char*);
void BSFixedStringCS_ctor_2(char*);
uint8_t BSGFxObject_GetMemberBool(char*, const char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ButtonHintData_ctor(char* arg0)
{
    BSGFxObject_ctor();
    char* result2 = BSGFxObject_GetMemberString(arg0, "PCKey");
    BSFixedStringCS_ctor((arg0 + 0x38), result2);
    char* result4 = BSGFxObject_GetMemberString(arg0, "ButtonText");
    BSFixedStringCS_ctor((arg0 + 0x40), result4);
    char* result6 = BSGFxObject_GetMemberString(arg0, "XenonButton");
    BSFixedStringCS_ctor((arg0 + 0x48), result6);
    char* result8 = BSGFxObject_GetMemberString(arg0, "PSNButton");
    BSFixedStringCS_ctor((arg0 + 0x50), result8);
    char* result10 = BSGFxObject_GetMemberString(arg0, "SecondaryPCKey");
    BSFixedStringCS_ctor((arg0 + 0x58), result10);
    char* result12 = BSGFxObject_GetMemberString(arg0, "SecondaryXenonButton");
    BSFixedStringCS_ctor((arg0 + 0x60), result12);
    char* result14 = BSGFxObject_GetMemberString(arg0, "SecondaryPSNButton");
    BSFixedStringCS_ctor((arg0 + 0x68), result14);
    uint32_t result16 = BSGFxObject_GetMemberUInt(arg0, "Justification");
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = result16;
    BSFixedStringCS_ctor_2((arg0 + 0x78));
    BSFixedStringCS_ctor_2((arg0 + 0x80));
    char* result19 = BSGFxObject_GetMemberString(arg0, "DynamicMovieClipName");
    BSFixedStringCS_ctor((arg0 + 0x88), result19);
    uint8_t result21 = BSGFxObject_GetMemberBool(arg0, "hasSecondaryButton");
    *reinterpret_cast<uint8_t*>((arg0 + 0x90)) = result21;
    uint8_t result22 = BSGFxObject_GetMemberBool(arg0, "ButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x91)) = result22;
    uint8_t result23 = BSGFxObject_GetMemberBool(arg0, "SecondaryButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x92)) = result23;
    uint8_t result24 = BSGFxObject_GetMemberBool(arg0, "ButtonVisible");
    *reinterpret_cast<uint8_t*>((arg0 + 0x93)) = result24;
    uint8_t result25 = BSGFxObject_GetMemberBool(arg0, "ButtonFlashing");
    *reinterpret_cast<uint8_t*>((arg0 + 0x94)) = result25;
    return arg0;
}
}   // namespace f4m_140b04e20

// @f4 0x140b05a70
// ButtonBarMenu::ButtonBarMenu   buttonbarmenu.cpp:57
namespace f4m_140b05a80 {
class ButtonBarMenuUpdateEvent;
class BSGFxShaderFXTarget;
class BSGFxDisplayObject;

extern "C" {
extern void* DAT_1458de410;
extern void* DAT_1458cec18;
extern void* DAT_145a67030;
extern char DAT_145a67040[0x68];
}

void GameMenuBase_ctor(void* menu);
void BSTValueEventSink_ctor(void* sink);
bool BSScaleformManager_LoadMovie(void* scaleformMgr, void* menu, void* moviePtr, const char* menuName, const char* rootPath, uint32_t scaleMode, float backgroundAlpha);
void BSGFxObject_make_unique_ptr(void* targetPtr, void* movie);
void BSGFxObject_make_unique_ptr_2(void* filterHolderPtr, void* menuObj);
void GameMenuBase_SetUpButtonBar(void* menu, void* filterHolder, const char* path, uint32_t colorType);
void BSGFxObject_make_unique_ptr_3(void* targetPtr, void* filterHolder, const char* path);
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* shaderFXTarget, uint32_t colorType, float alpha);
void* BSGFxDisplayObjectScopedUpdate_ctor(void* displayInfo, void* displayObject);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void* displayInfo, bool visible);
void BSGFxDisplayObjectScopedUpdate_dtor(void* displayInfo);
void BSGFxObject_make_unique_ptr_4(void* textFieldPtr, void* parentTarget, const char* path);
void BSGFxDisplayObject_SetText(void* textField, const char* text);
void* BSTGlobalEvent_EventSource_ctor(void* storage, void* globalEvent);
void BSTEventSource_RegisterSink(void* eventSource, void* eventSink);

struct BSDisplayInfo {
    uint8_t data[0x1c8];
};

struct SaveLoadMessageSink {
    SaveLoadMessageSink() {
        BSTValueEventSink_ctor(this);
    }

    uint8_t data[0x30];
};

struct BSTArrayShaderFXTarget {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void PushBack(BSGFxShaderFXTarget* const& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(BSGFxShaderFXTarget*));
        BSGFxShaderFXTarget** slot = static_cast<BSGFxShaderFXTarget**>(allocator.data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

class __declspec(novtable) GameMenuBase {
public:
    GameMenuBase() {
        GameMenuBase_ctor(this);
    }
    virtual void HandleSWFFunction();
    uint64_t refCountPad;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void HandleInputEvent();
    uint8_t inputEventHandlingEnabled;
    uint8_t pad19[7];
    uint8_t menuObj[0x20];
    void* uiMovie;
    uint64_t customRendererName;
    uint64_t menuName;
    uint32_t menuFlags;
    uint32_t pad5c;
    uint32_t pad60;
    uint8_t depthPriority;
    uint8_t pad65[0xb];
    BSTArrayShaderFXTarget shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    BSGFxShaderFXTarget* buttonHintBar;
    uint8_t pad98[0x48];
};

template <class T>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent();
};

class ButtonBarMenu : public GameMenuBase, public BSInputEventUser, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    ButtonBarMenu();

    void* codeObject;
    BSGFxShaderFXTarget* messageHolder;
    BSGFxDisplayObject* messageTextField;
    SaveLoadMessageSink saveLoadMessageSink;
    bool showingMessage;
};

// src: RTTI
ButtonBarMenu::ButtonBarMenu()
    : codeObject(0),
      messageHolder(0),
      messageTextField(0),
      saveLoadMessageSink()
{
    menuFlags |= 0x80c900;
    showingMessage = false;
    depthPriority = 0x10;
    BSScaleformManager_LoadMovie(DAT_1458de410, this, &uiMovie, "ButtonBarMenu", "root1", 2, 0.0f);
    BSGFxObject_make_unique_ptr(&codeObject, uiMovie);
    BSGFxObject_make_unique_ptr_2(&filterHolder, menuObj);
    BSGFxShaderFXTarget* holder = filterHolder;
    GameMenuBase_SetUpButtonBar(this, holder, "ButtonBarHolder_mc.ButtonHintBar_mc", 2);
    BSGFxObject_make_unique_ptr_3(&messageHolder, holder, "PromptMenuPanel_mc.MessageHolder_mc");

    BSGFxShaderFXTarget* msgHolder = messageHolder;
    shaderFXObjects.PushBack(msgHolder);

    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(msgHolder, 2, 1.0f);

    BSDisplayInfo displayInfo;
    BSGFxDisplayObjectScopedUpdate_SetVisible(BSGFxDisplayObjectScopedUpdate_ctor(&displayInfo, msgHolder), false);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayInfo);

    BSGFxObject_make_unique_ptr_4(&messageTextField, msgHolder, "textField");
    BSGFxDisplayObject_SetText(messageTextField, 0);

    void* eventSource = DAT_145a67030;
    if (!eventSource) {
        eventSource = BSTGlobalEvent_EventSource_ctor(&DAT_145a67040, static_cast<char*>(DAT_1458cec18) + 0x10);
        DAT_145a67030 = eventSource;
    }
    BSTEventSource_RegisterSink(static_cast<char*>(eventSource) + 0x10, static_cast<BSTEventSink<ButtonBarMenuUpdateEvent>*>(this));
}
}   // namespace f4m_140b05a80

// @f4 0x140b05dd0
// ButtonBarMenu::SetButtonHintData   buttonbarmenu.cpp:89
namespace f4m_140b05de0 {
uint64_t BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(uint64_t, uint32_t, float);
uint64_t ButtonHintDataVector_SetSourceButtons(uint64_t, uint64_t);
uint64_t BSGFxObject_Invoke(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);
uint64_t Value_ObjectInterface_ObjectAddRef(uint64_t, uint64_t, uint64_t);

extern float DAT_142c48d60;
extern unsigned char DAT_142d132c8[];

void ButtonBarMenu_SetButtonHintData(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    const float value2 = DAT_142c48d60;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(value4, value3, value2);
    ButtonHintDataVector_SetSourceButtons(value1, arg2 + 0xb0);
    localState1.value1 = 0;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    localState1.value2 = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    localState1.value3 = value10;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    localState1.value4 = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if ((static_cast<uint8_t>((value14 >> 6)) & 1) == 0) {
        const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
        const uint64_t callResult3 = BSGFxObject_Invoke((value15 + 8), reinterpret_cast<uintptr_t>(DAT_142d132c8), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
        const uint32_t value17 = localState1.value2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
        if ((static_cast<uint8_t>((value17 >> 6)) & 1) == 0) {
            return;
        }
        const uint64_t value19 = localState1.value3;
        const uint64_t value20 = localState1.value1;
        const uint64_t callResult4 = Value_ObjectInterface_ObjectRelease(value20, reinterpret_cast<uintptr_t>(&localState1), value19);
        return;
    }
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value1);
    localState1.value1 = value15;
    const uint64_t callResult3 = Value_ObjectInterface_ObjectAddRef(value15, reinterpret_cast<uintptr_t>(&localState1), value10);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    const uint64_t callResult4 = BSGFxObject_Invoke((value18 + 8), reinterpret_cast<uintptr_t>(DAT_142d132c8), 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value20 = localState1.value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x404);
    if ((static_cast<uint8_t>((value20 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value22 = localState1.value3;
    const uint64_t value23 = localState1.value1;
    Value_ObjectInterface_ObjectRelease(value23, reinterpret_cast<uintptr_t>(&localState1), value22);
    return;
}
}   // namespace f4m_140b05de0

// @f4 0x140b05ec0
// ButtonBarMenu::HideButtons   buttonbarmenu.cpp:102
namespace f4m_140b05ed0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apVal, void* apData) throw();
        void ObjectRelease(Value* apVal, void* apData) throw();
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* mExtra;

    bool IsManaged() const { return (Type >> 6) & 1; }
    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), mExtra(other.mExtra) {
        if (IsManaged()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue);
        }
    }
    ~Value() {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue);
    }
    void SetUndefined() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    bool operator==(const Value& other) const throw();
};
}
}

class ButtonHintDataWithClone;

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool freeMem) throw();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    void* unknown20;
    void* unknown28;
    void* unknown30;
    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator> hints;

    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned count) throw();
    void ClearElements() throw();
};

struct ButtonHintBar {
    char unused[0xb0];
    Scaleform::GFx::Value SourceButtons;
};

struct MovieHolder {
    void* header;
    BSGFxObject root;
};

struct GameMenuBase {
    char unused[0x58];
    unsigned int flags;
    char unused2[0x34];
    struct MovieHolder* movie;
};

struct ButtonBarMenu : GameMenuBase {
    char unused3[0x50];
    BSGFxObject* spButtonHintDataVector;
    char unused4[0x40];
    bool QueueCollectGarbage;
    void HideButtons(const ButtonHintBar& arSourceButtonBar);
};

// src: PC_PDB_2019 0x140b05ed0
void ButtonBarMenu::HideButtons(const ButtonHintBar& arSourceButtonBar) {
    BSGFxObject* hintObject = spButtonHintDataVector;
    if (hintObject->SourceButtons == arSourceButtonBar.SourceButtons) {
        hintObject->SourceButtons.SetUndefined();
        hintObject->hints.Clear(false);
        hintObject->ClearElements();
        Scaleform::GFx::Value gfxParamsA(*hintObject);
        movie->root.Invoke("SetButtonHintData", 0, &gfxParamsA, 1);
        flags &= 0xfffffbfb;
        QueueCollectGarbage = true;
    }
}
}   // namespace f4m_140b05ed0

// @f4 0x140b062b0
// ButtonBarMenu::ProcessEvent   buttonbarmenu.cpp:187
namespace f4m_140b062c0 {
struct Owner_140b062c0;
void ButtonBarMenu_SetButtonHintData(Owner_140b062c0* owner, void* data); // kind 0
void ButtonBarMenu_HideButtons(Owner_140b062c0* owner, void* data); // kind 1


struct Event_140b062c0
{
    void*    data; // 0x00
    uint32_t kind; // 0x08
};

// The owner's event sink, embedded at 0xe0.
struct Sink_140b062c0
{
    int ButtonBarMenu_ProcessEvent(const Event_140b062c0* event);

    Owner_140b062c0* Owner() { return (Owner_140b062c0*)((char*)this - 0xe0); }
};

int Sink_140b062c0::ButtonBarMenu_ProcessEvent(const Event_140b062c0* event)
{
    switch (event->kind)
    {
    case 0:
        ButtonBarMenu_SetButtonHintData(Owner(), event->data);
        break;
    case 1:
        ButtonBarMenu_HideButtons(Owner(), event->data);
        break;
    }
    return 0;
}
}   // namespace f4m_140b062c0

// @f4 0x142a82b30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a82b40 {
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
}   // namespace f4m_142a82b40

// @f4 0x142a82b60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a82b70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a82b70

// @f4 0x142a82b70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a82b80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a82b80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a82b80

// @f4 0x142a82bf0
// `dynamic initializer for 'g_ButtonBarMenuFactory''   buttonbarmenu.cpp:27
namespace f4m_142a82c00 {
// src: reasoned
extern void* DAT_1458d0898;
// src: reasoned
extern uint8_t DAT_145a66dd0[];

// src: reasoned
extern void* UI_ctor(void* storage);
// src: reasoned
extern void* TMenuFactory_CreateMenu();
// src: reasoned
extern void UI_RegisterMenu(void* uiManager, const char* menuName, void* (*creator)(), void* arg);

// src: string in executable
void RegisterButtonBarMenu() {
    void* uiManager = DAT_1458d0898;
    if (!uiManager) {
        uiManager = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = uiManager;
    }
    UI_RegisterMenu(uiManager, "ButtonBarMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a82c00

// @f4 0x142bcba30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcba40 {
extern unsigned char DAT_1458cd038[];

struct AtomicRefCountEntry {
    void* data;
    volatile long refCount;
    long pad;
};

// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'' // src: PDB 1.10.155
void destroy_HandleEntries()
{
    int i = 0x1FFFFF;
    unsigned char* entryPtr = DAT_1458cd038;
    const int kEntryStride = 0x10;

    for (; i >= 0; --i) {
        entryPtr -= kEntryStride;

        // Load the entry pointer (8 bytes at entryPtr)
        AtomicRefCountEntry* entry = *reinterpret_cast<AtomicRefCountEntry**>(entryPtr);

        if (entry != nullptr) {
            // Atomic decrement of the reference count at offset +8
            int newRefCount = _InterlockedDecrement(&entry->refCount);

            // If low 10 bits are zero (multiple of 1024), call cleanup
            if ((newRefCount & 0x3FF) == 0) {
                // Get vtable pointer and call the function at offset +8
                void** vtable = *reinterpret_cast<void***>(entry);
                void (*cleanupFunc)(void*) = reinterpret_cast<void (*)(void*)>(vtable[1]);
                cleanupFunc(entry);
            }
        }
    }
}
}   // namespace f4m_142bcba40
