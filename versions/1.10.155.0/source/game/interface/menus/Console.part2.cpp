#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "Setting.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSScrapArray.h"

// @f4 0x14125a710
// Console::Console   console.cpp:729
#pragma push_macro("SF_INLINE")
namespace f4m_14125a720 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};


// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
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
        bool PushBack(void* data, const Value& value);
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
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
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
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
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
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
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

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// The controller rumble.  src: PC_PDB_2019 (namespace name)
namespace Rumble {
    // Pauses the rumble while it lives.  src: PC_PDB_2019 (class name)
    class AutoRumblePause;
}

// The console menu.  src: PC_PDB_2019 (class name, base and field names)
class Console : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    Console(const UIMessage& arMessage);
    virtual ~Console();

    // Whether the console was opened.  src: reasoned
    static bool Console_bCreated;

    Rumble::AutoRumblePause* pRumbleLock;   // +E0
    bool bMinimized;                        // +E8
};

// Builds the console: loads its movie, sets its depth and input context, and records that it was opened.
// src: PC_PDB_2019 0x14125a720
Console::Console(const UIMessage&) : pRumbleLock(0), bMinimized(false)
{
    {
        MemoryContextScope context(66);
        uiMenuFlags |= 0x887;
        DAT_1458de410->LoadMovie(*this, pUIMovie, "Console", "root1.AnimHolder_mc.Menu_mc", Scaleform::GFx::Movie::kNoScale, 0.0f);
        ucDepthPriority = 19;
        eInputContext = 6;
    }
    Console_bCreated = true;
}
}   // namespace f4m_14125a720
#pragma pop_macro("SF_INLINE")

// @f4 0x14125b220
// Console::OnButtonEventRelease   console.cpp:1198
namespace f4m_14125b230 {
namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_other) const
    {
        return pData == a_other.pData;
    }

    BSStringPool::Entry* pData;     // 0x00
};

// The thread's memory context.
extern __declspec(thread) unsigned int etMemContextS;

// Sets the thread's memory context for a scope and restores the old one at the end of it.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int a_context)
        : m_oldContext(etMemContextS)
    {
        etMemContextS = a_context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = m_oldContext;
    }

private:
    unsigned int m_oldContext;
};

class TESObjectREFR;

// An untyped reference handle: an index and an age packed into 32 bits.
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;            // 0x00
};

// A typed reference handle. It is passed and returned through memory, so it has a copy constructor.
template <class T, class HandleType>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& a_other)
        : handle(a_other.handle)
    {
    }

    HandleType handle;              // 0x00
};

// The engine's dynamic array, on the shared base types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int a_index)
    {
        return static_cast<T*>(this->data)[a_index];
    }
};

// The user events of the game, as interned strings.
namespace UserEvents
{
    const BSFixedString& QPickPrevious();
}

// The developer console.
class Console
{
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> a_pick);

    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* unk020;                   // 0x020
    void* unk028;                   // 0x028
    void* unk030;                   // 0x030
    void* unk038;                   // 0x038
    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
    void* unk070;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    void* unk088;                   // 0x088
    void* unk090;                   // 0x090
    void* unk098;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* unk0B0;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* unk0D0;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
    void* pRumbleLock;              // 0x0E0  Rumble::AutoRumblePause*
    bool bMinimized;                // 0x0E8
};

extern unsigned int DAT_145adb4f8;      // guard of PickNextStr
extern BSFixedString DAT_145adb4f0;     // PickNextStr
extern void QPickNext_2_destroy_PickNextStr();            // destructor of PickNextStr

// The references the console steps through with PickNext and PickPrevious, the one picked now, and the player's
// handle, which stands in when none is.
extern BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> Console_ConsolePickRefs;
extern int Console_iCurrentPickIndex;               // -1 when none is picked
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 0x14125b230
bool Console::OnButtonEventRelease(const BSFixedString& arEventName)
{
    ScopedMemoryContext memoryContext(0x42);

    if (bMinimized)
    {
        return false;
    }

    // Q14: initialisation of the local static PickNextStr, written out.
    unsigned int flags = DAT_145adb4f8;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145adb4f8 = flags;
        new (&DAT_145adb4f0) BSFixedString("PickNext");
        atexit(QPickNext_2_destroy_PickNextStr);
    }

    if (arEventName == DAT_145adb4f0)
    {
        // Q14: the size is unsigned; the cast keeps the comparison unsigned.
        if (static_cast<unsigned int>(Console_iCurrentPickIndex + 1) < Console_ConsolePickRefs.size)
        {
            ++Console_iCurrentPickIndex;
        }
        else
        {
            Console_iCurrentPickIndex = -1;
        }
    }
    else if (arEventName == UserEvents::QPickPrevious())
    {
        // Q14: compared with -1 itself, as the game does, not as a sign test.
        if (Console_iCurrentPickIndex <= -1)
        {
            Console_iCurrentPickIndex = Console_ConsolePickRefs.size - 1;
        }
        else
        {
            --Console_iCurrentPickIndex;
        }
    }
    else
    {
        return false;
    }

    // Q14: the size is unsigned; the cast keeps the comparison unsigned.
    if (Console_iCurrentPickIndex >= 0 && static_cast<unsigned int>(Console_iCurrentPickIndex) < Console_ConsolePickRefs.size)
    {
        SetCurrentPickREFR(Console_ConsolePickRefs[Console_iCurrentPickIndex]);
    }
    else
    {
        SetCurrentPickREFR(BSUntypedPointerHandle_hNull);
    }
    return true;
}
}   // namespace f4m_14125b230

// @f4 0x14125b3a0
// Console::Call   console.cpp:752
namespace f4m_14125b3b0 {
// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

class BSFixedString;

namespace Scaleform
{
    namespace GFx
    {
        class Movie;

        // src: Scaleform GFx 4 SDK (GFx::Value, 0x18 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_String = 6,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsString() const { return GetType() == VT_String; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

            void* pObjectInterface;   // 0x00
            ValueType Type;           // 0x08
            union ValueUnion
            {
                const char* pString;
                const char** pStringManaged;
                void* pData;
            } mValue;                 // 0x10
        };

        // src: Scaleform GFx 4 SDK (GFx::FunctionHandler)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;          // 0x00
                Movie* pMovie;           // 0x08
                Value* pThis;            // 0x10
                Value* pArgsWithThis;    // 0x18
                Value* pArgs;            // 0x20
                unsigned int ArgCount;   // 0x28
                void* pUserData;         // 0x30
            };

            virtual ~FunctionHandler();
            virtual void Call(const Params& params) = 0;
        };
    }
}

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

// src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings
{
    const BSFixedString& QConsole();
}

extern UIMessageQueue* DAT_1458d0ac8;   // the UI message queue singleton

// src: PC_PDB_2019 (Console: the console menu, its ActionScript callbacks)
class Console : public Scaleform::GFx::FunctionHandler
{
public:
    enum CallbackType
    {
        CALLBACK_EXECUTE_COMMAND = 0,
        CALLBACK_HIDE = 1
    };

    virtual void Call(const Params& params);

    static void ExecuteCommand(const char* apCommand);
};

// The console menu's ActionScript callbacks: runs an entered command, or closes the menu.
// src: PC_PDB_2019 0x14125b3b0
void Console::Call(const Params& params)
{
    switch (static_cast<CallbackType>(reinterpret_cast<uint64_t>(params.pUserData)))
    {
    case CALLBACK_EXECUTE_COMMAND:
        if (params.ArgCount == 1 && params.pArgs[0].IsString() && strlen(params.pArgs[0].GetString()) > 0)
            ExecuteCommand(params.pArgs[0].GetString());
        break;
    case CALLBACK_HIDE:
    {
        ScopedMemoryContext kContext(0x42);
        UIMessageQueue* pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QConsole(), UI_MESSAGE_HIDE);
        break;
    }
    }
}
}   // namespace f4m_14125b3b0

