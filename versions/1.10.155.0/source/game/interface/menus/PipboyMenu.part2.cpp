#include "f4_common.h"
#include "Setting.h"

// @f4 0x140b935b0
// PipboyMenu::ProcessMessage   pipboymenu.cpp:993
namespace f4m_140b935c0 {
// Pipboy menu message handler: opens on the first page, reacts to button
// and input-mode messages, and maps cursor events onto the Pipboy screen
// (world model or first-person) before passing them on.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = old; }
    uint32_t old;
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const char* data;
};

struct Key
{
    const char* data;
};

struct MouseEvent
{
    uint32_t type;               // 00
    uint32_t buttons;
    float    x;                  // 08
    float    y;                  // 0C
};

struct MessageData
{
    void*       vtable;
    void*       sender;
    uint64_t    parameter;
    MouseEvent* event;           // 18
    Key         name;            // 20
    bool        enabled;         // 28
};

struct Message
{
    virtual ~Message();
    virtual void         Reset();
    virtual MessageData* Data();

    Key     name;                // 08
    int32_t type;                // 10
};

struct GFxValue;
bool Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        uint32_t uValue;
        double   nValue;
        void*    pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
};

struct Viewport
{
    int32_t  bufferWidth;        // 00
    int32_t  bufferHeight;       // 04
    int32_t  left;               // 08
    int32_t  top;                // 0C
    int32_t  width;              // 10
    int32_t  height;             // 14
    int32_t  scissorLeft;        // 18
    int32_t  scissorTop;         // 1C
    int32_t  scissorWidth;       // 20
    int32_t  scissorHeight;      // 24
    uint32_t flags;              // 28
    float    scale;              // 2C
    float    aspectRatio;        // 30

    Viewport()
    {
        bufferWidth = 0;
        bufferHeight = 0;
        left = top = 0;
        width = height = 1;
        scissorLeft = scissorTop = scissorWidth = scissorHeight = 0;
        flags = 0;
        scale = aspectRatio = 1.0f;
    }
};

struct Movie
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void GetViewport(Viewport* out);
};

struct InputMode
{
    virtual ~InputMode();
    virtual void Enter();
    virtual void Leave();
    virtual bool Active();
};

struct Player
{
    void* Root(bool firstPerson)
    {
        typedef void* (*RootFn)(Player*, bool);
        return ((RootFn)vtable[0x8b])(this, firstPerson);
    }

    void** vtable;
};

struct Camera
{
    uint8_t pad000[0x140];
    void*   node;                // 140
};

struct ScreenModel
{
    uint8_t pad000[0x1b0];
    void*   node;                // 1B0
};

struct MenuManager
{
    uint8_t pad00[0x40];
    Key     topics;              // 40
    uint8_t pad48[0x17c];
    bool    locked;              // 1C4
};

struct Menu
{
    uint8_t  pad00[0x40];
    Movie*   movie;              // 40
    Key      name;               // 48
    uint64_t unk50;
    uint32_t flags;              // 58
    uint8_t  pad5C[0x94];
    GFxValue root;               // F0
    uint8_t  pad110[0x50];
    uint8_t  tabs;               // 160
};

extern uint32_t DAT_145a68260;
extern uint32_t DAT_145a68268[];
extern MenuManager* DAT_1459d9dd0;
extern void* DAT_145a5f668;
extern void* DAT_1459da210;
extern Player* pPlayer;
extern Camera* Main_spWorldRoot;
extern void* DAT_145a601b0;
extern float DAT_1438c9570;
extern float DAT_1438c9588;
extern float DAT_1438ca110;
extern float DAT_1438ca128;