// @f4 0x14125bd30
// Console::ToggleOpenConsole   console.cpp:1740
namespace f4m_14125bd40 {
class BSFixedString;

enum UI_MESSAGE_TYPE {
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings {
const BSFixedString& QConsole();
}

// The UI and UIMessageQueue singleton instances.
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class Console {
public:
    static void ToggleOpenConsole();
};

// src: PC_PDB_2019 0x14125bd40
void Console::ToggleOpenConsole() {
    ScopedMemoryContext context(0x42);
    UI* pUI = DAT_1458d0898;
    bool bOpen = pUI->GetMenuOpen(InterfaceStrings::QConsole());
    UI_MESSAGE_TYPE eType = bOpen ? UI_MESSAGE_HIDE : UI_MESSAGE_SHOW;
    UIMessageQueue* pQueue = DAT_1458d0ac8;
    pQueue->AddMessage(InterfaceStrings::QConsole(), eType);
}
}   // namespace f4m_14125bd40

// @f4 0x14125bfb0
// Console::CalculateConsolePickRefs   console.cpp:1254
namespace f4m_14125bfc0 {
class BSFixedString;

extern const char *BSFixedString_QString(const BSFixedString *);
class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *data;
  const char *DisplayName() const {
    const char *p = BSFixedString_QString(this);
    return p && *p ? BSFixedString_QString(this) : "UNNAMED";
  }
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
  BSFixedString name;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
struct ScenePointer {
  NiAVObject *ptr;
  void operator=(NiAVObject *p) {
    NiAVObject *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiPick {
public:
  NiPick(unsigned, unsigned);
  ~NiPick();
  int m_ePickType, m_eSortType, m_eIntersectType, m_eCoordinateType;
  bool m_bFrontOnly;
  bool m_bObserveAppCullFlag;
  ScenePointer m_spRoot;
  struct Record {
    NiAVObject *object;
  };
  struct Results {
    void *allocator;
    Record **data;
    unsigned storageState[2];
    unsigned m_uiValidResults;
  } m_pickResults;
  Record *m_pLastAddedRecord;
  bool m_bReturnTexture, m_bReturnNormal, m_bReturnSmoothNormal, m_bReturnColor;
};
class NiCamera;
class BSSceneGraph {
public:
  char state[0x140];
  NiCamera *camera;
};
class SceneRoot {
public:
  char state[0x20];
  NiAVObject *root;
};
class UI;
class ConsoleLog;
class BSPortalGraph;
class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() : H() {}
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
  operator unsigned() const { return value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESForm {
public:
  virtual ~TESForm();
  char form[0x18];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  RefHandle GetHandle();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
struct Cursor {
  char state[0x24];
  long x, y;
};
struct CameraSettings {
  char viewState[0x168];
  float fov;
};
struct World {
  char worldState[0x128];
  NiAVObject **children;
  unsigned short capacity, limit;
  char graphState[0x238 - 0x134];
  BSPortalGraph *graph;
};
extern World *BSShaderManager_St;
extern Cursor *DAT_145a67210;
extern UI *DAT_1458d0898;
extern SceneRoot *tes_f;
extern CameraSettings *DAT_1458ceb28;
extern BSSceneGraph *Main_spWorldRoot;
extern unsigned DAT_146541f68, DAT_146541f6c, Console_iCurrentPickIndex;
extern ConsoleLog *DAT_1458e0ae0;
extern ScenePointer Console_spNonRefPick3D;
extern const BSFixedString &InterfaceStrings_QConsole();
extern bool UI_GetMenuOpen(UI *, const BSFixedString &);
extern void BSShaderUtil_SetCameraFOV(BSSceneGraph *, float, bool, NiCamera *, bool);
extern bool NiCamera_WindowPointToRay(const NiCamera *, long, long, NiPoint3 &, NiPoint3 &,
                          float, float);
extern bool NiPick_PickObjects(NiPick *, const NiPoint3 &, const NiPoint3 &, bool);
extern unsigned BSPortalGraph_GetAlwaysRenderArrayCount(const BSPortalGraph *);
extern NiAVObject *BSPortalGraph_GetAlwaysRenderAt(const BSPortalGraph *, unsigned);
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *);
extern NiAVObject *BSFadeNode_FindParentFadeNode(NiAVObject *);

extern void ConsoleLog_PrintLine(ConsoleLog *, const char *, ...);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *, void *, void *, unsigned, unsigned,
                          unsigned);
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
struct HandleAllocatorFunctor {
  const void **vtable;
  BSTArrayHeapAllocator *allocator;
  HandleAllocatorFunctor(BSTArrayHeapAllocator *p)
      : vtable(DAT_142c4a948), allocator(p) {}
  ~HandleAllocatorFunctor() throw() { vtable = DAT_142c496c8; }
};

class HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  HandleArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~HandleArray() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void Append(const RefHandle &handle) {
    unsigned index;
    {
      HandleAllocatorFunctor f(this);
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                               capacity, sizeof(handle));
    }
    if (index != -1)
      new (static_cast<RefHandle *>(data) + index) RefHandle(handle);
  }
  bool Find(const RefHandle &key, int &index) const {
    index = -1;
    bool found = false;
    if (!size)
      index = 0;
    else {
      int lo = 0, hi = size - 1;
      while (lo <= hi && index == -1) {
        unsigned middle = lo + ((hi - lo) >> 1);
        const RefHandle &value = static_cast<RefHandle *>(data)[middle];
        if (key <= value) {
          if (value > key)
            hi = middle - 1;
          else {
            index = middle;
            found = true;
          }
        } else
          lo = middle + 1;
      }
      if (index == -1)
        index = lo;
    }
    return found;
  }
  int FindIndex(const RefHandle &key) const {
    int index;
    return Find(key, index) ? index : -1;
  }
  void InsertSorted(const RefHandle &key) {
    int index;
    Find(key, index);
    if (index != -1) {
      bool ok;
      {
        HandleAllocatorFunctor f(this);
        ok = BSTArrayBase_InsertUninitialized(this, &f, data, capacity, index, 4);
      }
      if (ok)
        new (static_cast<RefHandle *>(data) + (unsigned)index) RefHandle(key);
    }
  }
};
extern HandleArray Console_ConsolePickRefs;
class Console {
public:
  static void CalculateConsolePickRefs();
};
// src: PC_PDB_2019 0x14125bfc0
void Console::CalculateConsolePickRefs() {

  if (!tes_f)
    return;
  NiPick activatePick(0, 8);
  activatePick.m_bObserveAppCullFlag = true;
  activatePick.m_spRoot = tes_f->root;
  activatePick.m_eSortType = 0;
  UI *ui = DAT_1458d0898;
  bool open = UI_GetMenuOpen(ui, InterfaceStrings_QConsole());
  BSShaderUtil_SetCameraFOV(Main_spWorldRoot, DAT_1458ceb28->fov, false, 0, false);
  unsigned height = DAT_146541f6c, width = DAT_146541f68;
  NiPoint3 origin, dir;
  long x, y;
  if (open) {
    x = DAT_145a67210->x;
    y = DAT_145a67210->y;
  } else {
    x = width / 2;
    y = height / 2;
  }
  NiCamera_WindowPointToRay(Main_spWorldRoot->camera, x, y, origin, dir, (float)width,
                (float)height);
  Console_ConsolePickRefs.Clear();
  Console_iCurrentPickIndex = 0;
  Console_spNonRefPick3D = 0;
  HandleArray addedPicks;
  NiPick_PickObjects(&activatePick, origin, dir, false);
  if (BSShaderManager_St->graph) {
    NiAVObject *old = activatePick.m_spRoot.ptr;
    unsigned count = BSPortalGraph_GetAlwaysRenderArrayCount(BSShaderManager_St->graph);
    World *world = BSShaderManager_St;
    for (unsigned i = 0; i < count; ++i) {
      activatePick.m_spRoot = BSPortalGraph_GetAlwaysRenderAt(world->graph, i);
      NiPick_PickObjects(&activatePick, origin, dir, true);
    }
    for (unsigned i = 0; i < world->limit; ++i) {
      NiAVObject *object = world->children[i];
      if (object &&
          (object->name.data == BSFixedString("MultiBoundNode Node").data ||
           object->name.data == BSFixedString("Portal-shared Node").data)) {
        activatePick.m_spRoot = object;
        NiPick_PickObjects(&activatePick, origin, dir, true);
      }
    }
    activatePick.m_spRoot = old;
  }
  if (activatePick.m_pickResults.m_uiValidResults) {
    for (unsigned i = 0; i < activatePick.m_pickResults.m_uiValidResults; ++i) {
      NiAVObject *object = activatePick.m_pickResults.data[i]->object;
      if (!object)
        continue;
      if (TESObjectREFR *found = TESObjectREFR_FindReferenceFor3D(object)) {
        NiPointer<TESObjectREFR> ref(found);

        RefHandle hrefr = ref->GetHandle();
        if (hrefr && addedPicks.FindIndex(hrefr) == -1) {
          Console_ConsolePickRefs.Append(hrefr);
          addedPicks.InsertSorted(hrefr);
        }

      } else if (!i) {
        NiAVObject *fade = BSFadeNode_FindParentFadeNode(object);
        if (fade) {
          ConsoleLog_PrintLine(DAT_1458e0ae0,
                        "Picked Non Ref AV Object: '%s' under fade node '%s'",
                        object->name.DisplayName(), fade->name.DisplayName());
        } else {
          const char *name = BSFixedString_QString(&object->name);
          ConsoleLog_PrintLine(DAT_1458e0ae0, "Picked Non Ref AV Object: '%s'",
                        name && *name ? "UNNAMED"
                                      : BSFixedString_QString(&object->name));
        }
        Console_spNonRefPick3D = fade ? fade : object;
      }
    }
  }
}
}   // namespace f4m_14125bfc0

// @f4 0x14125c660
// Console::DisplayRef   console.cpp:1410
namespace f4m_14125c670 {
class AIProcess;
class NiColorA;
class PlayerCharacter;
class TESObjectCELL;
class TESKey;
struct DoorTeleportData;
struct REFR_LOCK;
struct BSExtraData;

extern const char DAT_142c59088[];
extern const char DAT_142ce28b4[];
extern const char DAT_142d85fb8[];
extern const char DAT_142d85fd8[];
extern const char DAT_142d85ff0[];
extern const char DAT_142d86020[];
extern const char DAT_142d86030[];
extern const char DAT_142d86040[];
extern const char DAT_142d86068[];
extern const char DAT_142d86088[];
extern const char DAT_142d860a0[];
extern const char DAT_142d860b0[];
extern const char DAT_142d860c0[];
extern const char DAT_142d860d0[];
extern const char DAT_142d860e0[];
extern const char DAT_142d86100[];
extern const char DAT_142d86110[];
extern const char DAT_142d86120[];
extern const char DAT_142d8612c[];
extern const char DAT_142d86138[];
extern const char DAT_142d86150[];
extern const float RAD_TO_DEG;
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
extern BSSpinLock ExtraPromotedRef_Lock;
extern PlayerCharacter* pPlayer;
extern int ilastLoc;
extern unsigned int DAT_146541f68;
extern bool DebugText_bFullHelp;

extern SettingT<GameSettingCollection>* pLockLevelNames[];

class DebugText {
public:
    static DebugText* Instance(bool create);
    static float GetDebugTextFontHeight();
    void DeleteAllDebugText();
    int Print(const char* text, float x, float y, int alignment, int id,
              float duration, int flags, const NiColorA* color);
};

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

struct ReadExtraDataLock {
    BSReadWriteLock* lock;
    explicit ReadExtraDataLock(BSReadWriteLock& target) : lock(&target)
    {
        lock->LockForRead();
    }
    ~ReadExtraDataLock()
    {
        if (lock)
            lock->UnlockRead();
    }
};

struct BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
struct ExtraDataList {
    short GetCount() const;