void     UIUtils_KillScreenEffects();
uint32_t PipboyInventoryMenu_GetTabByFilter(void* tabs, uint32_t mask);
void     PipboyMenu_OnEnterPage(Menu* menu, uint32_t page);
void     PipboyMenu_UpdatePipboyData(Menu* menu);
void*    InterfaceStrings_QLevelUpMenu();
void     BSUIMessageData_SendUIBoolMessage(void* target, uint32_t kind, bool enable);
Key*     InterfaceStrings_QClosingAllMenus();
void     PipboyManager_PlayPipboyCloseAnim(MenuManager* manager, bool enable);
Key*     InterfaceStrings_QOnPipboyOpening();
Key*     InterfaceStrings_QTerminalRenderOverride();
void     PipboyMenu_DoInitAnimation(Menu* menu);
Key*     BSFixedString_QEmptyString();
Key*     BSFixedString_op_assign(Key* target, Key* source);
void     Inventory3DManager_DisableRendering(Key* list, Key* name);
void     Inventory3DManager_EnableRendering(Key* list, Key* name);
Key*     PipboyManager_Get3DRendererName(MenuManager* manager);
void     PipboyMenu_UpdateSitWaitVisibility(Menu* menu);
void     PipboyInventoryMenu_HandleInventoryUpdate(void* tabs);
bool     PipboyMenu_ShouldProcessInput(Menu* menu);
bool     BSInputDeviceManager_QUsingGamepad(void* modes);
bool     PowerArmor_QActorInPowerArmor(Player* player);
void**   PowerArmorGeometry_GetPipboyPAGeometry(void* world);
ScreenModel* Interface3D_Renderer_GetByName(Key* name);
void*    BSUtilities_GetObjectByName(void* root, const BSFixedString& name, bool recurse, bool exact);
void     UIUtils_SetScreenGeometry(void* screen);
bool     UIUtils_PickScreen(void* node, bool firstPerson, float horizontal, float vertical);
void     UIUtils_GetMouseScreenPos(float* x, float* y);
void     UIUtils_GetRefractionOffset(float* left, float* top);
uint32_t IMenu_ProcessMessage(Menu* menu, Message* message);
InputMode* BSInputDeviceManager_QGamepad(void* modes);
void     ControlMap_PushInputContext(void* audio, uint32_t id);
void     ControlMap_PopInputContext(void* audio, uint32_t id);
void     PipboyMenu_RefreshCursor(Menu* menu);