    unsigned int refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};
template<class T> struct BSTSmartPointer {
    T* pPtr;
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
};
struct BSExtraData {
    virtual ~BSExtraData();
    BSExtraData* next;
    unsigned short flags;
};
struct ExtraTimeLeft : BSExtraData {
    float fTime;
};
struct PromotedRefOwners : BSTArrayHeapAllocator, BSTArrayBase {};
struct ExtraPromotedRef : BSExtraData {
    PromotedRefOwners owners;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const BSTSmartPointer<ExtraDataList>& GetExtraList() const { return spExtraList; }

    unsigned char referenceInterfaces[0x88];
    TESObjectCELL* pParentCell;
    NiPoint3 angles;
    float anglePadding;
    NiPoint3 location;
    float locationPadding;
    TESForm* baseObject;
    unsigned char referenceDataPadding[8];
    void* loadedData;
    void* inventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short refScale;
    unsigned char modelState;
    bool predestroyed;
};

struct ActorState {
    struct Vtable {
        void (*movementStateMethods[36])();
        int (*DoGetSitSleepState)(const ActorState*);
    };
    const Vtable* vtable;
    unsigned int movementFlags;
    unsigned int actionFlags;
    int GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }
};
class Actor : public TESObjectREFR {
public:
    static const Actor* FromReference(const TESObjectREFR* ref)
    {
        enum { ActorForm = 0x41 };
        // Q14: Select the form address before converting it to the actor type.
        const void* actor = ref->cFormType == ActorForm ? static_cast<const void*>(ref) : 0;
        return static_cast<const Actor*>(actor);
    }

    unsigned char magicTarget[0x18];
    ActorState movementState;
    unsigned char eventInterfaces[0x1c8];
    AIProcess* pCurrentProcess;
};

class TESFullName : public BaseFormComponent {
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    void* fullName;
};
class TESObjectCELL : public TESForm, public TESFullName {};
class TESKey : public TESForm {
public:
    unsigned char boundObjectData[0x48];
    TESFullName name;
};

struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};
struct RefHandle {
    unsigned int value;
};
struct DoorTeleportData {
    TESObjectCELL* pTransitionCell;
    RefHandle hLinkedDoor;
};
template<class T> class NiPointer {
public:
    T* m_pObject;
};
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const RefHandle*, NiPointer<TESObjectREFR>&);

struct ResolvedReference {
    TESObjectREFR* object;
    ResolvedReference(const RefHandle* handle, NiPointer<TESObjectREFR>& resolved)
    {
        resolved.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(handle, resolved);
        object = resolved.m_pObject;
    }
    ~ResolvedReference()
    {
        if (object)
            object->BSHandleRefObject::DecRefCount();
    }
};

class BSString {
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSString()
    {
        char* buffer = pString;
        if (buffer)
            MemoryManager::Instance().Deallocate(buffer, false);
    }
    const char* c_str() const { return pString ? pString : ""; }
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
struct PromotionDisplay {
    bool& first;
    BSString& text;
};

extern "C" {
    bool BSStringT_Set(BSString*, const char*, unsigned int);
    BSExtraData* TESObjectREFR_GetExtraData(TESObjectREFR*, unsigned char);
    BSString& BSStringT_op_add(BSString*, const char*);
    int BSStringT_SPrintF(BSString*, const char*, ...);
    BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList*, unsigned char);
    BSExtraData* ExtraDataList_GetPersistentCell(const ExtraDataList*);
    int REFR_LOCK_GetLockLevel(const REFR_LOCK*, const TESObjectREFR*);
    TESObjectCELL* DoorTeleportData_GetTeleportCell(const DoorTeleportData*);
    bool TESObjectREFR_GetRefPersists(const TESObjectREFR*);
    bool TESObjectREFR_GetPermanentlyPersistent(const TESObjectREFR*);
    int TESObjectREFR_GetActionFlag(const TESObjectREFR*);
    const char* TESObjectREFR_GetBaseFullName(const TESObjectREFR*);
    bool TESObjectREFR_IsFurniture(const TESObjectREFR*);
    TESForm* TESObjectREFR_GetOwner(const TESObjectREFR*);
    int TESObjectREFR_GetValue(const TESObjectREFR*);
    DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);
    REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR*);
    const RefHandle* AIProcess_GetCurrentFurniture(const AIProcess*, RefHandle*);
    unsigned int AIProcess_GetFurnitureIndex(const AIProcess*);
    bool PlayerCharacter_IsFriendAnOwner(const PlayerCharacter*, const TESForm*, int);
    bool BSTArray_ForEach(const PromotedRefOwners*, const PromotionDisplay&);
}

class Console {
public:
    void DisplayRef(NiPointer<TESObjectREFR>& aspREFR);
};