uint32_t PipboyMenu_ProcessMessage(Menu* menu, Message* message)
{
    ContextScope context(66);
    uint32_t result = 2;
    switch (message->type) {
    case 1:
        UIUtils_KillScreenEffects();
        if (message->Data() && message->Data()->enabled) {
            DAT_145a68260 = 1;
            DAT_145a68268[DAT_145a68260] = PipboyInventoryMenu_GetTabByFilter(&menu->tabs, 512);
            menu->root.SetMember("CurrentPage", GFxValue(DAT_145a68260));
            menu->root.SetMember("CurrentTab", GFxValue(DAT_145a68268[DAT_145a68260]));
            PipboyMenu_OnEnterPage(menu, DAT_145a68260);
            PipboyMenu_UpdatePipboyData(menu);
        }
        break;
    case 3:
        if (message->Data() && message->Data()->enabled) {
            BSUIMessageData_SendUIBoolMessage(InterfaceStrings_QLevelUpMenu(), 3, true);
        } else if (message->Data() && message->Data()->name.data == InterfaceStrings_QClosingAllMenus()->data) {
            BSUIMessageData_SendUIBoolMessage(InterfaceStrings_QLevelUpMenu(), 3, true);
            PipboyManager_PlayPipboyCloseAnim(DAT_1459d9dd0, true);
        } else {
            PipboyManager_PlayPipboyCloseAnim(DAT_1459d9dd0, false);
            result = 1;
        }
        break;
    case 0:
        if (message->Data()) {
            MessageData* data = message->Data();
            if (data) {
                if (data->name.data == InterfaceStrings_QOnPipboyOpening()->data) {
                    PipboyMenu_DoInitAnimation(menu);
                } else if (data->name.data == InterfaceStrings_QTerminalRenderOverride()->data) {
                    if (data->enabled) {
                        BSFixedString_op_assign(&menu->name, BSFixedString_QEmptyString());
                        MenuManager* manager = DAT_1459d9dd0;
                        Inventory3DManager_DisableRendering(&manager->topics, InterfaceStrings_QTerminalRenderOverride());
                    } else {
                        BSFixedString_op_assign(&menu->name, PipboyManager_Get3DRendererName(DAT_1459d9dd0));
                        MenuManager* manager = DAT_1459d9dd0;
                        Inventory3DManager_EnableRendering(&manager->topics, InterfaceStrings_QTerminalRenderOverride());
                    }
                }
            }
        } else {
            PipboyMenu_UpdateSitWaitVisibility(menu);
        }
        break;
    case 7:
        if (message->Data())
            PipboyInventoryMenu_HandleInventoryUpdate(&menu->tabs);
        break;
    case 5: {
        if (!PipboyMenu_ShouldProcessInput(menu) || DAT_1459d9dd0->locked) {
            result = 0;
            break;
        }
        if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668))
            goto forwardMessage;
        MouseEvent* event = message->Data()->event;
        if (event->type - 1 > 3)
            goto forwardMessage;
        void* root;
        void* node = 0;
        float horizontal;
        float vertical;
        bool firstPerson = false;
        if (!PowerArmor_QActorInPowerArmor(pPlayer)) {
            root = pPlayer->Root(true);
            node = Main_spWorldRoot->node;
            horizontal = DAT_1438c9570;
            vertical = DAT_1438c9588;
            firstPerson = true;
        } else {
            root = *PowerArmorGeometry_GetPipboyPAGeometry(DAT_145a601b0);
            ScreenModel* model = Interface3D_Renderer_GetByName(&menu->name);
            if (model)
                node = model->node;
            horizontal = DAT_1438ca110;
            vertical = DAT_1438ca128;
        }
        void* screen = BSUtilities_GetObjectByName(root, BSFixedString("Screen:0"), true, true);
        if (screen && node) {
            UIUtils_SetScreenGeometry(screen);
            if (UIUtils_PickScreen(node, firstPerson, horizontal, vertical)) {
                float x;
                float y;
                float left;
                float top;
                UIUtils_GetMouseScreenPos(&x, &y);
                UIUtils_GetRefractionOffset(&left, &top);
                Viewport view;
                menu->movie->GetViewport(&view);
                event->x = (left + x) * view.bufferWidth;
                event->y = (top + y) * view.bufferHeight;
                IMenu_ProcessMessage(menu, message);
            } else if (event->type == 3) {
                event->x = 1.17549435e-38f;
                event->y = 1.17549435e-38f;
                IMenu_ProcessMessage(menu, message);
            }
        }
        result = 0;
        break;
    }
    case 11:
        if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668) && BSInputDeviceManager_QGamepad(DAT_145a5f668)->Active()) {
            menu->flags |= 0x10000;
            if (DAT_145a68260 == 3)
                ControlMap_PushInputContext(DAT_1459da210, 5);
        } else {
            ControlMap_PopInputContext(DAT_1459da210, 5);
            menu->flags &= ~0x10000u;
        }
        PipboyMenu_RefreshCursor(menu);
    default:
    forwardMessage:
        result = IMenu_ProcessMessage(menu, message);
    }
    return result;
}
}   // namespace f4m_140b935c0

// @f4 0x140b95ec0
// PipboyMenu::SetMapTab   pipboymenu.cpp:815
namespace f4m_140b95ed0 {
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
        VT_DisplayObject = 10,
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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

// The tab the Pipboy map shows (0 the world map, 1 the local map).  src: reasoned
extern uint32_t DAT_145a68274;

// The Pipboy menu.  src: RTTI
class PipboyMenu {
public:
    // PipboyMenu::SetMapTab  // src: modding community (Buffout 4 PDB)
    void PipboyMenu_SetMapTab(bool isMap);

    uint8_t pad000[0xf0];  // src: reasoned (the map object starts at +0xf0)
    Scaleform::GFx::Value mapObj;
};

// Picks the map tab and tells the map movie.  src: modding community (Buffout 4 PDB)
void PipboyMenu::PipboyMenu_SetMapTab(bool isMap)
{
    DAT_145a68274 = !isMap;
    mapObj.SetMember("CurrentTab", Scaleform::GFx::Value(DAT_145a68274));
}
}   // namespace f4m_140b95ed0

// @f4 0x140b979c0
// TMenuFactory<PipboyMenu,&g_pPipboyMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_140b979d0 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class PipboyMenu : public IMenu {
public:
    // PipboyMenu::PipboyMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    PipboyMenu* PipboyMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pPipboyMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a PipboyMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<PipboyMenu, &g_pPipboyMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x260);  // sizeof(PipboyMenu)
    if (memory) {
        return static_cast<PipboyMenu*>(memory)->PipboyMenu_ctor(message);
    }
    return 0;
}
}   // namespace f4m_140b979d0