// src: PC_PDB_2019 0x14125c670
void Console::DisplayRef(NiPointer<TESObjectREFR>& aspREFR)
{
    enum { FactionForm = 0x0e, TimeLeft = 0x27, PromotedRef = 0x8c };
    enum { UseDefault = 1, Activate = 2, Open = 4, OpenByDefault = 8 };

    const int lineHeight = static_cast<int>(DebugText::GetDebugTextFontHeight());
    const int top = iDebugTextTopBottomOffset.uValue.i;
    int y = top + 30;
    const float x = static_cast<float>(static_cast<int64_t>(DAT_146541f68)) * 0.5f;
    DebugText::Instance(true)->DeleteAllDebugText();

    if (aspREFR.m_pObject) {
        BSString text;
        DebugText::Instance(true)->Print("", x, static_cast<float>(top), 2, -1, -1.0f, 0, 0);

        if (DebugText_bFullHelp) {
            NiPointer<TESObjectREFR> occupiedReference;
            NiPointer<TESObjectREFR> seatedReference;
            NiPointer<TESObjectREFR> linkedDoorReference;
            const Actor* actor = Actor::FromReference(aspREFR.m_pObject);
            if (actor && actor->pCurrentProcess) {
                RefHandle handle;
                ResolvedReference furniture(AIProcess_GetCurrentFurniture(actor->pCurrentProcess, &handle), occupiedReference);
                if (furniture.object) {
                    const unsigned int formID = furniture.object->iFormID;
                    BSStringT_SPrintF(&text, DAT_142d85fb8, furniture.object->GetFormEditorID(), formID);
                }
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (TESObjectREFR_GetOwner(aspREFR.m_pObject)) {
                TESForm* owner = TESObjectREFR_GetOwner(aspREFR.m_pObject);
                const unsigned int formID = owner->iFormID;
                BSStringT_SPrintF(&text, DAT_142d85fd8, owner->GetFormEditorID(), formID);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
                if (owner->cFormType == FactionForm) {
                    PlayerCharacter* player = pPlayer;
                    const int value = TESObjectREFR_GetValue(aspREFR.m_pObject);
                    if (PlayerCharacter_IsFriendAnOwner(player, owner, value)) {
                        const unsigned int factionID = owner->iFormID;
                        BSStringT_SPrintF(&text, DAT_142d85ff0, owner->GetFormEditorID(), factionID);
                        DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                        y += lineHeight;
                    }
                }
            }

            if (aspREFR.m_pObject->GetExtraList()->GetCount() != 1) {
                BSStringT_SPrintF(&text, DAT_142d86020, aspREFR.m_pObject->GetExtraList()->GetCount());
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const ExtraTimeLeft* timer;
            {
                ExtraDataList* extras = aspREFR.m_pObject->spExtraList.get();
                ReadExtraDataLock readLock(extras->ExtraRWLock);
                timer = static_cast<const ExtraTimeLeft*>(BaseExtraList_GetExtraData(&extras->ExtraData, TimeLeft));
            }
            if (timer) {
                BSStringT_SPrintF(&text, DAT_142d86030, timer->fTime);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const Actor* seated = static_cast<const Actor*>(aspREFR.m_pObject);
            if (Actor::FromReference(aspREFR.m_pObject) && seated->movementState.GetSitSleepState()) {
                RefHandle current;
                if (AIProcess_GetCurrentFurniture(seated->pCurrentProcess, &current)->value == 0) {
                    BSStringT_SPrintF(&text, DAT_142d86040, AIProcess_GetFurnitureIndex(seated->pCurrentProcess));
                } else {
                    RefHandle handle;
                    ResolvedReference furniture(AIProcess_GetCurrentFurniture(seated->pCurrentProcess, &handle), seatedReference);
                    if (furniture.object) {
                        const unsigned int formID = furniture.object->iFormID;
                        const unsigned int index = AIProcess_GetFurnitureIndex(seated->pCurrentProcess);
                        BSStringT_SPrintF(&text, DAT_142d86068, furniture.object->GetFormEditorID(), formID, index);
                        DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                        y += lineHeight;
                    }
                }
            }

            if (TESObjectREFR_IsFurniture(aspREFR.m_pObject)) {
                BSStringT_SPrintF(&text, DAT_142d86088, static_cast<int>(RAD_TO_DEG * aspREFR.m_pObject->angles.z));
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (TESObjectREFR_GetLock(aspREFR.m_pObject)) {
                REFR_LOCK* lock = TESObjectREFR_GetLock(aspREFR.m_pObject);
                const bool locked = (lock->cFlags & 1) != 0;
                const Setting& level = *pLockLevelNames[REFR_LOCK_GetLockLevel(lock, aspREFR.m_pObject)];
                const char* status = locked ? DAT_142ce28b4 : DAT_142d860a0;
                BSStringT_SPrintF(&text, DAT_142d860b0, level.uValue.str, status);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
                if (lock->pKey) {
                    BSStringT_SPrintF(&text, DAT_142d860c0, lock->pKey->name.GetFullName());
                    DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                    y += lineHeight;
                }
            }

            if (TESObjectREFR_GetTeleport(aspREFR.m_pObject)) {
                DoorTeleportData* teleport = TESObjectREFR_GetTeleport(aspREFR.m_pObject);
                TESObjectCELL* cell = DoorTeleportData_GetTeleportCell(teleport);
                RefHandle handle = teleport->hLinkedDoor;
                ResolvedReference door(&handle, linkedDoorReference);
                const char* cellName = "Unknown";
                const char* doorName = cellName;
                if (cell && cell->GetFullName())
                    cellName = cell->GetFullName();
                else if (door.object && ExtraDataList_GetPersistentCell(door.object->spExtraList.get()))
                    cellName = DAT_142d860d0;
                if (door.object && TESObjectREFR_GetBaseFullName(door.object))
                    doorName = TESObjectREFR_GetBaseFullName(door.object);
                BSStringT_SPrintF(&text, DAT_142d860e0, cellName, doorName);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const int action = TESObjectREFR_GetActionFlag(aspREFR.m_pObject);
            if (action) {
                char message[256];
                strcpy_s(message, sizeof(message), DAT_142d86100);
                if (action & UseDefault)
                    strcat_s(message, sizeof(message), DAT_142d86110);
                if (action & Activate)
                    strcat_s(message, sizeof(message), DAT_142d86120);
                if (action & Open)
                    strcat_s(message, sizeof(message), DAT_142d8612c);
                if (action & OpenByDefault)
                    strcat_s(message, sizeof(message), DAT_142d86138);
                BSStringT_SPrintF(&text, message);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (TESObjectREFR_GetRefPersists(aspREFR.m_pObject) && !TESObjectREFR_GetPermanentlyPersistent(aspREFR.m_pObject)) {
                BSStringT_Set(&text, DAT_142d86150, 0);
                ExtraPromotedRef* promoted = static_cast<ExtraPromotedRef*>(TESObjectREFR_GetExtraData(aspREFR.m_pObject, PromotedRef));
                if (promoted && promoted->owners.size > 0) {
                    bool first = true;
                    PromotionDisplay display = {first, text};
                    ExtraPromotedRef_Lock.Lock();
                    BSTArray_ForEach(&promoted->owners, display);
                    ExtraPromotedRef_Lock.Unlock();
                } else {
                    BSStringT_op_add(&text, DAT_142c59088);
                }
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }
        }
    } else {
        DebugText::Instance(true)->Print("", x, static_cast<float>(iDebugTextTopBottomOffset.uValue.i), 2, -1, -1.0f, 0, 0);
    }

    const int lastY = y;
    for (; y < ilastLoc; y += lineHeight)
        DebugText::Instance(true)->Print("", x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
    ilastLoc = lastY;
}
}   // namespace f4m_14125c670

// @f4 0x14125d2a0
// Console::SetCurrentPickREFR   console.cpp:1651
namespace f4m_14125d2b0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }
    bool operator==(const BSUntypedPointerHandle& aRhs) const { return iBits == aRhs.iBits; }

    unsigned int iBits;   // 0x0
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiAVObject;

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r;   // 0x0
    float g;   // 0x4
    float b;   // 0x8
    float a;   // 0xc
};

// TESObjectREFR with the vtable slots this function calls (the shared header does not model them).
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual91();
    virtual void UnknownVirtual92();
    virtual void UnknownVirtual93();
    virtual void UnknownVirtual94();
    virtual void UnknownVirtual95();
    virtual void UnknownVirtual96();
    virtual void UnknownVirtual97();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtual99();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void Set3D(NiAVObject* apNew3D, bool abQueue3DTasks);   // slot 136 (+0x440)
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual NiAVObject* Get3D() const;                            // slot 140 (+0x460)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;          // slot 139 (+0x458)

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool HasGameFlag() const { return sInGameFormFlags & 1; }
    bool GetPermanentlyPersistent() const;
};

bool TESObjectREFR_GetRefPersists(const TESObjectREFR* apRef);   // TESObjectREFR::GetPersistFlagValue

class HandleManager;
struct HandleEntry
{
    unsigned int uiBits;          // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;   // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TaskQueueInterface
{
public:
    void QueueTintScenegraph(NiAVObject* apObject, const NiColorA& aColor);
};

int FormatTextBuffer(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);

namespace Scaleform {
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

private:
    int RefCount;
};

namespace GFx {
class FunctionHandler : public RefCountImplCore {};

class Value
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeString = 6, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
    };

    Value(const char* apString) : pObjectInterface(0), Type(TypeString) { mValue.pString = apString; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { const char* pString; void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler {};
class SWFToCodeFunctionHandler : public BSGFxFunctionHandler {};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value MenuObj;   // 0x20
};

class GameMenuBase : public IMenu {};

class Console : public GameMenuBase
{
public:
    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR);
    void DisplayRef(NiPointer<TESObjectREFR>& asprefr);
};

extern BSPointerHandle<TESObjectREFR> Console_hPickRef;   // the current pick handle
extern TaskQueueInterface* TaskQueueInterface_pInstance;              // the task queue
extern unsigned int DAT_143805880;
extern unsigned char DAT_143805881;
extern unsigned short DAT_143805882;
extern unsigned char DAT_143805883;                     // the pick tint color, 0xAABBGGRR
extern float DAT_142c5b73c;                            // 1/255
extern const char DAT_142c4bb83[];                     // ""
extern const char DAT_142d86160[];
extern const char DAT_142d86174[];

void ConsolePrint(const char* apFormat, ...);

// Q14: DisplayRef (3 KB in the game) is defined ahead of SetCurrentPickREFR in Console.cpp. The compiler uses what it
// learned from that body: DisplayRef only reads asprefr, so sprefr is not reloaded after the call. This stand-in keeps
// those two facts (same unit, too large to inline, reads asprefr only); it is not the game's body.
void Console::DisplayRef(NiPointer<TESObjectREFR>& asprefr)
{
    TESObjectREFR* pRef = asprefr;
    if (!pRef)
        return;
    ConsolePrint("EditorID: %s", pRef->GetFormEditorID());
    ConsolePrint("FormID: %08x", pRef->GetFormID());
    ConsolePrint("Flags: %08x", pRef->iFormFlags);
    ConsolePrint("Deleted: %d", pRef->IsDeleted());
    ConsolePrint("Persistent: %d", TESObjectREFR_GetRefPersists(pRef));
    ConsolePrint("Permanently persistent: %d", pRef->GetPermanentlyPersistent());
    ConsolePrint("3D: %p", pRef->Get3D());
    ConsolePrint("First person 3D: %p", pRef->Get3D(true));
}

// src: PC_PDB_2019 0x14125d2b0
void Console::SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR)
{
    if (ahREFR == Console_hPickRef)
        return;

    NiPointer<TESObjectREFR> sppreviousRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Console_hPickRef, sppreviousRef);
    if (sppreviousRef && sppreviousRef->Get3D())
    {
        TaskQueueInterface* queue = TaskQueueInterface_pInstance;
        queue->QueueTintScenegraph(sppreviousRef->Get3D(), NiColorA(0.0f, 0.0f, 0.0f, 0.0f));
    }

    Console_hPickRef = ahREFR;
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahREFR, sprefr);

    char crefName[260];
    TESObjectREFR* pSelected = sprefr;
    if (pSelected)
    {
        if (pSelected->Get3D() && DAT_143805880)
        {
            TaskQueueInterface* queue = TaskQueueInterface_pInstance;
            NiColorA color((DAT_143805880 & 0xff) * DAT_142c5b73c, DAT_143805881 * DAT_142c5b73c,
                (DAT_143805882 & 0xff) * DAT_142c5b73c, DAT_143805883 * DAT_142c5b73c);
            queue->QueueTintScenegraph(sprefr->Get3D(), color);
        }

        char pepic[8];
        memset(pepic, 0, sizeof(pepic));
        FormatTextBuffer(crefName, sizeof(crefName), "'%s' (%08x)%s%s%s%s", pSelected->GetFormEditorID(), pSelected->GetFormID(),
            pepic, pSelected->IsDeleted() ? DAT_142d86174 : DAT_142c4bb83,
            TESObjectREFR_GetRefPersists(pSelected) ? (pSelected->GetPermanentlyPersistent() ? "[EP]" : "[PP]") : DAT_142c4bb83,
            pSelected->HasGameFlag() ? DAT_142d86160 : DAT_142c4bb83);
    }
    else
    {
        crefName[0] = '\0';
    }

    MenuObj.SetMember("currentSelection", Scaleform::GFx::Value(crefName));
    DisplayRef(sprefr);
}








}   // namespace f4m_14125d2b0

// @f4 0x14125eb70
// `anonymous namespace'::ProcessCommand   console.cpp:526
namespace f4m_14125eb80 {
namespace BSStringUtilities
{
    bool IsWhitespace(char acChar);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class UI
{
public:
    static UI* GetSingleton();
    bool GetMenuOpen(const BSFixedString& arMenu);
};

namespace InterfaceStrings
{
    const BSFixedString& QConsole();
}

class CommandExecutor
{
public:
    virtual ~CommandExecutor();
    virtual void unknown008();
    virtual bool unknown010();
    virtual void unknown018();
    virtual bool unknown020(const char* apCommand);
};

namespace
{
    class ConsoleMacro
    {
    public:
        ConsoleMacro(const char* apName, const char* apReplacement, bool bDefault);
        ~ConsoleMacro();
        ConsoleMacro& operator=(const ConsoleMacro& arOther);

        // Q14: explicit default-init local preserves the pre-coalescing copy lifetime in the search and print loops
        const char* QName() const { const char* pRet = ""; if (name) pRet = name; return pRet; }
        const char* QReplacement() const { const char* pRet = ""; if (replacement) pRet = replacement; return pRet; }
        bool QDefault() const { return bDefault; }

        const char* name;
        uint64_t unk08;
        const char* replacement;
        uint64_t unk18;
        uint64_t unk20;
        bool unk28;
        bool bDefault;
    };

    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apName, const char* apCommand, bool bDefault);
        ~ConsoleHotkey();
        ConsoleHotkey& operator=(const ConsoleHotkey& arOther);

        const char* QName() const { const char* pRet = ""; if (name) pRet = name; return pRet; }
        const char* QCommand() const { const char* pRet = ""; if (command) pRet = command; return pRet; }
        bool QDefault() const { return bDefault; }

        const char* name;
        uint64_t unk08;
        const char* command;
        uint64_t unk18;
        int32_t unk20;
        int32_t buttonID;
        int32_t unk28;
        bool bDefault;
    };

    void ReadConsoleFiles(const char* apFileName);
    void WriteConsoleFile(const char* apFileName);
    unsigned int ProcessMacros(const char* apInput, char* apOutput, unsigned int auiOutputSize);
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add();
    void Remove(unsigned int auiIndex, unsigned int auiCount);
    T& operator[](unsigned int auiIndex) { return reinterpret_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return reinterpret_cast<const T*>(this->data)[auiIndex]; }
};

// Q14: generic linear search over BSTArray matching the unit's kept Find instances
template<class T, class Functor, class Allocator, class Value>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const Value& aValue, unsigned int auiStart, const Functor& arFunctor)
{
    unsigned int uiSize = arArray.size;
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], aValue))
            uiIndex = i;
    }
    return uiIndex;
}

// Q14: stand-in functors for the unit's out-of-line sort lambdas
class lambda_6eb8d34415857f5079bd5827ee92403f
{
public:
    int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const;
};

class lambda_56de112c0f2b8899963f6631f29c7f23
{
public:
    int operator()(const ConsoleHotkey& arLeft, const ConsoleHotkey& arRight) const;
};

extern ConsoleLog* DAT_1458e0ae0;
extern UI* DAT_1458d0898;
// Q14: inline singleton accessor matching BSTSingletonSDM<UI>
inline UI* UI::GetSingleton() { return DAT_1458d0898; }
extern CommandExecutor* Console_pVMBridge;
extern const char* DAT_143805898;
extern const char* DAT_143805788[3];
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> DAT_145adb450;
extern BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> DAT_145adb468;