// @f4 0x142a88600
// `dynamic initializer for 'iPipboyColorB''   pipboymenu.cpp:62
namespace f4m_142a88610 {
// src: PC_PDB_2019 0x142a88610: iPipboyColorB. One definition, two functions: its dynamic initializer 0x142a88610 and its atexit
// destructor 0x142bcf290.
SettingT<INISettingCollection> iPipboyColorB("iPipboyColorB", 23);
}   // namespace f4m_142a88610

// @f4 0x142a88660
// `dynamic initializer for 'iPipboyColorG''   pipboymenu.cpp:61
namespace f4m_142a88670 {
// src: PC_PDB_2019 0x142a88670: iPipboyColorG. One definition, two functions: its dynamic initializer 0x142a88670 and its atexit
// destructor 0x142bcf2d0.
SettingT<INISettingCollection> iPipboyColorG("iPipboyColorG", 255);
}   // namespace f4m_142a88670

// @f4 0x142a886c0
// `dynamic initializer for 'iPipboyColorR''   pipboymenu.cpp:60
namespace f4m_142a886d0 {
// src: PC_PDB_2019 0x142a886d0: iPipboyColorR. One definition, two functions: its dynamic initializer 0x142a886d0 and its atexit
// destructor 0x142bcf310.
SettingT<INISettingCollection> iPipboyColorR("iPipboyColorR", 20);
}   // namespace f4m_142a886d0

// @f4 0x142bcf1c0
// `dynamic atexit destructor for 'fGamepadCursorSpeedPipboy_G''
namespace f4m_142bcf1d0 {
// src: PC_PDB_2019 0x142a88420: fGamepadCursorSpeedPipboy_G. One definition, two functions: its dynamic initializer 0x142a88420 and its atexit
// destructor 0x142bcf1d0.
SettingT<INISettingCollection> fGamepadCursorSpeedPipboy_G("fGamepadCursorSpeed:Pipboy", 500.0f);
}   // namespace f4m_142bcf1d0

// @f4 0x142bcf200
// `dynamic atexit destructor for 'fPipboyDeadZone''
namespace f4m_142bcf210 {
// src: PC_PDB_2019 0x142a884b0: fPipboyDeadZone. One definition, two functions: its dynamic initializer 0x142a884b0 and its atexit
// destructor 0x142bcf210.
SettingT<INISettingCollection> fPipboyDeadZone("fPipboyDeadZone:Interface", 0.85f);
}   // namespace f4m_142bcf210

// @f4 0x142bcf240
// `dynamic atexit destructor for 'fPipboyItemRotateSpeed''
namespace f4m_142bcf250 {
// src: PC_PDB_2019 0x142a88520: fPipboyItemRotateSpeed. One definition, two functions: its dynamic initializer 0x142a88520 and its atexit
// destructor 0x142bcf250.
SettingT<INISettingCollection> fPipboyItemRotateSpeed("fPipboyItemRotateSpeed", 0.5f);
}   // namespace f4m_142bcf250

// @f4 0x142bcf280
// `dynamic atexit destructor for 'iPipboyColorB''
namespace f4m_142bcf290 {
// src: PC_PDB_2019 0x142a88610: iPipboyColorB. One definition, two functions: its dynamic initializer 0x142a88610 and its atexit
// destructor 0x142bcf290.
SettingT<INISettingCollection> iPipboyColorB("iPipboyColorB", 23);
}   // namespace f4m_142bcf290

// @f4 0x142bcf2c0
// `dynamic atexit destructor for 'iPipboyColorG''
namespace f4m_142bcf2d0 {
// src: PC_PDB_2019 0x142a88670: iPipboyColorG. One definition, two functions: its dynamic initializer 0x142a88670 and its atexit
// destructor 0x142bcf2d0.
SettingT<INISettingCollection> iPipboyColorG("iPipboyColorG", 255);
}   // namespace f4m_142bcf2d0

// @f4 0x142bcf300
// `dynamic atexit destructor for 'iPipboyColorR''
namespace f4m_142bcf310 {
// src: PC_PDB_2019 0x142a886d0: iPipboyColorR. One definition, two functions: its dynamic initializer 0x142a886d0 and its atexit
// destructor 0x142bcf310.
SettingT<INISettingCollection> iPipboyColorR("iPipboyColorR", 20);
}   // namespace f4m_142bcf310