extern unsigned int ArrayPartitionRecursive_f(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern void ArrayQuickSortRecursive_f(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern unsigned int ArrayPartitionRecursive_2(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern void ArrayQuickSortRecursive_2(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);

// Q14: forwarders binding the out-of-line sort template instances to their addresses
inline unsigned int ArrayPartitionRecursive(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_6eb8d34415857f5079bd5827ee92403f& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    return ArrayPartitionRecursive_f(arArray, &arFunctor, auiStart, auiEnd);
}

inline void ArrayQuickSortRecursive(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_6eb8d34415857f5079bd5827ee92403f& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    ArrayQuickSortRecursive_f(arArray, &arFunctor, auiStart, auiEnd);
}

inline unsigned int ArrayPartitionRecursive(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_56de112c0f2b8899963f6631f29c7f23& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    return ArrayPartitionRecursive_2(arArray, &arFunctor, auiStart, auiEnd);
}

inline void ArrayQuickSortRecursive(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_56de112c0f2b8899963f6631f29c7f23& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    ArrayQuickSortRecursive_2(arArray, &arFunctor, auiStart, auiEnd);
}

// @f4-second-body 0x141260b10
template<class T, class Functor>
void QuickSort(BSTArray<T, BSTArrayHeapAllocator>& arArray, const Functor& arFunctor)
{
    if (arArray.size > 1)
    {
        uint32_t uiLast = arArray.size - 1;
        if (uiLast != 0)
        {
            uint32_t uiPivot = ArrayPartitionRecursive(arArray, arFunctor, 0, uiLast);
            if (uiPivot != 0)
                ArrayQuickSortRecursive(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive(arArray, arFunctor, uiPivot + 1, uiLast);
        }
    }
}

namespace
{
    // Q14: stand-in functors for the unit's name-comparison lambdas
    struct MacroNameMatches
    {
        bool operator()(const ConsoleMacro& arMacro, const char* const& apMacroName) const
        {
            return _stricmp(arMacro.QName(), apMacroName) == 0;
        }
    };

    struct HotkeyNameMatches
    {
        bool operator()(const ConsoleHotkey& arHotkey, const char* const& apHotkeyName) const
        {
            return _stricmp(arHotkey.QName(), apHotkeyName) == 0;
        }
    };

    // Q14: FindMacro and FindHotkey inline wrappers matching the unit's kept copies
    inline unsigned int FindMacro(const char* apName)
    {
        return Find(DAT_145adb450, apName, 0, MacroNameMatches());
    }

    inline unsigned int FindHotkey(const char* apName)
    {
        return Find(DAT_145adb468, apName, 0, HotkeyNameMatches());
    }

    // @f4-second-body 0x14125d710
    inline bool GetNextWord(const char*& apInput, char* apBuffer, const char* apDelimiters, const char* apEnd, bool bSkipWhitespace)
    {
        while (bSkipWhitespace && BSStringUtilities::IsWhitespace(*apInput))
            ++apInput;

        const char* pEnd = strpbrk(apInput, apDelimiters);
        if (apEnd && (apEnd < pEnd || !pEnd))
            pEnd = apEnd;

        int iLength = pEnd ? static_cast<int>(pEnd - apInput) : static_cast<int>(strlen(apInput));
        if (iLength > 0x3ff)
            iLength = 0x3ff;
        else if (iLength < 0)
            iLength = 0;

        strncpy_s(apBuffer, static_cast<size_t>(iLength) + 1, apInput, iLength);
        apBuffer[iLength] = '\0';

        apInput = pEnd ? pEnd + 1 : apInput + iLength;

        // Q14: conditional form keeps the game's register assignment in ProcessCommand
        return pEnd != 0 ? true : iLength > 0;
    }

    // src: PC_PDB_2019 0x14125eb80
    bool ProcessCommand(const char* apInput, char* apOutput, unsigned int auiOutputSize)
    {
        *apOutput = '\0';

        bool bNotPrefix = true;
        for (unsigned int uiPrefix = 0; uiPrefix < 3 && bNotPrefix; ++uiPrefix)
            bNotPrefix = _strnicmp(apInput, DAT_143805788[uiPrefix], strlen(DAT_143805788[uiPrefix])) != 0;

        if (bNotPrefix)
        {
            if (_strnicmp(apInput, "reload console", 14) == 0)
            {
                ReadConsoleFiles(apInput + 14);
            }
            else if (_strnicmp(apInput, "macro", 5) == 0)
            {
                char pmacro[1024];

                apInput += 5;
                while (BSStringUtilities::IsWhitespace(*apInput))
                    ++apInput;

                if (GetNextWord(apInput, pmacro, " ", 0, true))
                {
                    unsigned int iIndex = FindMacro(pmacro);

                    if (apInput && *apInput != '\0')
                    {
                        const char* apOld = "";
                        if (iIndex != -1 && DAT_145adb450[iIndex].replacement)
                            apOld = DAT_145adb450[iIndex].replacement;

                        DAT_1458e0ae0->PrintLine(iIndex == -1 ? "Macro '%s' for '%s' added" : "Macro '%s' for '%s' added to replace '%s'", pmacro, apInput, apOld);

                        if (iIndex == -1)
                            iIndex = DAT_145adb450.Add();

                        ConsoleMacro* pMacro = reinterpret_cast<ConsoleMacro*>(DAT_145adb450.data);
                        pMacro[iIndex] = ConsoleMacro(pmacro, apInput, false);
                    }
                    else if (iIndex != -1)
                    {
                        DAT_145adb450.Remove(iIndex, 1);
                        DAT_1458e0ae0->PrintLine("Macro '%s' removed", pmacro);
                    }

                    QuickSort(DAT_145adb450, lambda_6eb8d34415857f5079bd5827ee92403f());
                    WriteConsoleFile(DAT_143805898);
                }
                else
                {
                    for (unsigned int i = 0; i < DAT_145adb450.size; ++i)
                    {
                        DAT_1458e0ae0->PrintLine("%s%s = %s%s",
                            DAT_145adb450[i].QDefault() ? "* " : "",
                            DAT_145adb450[i].QName(),
                            DAT_145adb450[i].QReplacement(),
                            DAT_145adb450[i].QDefault() ? " *" : "");
                    }
                }
            }
            else if (_strnicmp(apInput, "hotkey", 6) == 0)
            {
                char photkey[1024];

                apInput += 6;
                while (BSStringUtilities::IsWhitespace(*apInput))
                    ++apInput;

                if (GetNextWord(apInput, photkey, " ", 0, true))
                {
                    unsigned int iIndex = FindHotkey(photkey);

                    if (apInput && *apInput != '\0')
                    {
                        ConsoleHotkey hotKey(photkey, apInput, false);
                        if (hotKey.buttonID != -1)
                        {
                            const char* apOld = "";
                            if (iIndex != -1 && DAT_145adb468[iIndex].command)
                                apOld = DAT_145adb468[iIndex].command;

                            DAT_1458e0ae0->PrintLine(iIndex == -1 ? "Hotkey '%s' for '%s' added" : "Hotkey '%s' for '%s' added to replace '%s'", photkey, apInput, apOld);

                            if (iIndex == -1)
                                iIndex = DAT_145adb468.Add();

                            DAT_145adb468[iIndex] = hotKey;
                        }
                        else
                        {
                            DAT_1458e0ae0->PrintLine("'%s' is not a valid hotkey", photkey);
                        }
                    }
                    else if (iIndex != -1)
                    {
                        DAT_145adb468.Remove(iIndex, 1);
                        DAT_1458e0ae0->PrintLine("Hotkey '%s' removed", photkey);
                    }

                    QuickSort(DAT_145adb468, lambda_56de112c0f2b8899963f6631f29c7f23());
                    WriteConsoleFile(DAT_143805898);
                }
                else
                {
                    for (unsigned int i = 0; i < DAT_145adb468.size; ++i)
                    {
                        DAT_1458e0ae0->PrintLine("%s%s = %s%s",
                            DAT_145adb468[i].QDefault() ? "* " : "",
                            DAT_145adb468[i].QName(),
                            DAT_145adb468[i].QCommand(),
                            DAT_145adb468[i].QDefault() ? " *" : "");
                    }
                }
            }
            else if (Console_pVMBridge == 0 || !Console_pVMBridge->unknown010())
            {
                char input[1024];
                memset(input, 0, sizeof(input));

                unsigned int uiCount = 0;
                bool bContinue = true;
                while (bContinue)
                {
                    if (ProcessMacros(input[0] ? input : apInput, apOutput, auiOutputSize) != 0 && uiCount++ < 10)
                    {
                        strcpy_s(input, apOutput);
                        *apOutput = '\0';
                    }
                    else
                    {
                        bContinue = false;
                    }
                }

                if (strcmp("sof", apOutput) != 0 && strcmp("tgp", apOutput) != 0)
                {
                    if (input[0] != '\0' || !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QConsole()))
                        DAT_1458e0ae0->PrintLine("Command: %s", apOutput);
                }
            }
        }
        else
        {
            strcpy_s(apOutput, auiOutputSize, apInput);
        }

        CommandExecutor* pExec = Console_pVMBridge;
        if (pExec && pExec->unknown010())
        {
            strcpy_s(apOutput, auiOutputSize, apInput);
            return pExec->unknown020(apOutput);
        }

        char* pFound = strpbrk(apOutput, ";#");
        while (pFound)
        {
            *pFound = (*pFound == ';') ? '\n' : ' ';
            pFound = strpbrk(pFound + 1, ";#");
        }

        return apOutput[0] != '\0';
    }
}
}   // namespace f4m_14125eb80

// @f4 0x141260f50
// BSStringUtilities::SplitString<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>   bsstringutilities.h:77
namespace f4m_141260f60 {
class NiAVObject;

struct SplitString
{
    char* data;
    uint16_t first;
    uint16_t second;
};

struct StringArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct ArrayFunctor
{
    void* vtable;
    void* allocator;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c496c8;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSScrapArrayAllocator_Deallocate(NiAVObject*);
char* BSstristr(char*, const char*);
void BSStringT_Set(void*, void*, int);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

void BSStringUtilities_SplitString(char* apString, const char* apSubString, StringArray& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t size = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(size, 8);
    char* buffer = static_cast<char*>(buff.pPtr);
    strcpy_s(buffer, size, apString);

    SplitString* elem = static_cast<SplitString*>(arSplitStrings.data);
    if (elem != 0)
    {
        uint32_t count = arSplitStrings.size;
        if (count != 0)
        {
            uint64_t remaining = count;
            char* zero = 0;
            do
            {
                char* p = elem->data;
                if (p != 0)
                {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, p, 0);
                    elem->data = zero;
                }
                ++elem;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(reinterpret_cast<NiAVObject*>(&arSplitStrings));
        arSplitStrings.size = 0;
    }

    uint64_t subLen = strlen(apSubString);

    char* match = BSstristr(buffer, apSubString);
    if (match != 0)
    {
        uint32_t offset = static_cast<uint32_t>(subLen);
        do
        {
            *match = 0;
            if (abAllowEmptyFields || *buffer != 0)
            {
                int zero = 0;
                SplitString value;
                value.data = reinterpret_cast<char*>(static_cast<intptr_t>(zero));
                value.first = static_cast<uint16_t>(zero);
                value.second = static_cast<uint16_t>(zero);
                BSStringT_Set(&value, buffer, 0);

                ArrayFunctor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &arSplitStrings;
                uint32_t index = static_cast<uint32_t>(BSTArrayBase_AddUninitialized(&arSplitStrings.size, &functor,
                    static_cast<int>(arSplitStrings.capacity), zero + 0x10));
                functor.vtable = &DAT_142c496c8;

                SplitString* result = static_cast<SplitString*>(arSplitStrings.data) + index;
                if (result != 0)
                {
                    result->first = value.first;
                    uint16_t second = value.second;
                    value.first = 0;
                    value.second = 0;
                    result->second = second;
                    char* data = value.data;
                    value.data = 0;
                    result->data = data;
                }
                else
                {
                    char* data = value.data;
                    if (data != 0)
                    {
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(DAT_1438cc980, data, 0);
                        value.data = 0;
                    }
                }
            }

            buffer = match + offset;
            match = BSstristr(buffer, apSubString);
        } while (match != 0);
    }

    if (abAllowEmptyFields || *buffer != 0)
    {
        SplitString value;
        value.data = 0;
        value.first = 0;
        value.second = 0;
        BSStringT_Set(&value, buffer, 0);

        ArrayFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &arSplitStrings;
        uint32_t index = static_cast<uint32_t>(BSTArrayBase_AddUninitialized(&arSplitStrings.size, &functor,
            static_cast<int>(arSplitStrings.capacity), 0x10));

        SplitString* result = static_cast<SplitString*>(arSplitStrings.data) + index;
        if (result != 0)
        {
            result->first = value.first;
            uint16_t second = value.second;
            value.first = 0;
            value.second = 0;
            result->second = second;
            char* data = value.data;
            value.data = 0;
            result->data = data;
        }
        else
        {
            char* data = value.data;
            if (data != 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, data, 0);
                value.data = 0;
            }
        }
    }
}
}   // namespace f4m_141260f60

// @f4 0x1412613c0
// `anonymous namespace'::ConsoleHotkey::ConsoleHotkey   console.cpp:177
namespace f4m_1412613d0 {
// src: PC_PDB_2019 (DynamicMemoryManagementPol)
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>: the string and its lengths)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    BSStringT(const T* apString) : pString(0), sLength(0), sMaxLength(0) { Set(apString, 0); }

    bool Set(const T* apString, unsigned __int64 auiLength);

    T* pString;            // 0x00
    uint16_t sLength;      // 0x08
    uint16_t sMaxLength;   // 0x0a
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (BSFixedStringCS: the case-sensitive interned string)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();

    void* pData;
};

// src: PC_PDB_2019 (INPUT_DEVICE)
enum INPUT_DEVICE
{
    INPUT_DEVICE_KEYBOARD = 0,
    INPUT_DEVICE_MOUSE = 1,
    INPUT_DEVICE_GAMEPAD = 2
};

// src: PC_PDB_2019 (BSInputDeviceManager)
class BSInputDeviceManager
{
public:
    unsigned int GetButtonIDFromName(INPUT_DEVICE aeDevice, const BSFixedStringCS& arName) const;
};

extern BSInputDeviceManager* DAT_145a5f668;   // the input device manager
extern const char* DAT_1438057a0[3];          // the modifier prefixes, one bit each

namespace
{
    // src: PC_PDB_2019 (ConsoleHotkey: a key with modifiers bound to a console command)
    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apHotkey, const char* apCommand, bool abDefault);

        BSString strHotkey;              // 0x00
        BSString strCommand;          // 0x10
        int iDevice;                  // 0x20
        unsigned int uiButton;        // 0x24
        unsigned int uiModifiers;     // 0x28
        bool bDefault;                 // 0x2c
    };

    // Keeps the key text and the command, takes the modifier prefixes off the key and finds the button on the first
    // device that knows its name.
    // src: PC_PDB_2019 0x1412613d0
    ConsoleHotkey::ConsoleHotkey(const char* apHotkey, const char* apCommand, bool abDefault) :
        strHotkey(apHotkey),
        strCommand(apCommand)
    {
        bDefault = abDefault;
        uiButton = static_cast<unsigned int>(-1);
        uiModifiers = 0;
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (_strnicmp(apHotkey, DAT_1438057a0[i], strlen(DAT_1438057a0[i])) == 0)
            {
                uiModifiers |= 1 << i;
                apHotkey += strlen(DAT_1438057a0[i]);
            }
        }
        for (unsigned int i = 0; i < 3 && uiButton == static_cast<unsigned int>(-1); ++i)
        {
            const BSInputDeviceManager* pManager = DAT_145a5f668;
            uiButton = pManager->GetButtonIDFromName(static_cast<INPUT_DEVICE>(i), BSFixedStringCS(apHotkey));
            iDevice = uiButton != static_cast<unsigned int>(-1) ? static_cast<int>(i) : -1;
        }
    }
}
}   // namespace f4m_1412613d0

// @f4 0x141261e60
// BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141261e70 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141261e70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown141261e70Value;

// The value a new console script starts with.
extern Unknown141261e70Value* Console_pScopeQuest;

// The base of every form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    void SetTemporary();

    void* vtable;
    void* unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    void* unk18;
};

// A compiled script.  src: PC_PDB_2019 Script
class Script : public TESForm {
public:
    Script();

    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Unknown141261e70Value* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
};

// A command typed into the console and the command run for each selected reference.  src: PC_PDB_2019 ConsoleCommand
class ConsoleCommand {
public:
    Script Command;
    Script ForEachCommand;
};

static_assert(sizeof(Script) == 128, "Script");
static_assert(sizeof(ConsoleCommand) == 256, "ConsoleCommand");

// A BSTArray<ConsoleCommand> on the heap allocator.  src: PC_PDB_2019 (BSTArray<ConsoleCommand,BSTArrayHeapAllocator>)
class Unknown141261e70Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Appends a new command and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x141261e70 (BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_Add();
};

uint32_t Unknown141261e70Array::BSTArray_Add()
{
    Unknown141261e70Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(ConsoleCommand));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        ConsoleCommand* pCommand = static_cast<ConsoleCommand*>(data) + index;
        if (pCommand) {
            new (pCommand) ConsoleCommand;
            pCommand->Command.SetTemporary();
            pCommand->ForEachCommand.SetTemporary();
            pCommand->Command.unk58 = Console_pScopeQuest;
            pCommand->ForEachCommand.unk58 = Console_pScopeQuest;
        }
    }
    return index;
}
}   // namespace f4m_141261e70

// @f4 0x1412620b0
// BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412620c0 {
struct Half_FUN_1404e16f0
{
    ~Half_FUN_1404e16f0();
    char data[0x80];
};

// An array element made of two halves, each with its own destructor.
struct Element_1412620c0
{
    Half_FUN_1404e16f0 first;   // 0x00
    Half_FUN_1404e16f0 second;  // 0x80
};

struct ElementArray_1412620c0 : public BSTArrayHeapAllocator
{
    void BSTArray_Clear(bool freeMemory);

    BSTArrayBase base;          // 0x10
};

// Destroys every element and empties the array, also freeing the block when freeMemory is set.
void ElementArray_1412620c0::BSTArray_Clear(bool freeMemory)
{
    Element_1412620c0* items = (Element_1412620c0*)data;
    if (items)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~Element_1412620c0();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1412620c0

// @f4 0x141262210
// BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141262220 {
class TESForm {
public:
    void SetTemporary();
};

class Script;
extern void Script_ctor(Script*);
class TESQuest;
extern TESQuest* Console_pScopeQuest;
class Script : public TESForm {
    unsigned char scriptState[0x58];
public:
    TESQuest* parentQuest;
    unsigned char runtimeState[0x20];
    Script() { Script_ctor(this); }
};

struct ConsoleCommand {
    Script command;
    Script result;
    ConsoleCommand() {
        command.SetTemporary();
        result.SetTemporary();
        command.parentQuest = Console_pScopeQuest;
        result.parentQuest = Console_pScopeQuest;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141262220
void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    ConsoleCommand* next = static_cast<ConsoleCommand*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ConsoleCommand;
}
}   // namespace f4m_141262220

// @f4 0x141262370
// TMenuFactory<Console,&g_pConsoleNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_141262380 {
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
class Console : public IMenu {
public:
    // Console::Console(UIMessage&)  // src: modding community (Buffout 4 PDB)
    Console* Console_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pConsoleName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a Console.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<Console, &g_pConsoleName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xF0);  // sizeof(Console)
    if (memory) {
        return static_cast<Console*>(memory)->Console_ctor(message);
    }
    return 0;
}
}   // namespace f4m_141262380
