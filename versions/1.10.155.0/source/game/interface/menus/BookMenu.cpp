#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include <stdlib.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x141257670
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141257680 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141257680

// @f4 0x1412576c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412576d0 {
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
}   // namespace f4m_1412576d0

// @f4 0x141257880
// BookMenu::~BookMenu   bookmenu.cpp:306
namespace f4m_141257890 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

// src: modding community, the mutable string stores 16-bit length and capacity.
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;


};

// src: modding community, the interface uses Scaleform values for movie objects.
namespace Scaleform {
namespace GFx {
struct Value {
    ~Value();

    void* objectInterface;
    uint32_t type;
    uint64_t value;
};

struct Movie;
}
}

void BSScaleformExternalTexture_dtor(Scaleform::GFx::Value*);
inline Scaleform::GFx::Value::~Value() {
    BSScaleformExternalTexture_dtor(this);
}

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

// src: reasoned name, holds the values exposed to the book movie.
struct BookPageArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        Scaleform::GFx::Value* page = static_cast<Scaleform::GFx::Value*>(data);
        if (page) {
            uint32_t count = size;
            if (count) {
                size_t remaining = count;
                do {
                    page->~Value();
                    ++page;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
    }

    void Destroy() {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: RTTI and modding community.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct NiPointer {
    NiRefObject* object;

    void Reset() {
        NiRefObject* previous = object;
        if (previous) {
            object = nullptr;
            if (AtomicDecrement(&previous->refCount) == 0) {
                previous->DeleteThis();
            }
        }
    }

    void Release() {
        NiRefObject* previous = object;
        if (previous && AtomicDecrement(&previous->refCount) == 0) {
            previous->DeleteThis();
        }
    }
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct MenuVTable;

// src: RTTI.
class SWFToCodeFunctionHandler {
public:
    const MenuVTable* menuVTable;

    uint32_t refCount;
};

class BSInputEventUser {
public:
    const MenuVTable* inputVTable;
    bool inputEnabled;
    uint32_t inputContextState;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    struct MenuObject {
        void* objectInterface;
        uint32_t type;
        uint64_t value;
        void* displayObject;
    };

    MenuObject menuObject;
    Scaleform::GFx::Movie* movie;
    const char* customRendererName;
    const char* menuName;
    uint32_t menuFlags;
    uint32_t advancesWithoutRender;
    uint32_t depthPriority;
    uint32_t inputContext;
    void* menuViewport;
};

class GameMenuBase;
void GameMenuBase_dtor(GameMenuBase*);

class GameMenuBase : public IMenu {
protected:

    BSTArrayHeapAllocator shaderTargetAllocator;
    BSTArrayBase shaderTargetCount;
    void* shaderFilters;
    void* buttonHintBar;
    void* menuDisplay;
    float viewportLeft;
    float viewportRight;
    float viewportTop;
    float viewportBottom;
    void* screenFilter;
    void* colorFilter;
    void* menuRenderTarget;
    void* menuEffect;
    void* filterHolder;
    void* displayState;
};

class SimpleAnimationGraphManagerHolder;
void SimpleAnimationGraphManagerHolder_dtor(SimpleAnimationGraphManagerHolder*);

class SimpleAnimationGraphManagerHolder {
public:
    const MenuVTable* animationVTable;

    void* animationGraphManager;
    void* animationGraphOwner;
};

struct BSAnimationGraphEvent;
template <class Event>
class BSTEventSink {
public:
    const MenuVTable* eventVTable;
};

struct MenuGraphics;
struct AnimationManager;
struct MenuEventSource;
struct MenuEvent;
struct BookMenuRuntime {
    std::aligned_storage<0x1B0, 8>::type runtimeState;
    uint32_t openBookCount;
};

class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    ~BookMenu();

private:
    BookPageArray pages;
    NiPointer bookScene;
    NiPointer pageScene;
};

extern const MenuVTable DAT_142d852c8;
extern const MenuVTable DAT_142d85378;
extern const MenuVTable DAT_142d853c8;
extern const MenuVTable DAT_142d854a8;
extern const MenuVTable DAT_142c879f0;

extern BookMenu* DAT_145adb180;
extern void* BookMenu_pTextExtra;
extern void* BookMenu_pBookExtraDataList;
extern BSString BookMenu_strBookText;
extern TESObjectREFR* BookMenu_spBookREFR;
extern AnimationManager* DAT_145aa4730;
extern MenuGraphics* DAT_1459d9dd0;
extern BookMenuRuntime* ImageSpaceManager_pInstance;
extern MenuEventSource* DAT_1458d0ac8;

void UI3DSceneManager_DetachChild(AnimationManager*, NiRefObject*, unsigned int);
void UI3DSceneManager_PopLightScheme(AnimationManager*, unsigned int);
void* Interface3D_Renderer_GetByName(const char**);
void Interface3D_Renderer_Release(void*);
void* HUDMode_QBookMode();
void SendHUDMessage_PopHudMode(void*);
void PipboyManager_RaisePipboy(MenuGraphics*);
MenuEvent* InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(MenuEventSource*, MenuEvent*, unsigned int);

// src: RTTI, the destructor restores the BookMenu vtables before tearing down the book.
BookMenu::~BookMenu() {
    menuVTable = &DAT_142d852c8;
    inputVTable = &DAT_142d85378;
    animationVTable = &DAT_142d853c8;
    eventVTable = &DAT_142d854a8;
    DAT_145adb180 = nullptr;
    pages.Clear();
    {
        BSString& text = BookMenu_strBookText;
        char* buffer = text.data;
        size_t required = 1;
        char* previous = buffer;
        if (static_cast<uint16_t>(required) > text.capacity) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            buffer = static_cast<char*>(DAT_1438cc980.Allocate(required, 0, false));
            text.data = buffer;
            size_t allocated = buffer ? required : 0;
            text.capacity = allocated <= UINT16_MAX ? static_cast<uint16_t>(allocated) : UINT16_MAX;
            if (text.capacity < required) {
                required = text.capacity;
            }
        }
        if (buffer) {
            if (required) {
                buffer[0] = '\0';
                text.length = 0;
            } else {
                text.length = 0;
                text.capacity = 0;
                text.data = nullptr;
            }
            if (previous != text.data && previous) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(previous, false);
            }
        }
    }
    BookMenu_pTextExtra = nullptr;
    BookMenu_pBookExtraDataList = nullptr;
    UI3DSceneManager_DetachChild(DAT_145aa4730, bookScene.object, 3);
    bookScene.Reset();
    TESObjectREFR* book = BookMenu_spBookREFR;
    if (book) {
        BookMenu_spBookREFR = nullptr;
        book->DecRefCount();
    }
    UI3DSceneManager_PopLightScheme(DAT_145aa4730, 3);
    void* renderer = Interface3D_Renderer_GetByName(&customRendererName);
    if (renderer) {
        Interface3D_Renderer_Release(renderer);
    }
    SendHUDMessage_PopHudMode(HUDMode_QBookMode());
    if (DAT_1459d9dd0) {
        PipboyManager_RaisePipboy(DAT_1459d9dd0);
    }
    --ImageSpaceManager_pInstance->openBookCount;
    MenuEventSource* eventSource = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(eventSource, InterfaceStrings_QVignetteMenu(), 3);

    pageScene.Release();
    bookScene.Release();
    pages.Destroy();
    eventVTable = &DAT_142c879f0;
    SimpleAnimationGraphManagerHolder_dtor(this);
    GameMenuBase_dtor(this);
}
}   // namespace f4m_141257890

// @f4 0x1412582f0
// BookMenu::ShouldHandleEvent   bookmenu.cpp:523
namespace f4m_141258300 {
struct Object;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
};

unsigned char IMenu_ShouldHandleEvent();

unsigned char BookMenu_ShouldHandleEvent(Object* apThis)
{
	if (apThis->u108)
	{
	unsigned char r0 = IMenu_ShouldHandleEvent();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141258300

// @f4 0x141258320
// BookMenu::OnButtonEventRelease   bookmenu.cpp:528
namespace f4m_141258330 {
class TESObjectREFR;

// src: RTTI; PickUpObject is virtual slot 0xEC (+0x760), the slots before it are placeholders
class PlayerCharacter {
public:
    virtual void UnmappedSlot000();
    virtual void UnmappedSlot001();
    virtual void UnmappedSlot002();
    virtual void UnmappedSlot003();
    virtual void UnmappedSlot004();
    virtual void UnmappedSlot005();
    virtual void UnmappedSlot006();
    virtual void UnmappedSlot007();
    virtual void UnmappedSlot008();
    virtual void UnmappedSlot009();
    virtual void UnmappedSlot00A();
    virtual void UnmappedSlot00B();
    virtual void UnmappedSlot00C();
    virtual void UnmappedSlot00D();
    virtual void UnmappedSlot00E();
    virtual void UnmappedSlot00F();
    virtual void UnmappedSlot010();
    virtual void UnmappedSlot011();
    virtual void UnmappedSlot012();
    virtual void UnmappedSlot013();
    virtual void UnmappedSlot014();
    virtual void UnmappedSlot015();
    virtual void UnmappedSlot016();
    virtual void UnmappedSlot017();
    virtual void UnmappedSlot018();
    virtual void UnmappedSlot019();
    virtual void UnmappedSlot01A();
    virtual void UnmappedSlot01B();
    virtual void UnmappedSlot01C();
    virtual void UnmappedSlot01D();
    virtual void UnmappedSlot01E();
    virtual void UnmappedSlot01F();
    virtual void UnmappedSlot020();
    virtual void UnmappedSlot021();
    virtual void UnmappedSlot022();
    virtual void UnmappedSlot023();
    virtual void UnmappedSlot024();
    virtual void UnmappedSlot025();
    virtual void UnmappedSlot026();
    virtual void UnmappedSlot027();
    virtual void UnmappedSlot028();
    virtual void UnmappedSlot029();
    virtual void UnmappedSlot02A();
    virtual void UnmappedSlot02B();
    virtual void UnmappedSlot02C();
    virtual void UnmappedSlot02D();
    virtual void UnmappedSlot02E();
    virtual void UnmappedSlot02F();
    virtual void UnmappedSlot030();
    virtual void UnmappedSlot031();
    virtual void UnmappedSlot032();
    virtual void UnmappedSlot033();
    virtual void UnmappedSlot034();
    virtual void UnmappedSlot035();
    virtual void UnmappedSlot036();
    virtual void UnmappedSlot037();
    virtual void UnmappedSlot038();
    virtual void UnmappedSlot039();
    virtual void UnmappedSlot03A();
    virtual void UnmappedSlot03B();
    virtual void UnmappedSlot03C();
    virtual void UnmappedSlot03D();
    virtual void UnmappedSlot03E();
    virtual void UnmappedSlot03F();
    virtual void UnmappedSlot040();
    virtual void UnmappedSlot041();
    virtual void UnmappedSlot042();
    virtual void UnmappedSlot043();
    virtual void UnmappedSlot044();
    virtual void UnmappedSlot045();
    virtual void UnmappedSlot046();
    virtual void UnmappedSlot047();
    virtual void UnmappedSlot048();
    virtual void UnmappedSlot049();
    virtual void UnmappedSlot04A();
    virtual void UnmappedSlot04B();
    virtual void UnmappedSlot04C();
    virtual void UnmappedSlot04D();
    virtual void UnmappedSlot04E();
    virtual void UnmappedSlot04F();
    virtual void UnmappedSlot050();
    virtual void UnmappedSlot051();
    virtual void UnmappedSlot052();
    virtual void UnmappedSlot053();
    virtual void UnmappedSlot054();
    virtual void UnmappedSlot055();
    virtual void UnmappedSlot056();
    virtual void UnmappedSlot057();
    virtual void UnmappedSlot058();
    virtual void UnmappedSlot059();
    virtual void UnmappedSlot05A();
    virtual void UnmappedSlot05B();
    virtual void UnmappedSlot05C();
    virtual void UnmappedSlot05D();
    virtual void UnmappedSlot05E();
    virtual void UnmappedSlot05F();
    virtual void UnmappedSlot060();
    virtual void UnmappedSlot061();
    virtual void UnmappedSlot062();
    virtual void UnmappedSlot063();
    virtual void UnmappedSlot064();
    virtual void UnmappedSlot065();
    virtual void UnmappedSlot066();
    virtual void UnmappedSlot067();
    virtual void UnmappedSlot068();
    virtual void UnmappedSlot069();
    virtual void UnmappedSlot06A();
    virtual void UnmappedSlot06B();
    virtual void UnmappedSlot06C();
    virtual void UnmappedSlot06D();
    virtual void UnmappedSlot06E();
    virtual void UnmappedSlot06F();
    virtual void UnmappedSlot070();
    virtual void UnmappedSlot071();
    virtual void UnmappedSlot072();
    virtual void UnmappedSlot073();
    virtual void UnmappedSlot074();
    virtual void UnmappedSlot075();
    virtual void UnmappedSlot076();
    virtual void UnmappedSlot077();
    virtual void UnmappedSlot078();
    virtual void UnmappedSlot079();
    virtual void UnmappedSlot07A();
    virtual void UnmappedSlot07B();
    virtual void UnmappedSlot07C();
    virtual void UnmappedSlot07D();
    virtual void UnmappedSlot07E();
    virtual void UnmappedSlot07F();
    virtual void UnmappedSlot080();
    virtual void UnmappedSlot081();
    virtual void UnmappedSlot082();
    virtual void UnmappedSlot083();
    virtual void UnmappedSlot084();
    virtual void UnmappedSlot085();
    virtual void UnmappedSlot086();
    virtual void UnmappedSlot087();
    virtual void UnmappedSlot088();
    virtual void UnmappedSlot089();
    virtual void UnmappedSlot08A();
    virtual void UnmappedSlot08B();
    virtual void UnmappedSlot08C();
    virtual void UnmappedSlot08D();
    virtual void UnmappedSlot08E();
    virtual void UnmappedSlot08F();
    virtual void UnmappedSlot090();
    virtual void UnmappedSlot091();
    virtual void UnmappedSlot092();
    virtual void UnmappedSlot093();
    virtual void UnmappedSlot094();
    virtual void UnmappedSlot095();
    virtual void UnmappedSlot096();
    virtual void UnmappedSlot097();
    virtual void UnmappedSlot098();
    virtual void UnmappedSlot099();
    virtual void UnmappedSlot09A();
    virtual void UnmappedSlot09B();
    virtual void UnmappedSlot09C();
    virtual void UnmappedSlot09D();
    virtual void UnmappedSlot09E();
    virtual void UnmappedSlot09F();
    virtual void UnmappedSlot0A0();
    virtual void UnmappedSlot0A1();
    virtual void UnmappedSlot0A2();
    virtual void UnmappedSlot0A3();
    virtual void UnmappedSlot0A4();
    virtual void UnmappedSlot0A5();
    virtual void UnmappedSlot0A6();
    virtual void UnmappedSlot0A7();
    virtual void UnmappedSlot0A8();
    virtual void UnmappedSlot0A9();
    virtual void UnmappedSlot0AA();
    virtual void UnmappedSlot0AB();
    virtual void UnmappedSlot0AC();
    virtual void UnmappedSlot0AD();
    virtual void UnmappedSlot0AE();
    virtual void UnmappedSlot0AF();
    virtual void UnmappedSlot0B0();
    virtual void UnmappedSlot0B1();
    virtual void UnmappedSlot0B2();
    virtual void UnmappedSlot0B3();
    virtual void UnmappedSlot0B4();
    virtual void UnmappedSlot0B5();
    virtual void UnmappedSlot0B6();
    virtual void UnmappedSlot0B7();
    virtual void UnmappedSlot0B8();
    virtual void UnmappedSlot0B9();
    virtual void UnmappedSlot0BA();
    virtual void UnmappedSlot0BB();
    virtual void UnmappedSlot0BC();
    virtual void UnmappedSlot0BD();
    virtual void UnmappedSlot0BE();
    virtual void UnmappedSlot0BF();
    virtual void UnmappedSlot0C0();
    virtual void UnmappedSlot0C1();
    virtual void UnmappedSlot0C2();
    virtual void UnmappedSlot0C3();
    virtual void UnmappedSlot0C4();
    virtual void UnmappedSlot0C5();
    virtual void UnmappedSlot0C6();
    virtual void UnmappedSlot0C7();
    virtual void UnmappedSlot0C8();
    virtual void UnmappedSlot0C9();
    virtual void UnmappedSlot0CA();
    virtual void UnmappedSlot0CB();
    virtual void UnmappedSlot0CC();
    virtual void UnmappedSlot0CD();
    virtual void UnmappedSlot0CE();
    virtual void UnmappedSlot0CF();
    virtual void UnmappedSlot0D0();
    virtual void UnmappedSlot0D1();
    virtual void UnmappedSlot0D2();
    virtual void UnmappedSlot0D3();
    virtual void UnmappedSlot0D4();
    virtual void UnmappedSlot0D5();
    virtual void UnmappedSlot0D6();
    virtual void UnmappedSlot0D7();
    virtual void UnmappedSlot0D8();
    virtual void UnmappedSlot0D9();
    virtual void UnmappedSlot0DA();
    virtual void UnmappedSlot0DB();
    virtual void UnmappedSlot0DC();
    virtual void UnmappedSlot0DD();
    virtual void UnmappedSlot0DE();
    virtual void UnmappedSlot0DF();
    virtual void UnmappedSlot0E0();
    virtual void UnmappedSlot0E1();
    virtual void UnmappedSlot0E2();
    virtual void UnmappedSlot0E3();
    virtual void UnmappedSlot0E4();
    virtual void UnmappedSlot0E5();
    virtual void UnmappedSlot0E6();
    virtual void UnmappedSlot0E7();
    virtual void UnmappedSlot0E8();
    virtual void UnmappedSlot0E9();
    virtual void UnmappedSlot0EA();
    virtual void UnmappedSlot0EB();
    virtual void PickUpObject(TESObjectREFR* apObject, int aiCount, bool abPlaySound);
};

// src: PDB 1.10.155
class SimpleAnimationGraphManagerHolder {
    // Virtual methods preceding the Boolean graph-variable getter.
    virtual void UnmappedSlot00();
    virtual void UnmappedSlot01();
    virtual void UnmappedSlot02();
    virtual void UnmappedSlot03();
    virtual void UnmappedSlot04();
    virtual void UnmappedSlot05();
    virtual void UnmappedSlot06();
    virtual void UnmappedSlot07();
    virtual void UnmappedSlot08();
    virtual void UnmappedSlot09();
    virtual void UnmappedSlot10();
    virtual void UnmappedSlot11();
    virtual void UnmappedSlot12();
    virtual void UnmappedSlot13();
    virtual void UnmappedSlot14();
    virtual void UnmappedSlot15();
    virtual void UnmappedSlot16();
    virtual void UnmappedSlot17();
    virtual void UnmappedSlot18();
    virtual void UnmappedSlot19();
    virtual void UnmappedSlot20();
protected:
    // src: reasoned from the graph variable query
    virtual bool GetGraphVariableImpl(const BSFixedString& name, bool& value) const;

private:
    void* spAnimationGraphManager;
    void* spAnimationLoadingTask;
};

class BSAnimationGraphEvent;

// src: RTTI
class GameMenuBase {
    // Virtual methods preceding the release handler.
    virtual void UnmappedSlot00();
    virtual void UnmappedSlot01();
    virtual void UnmappedSlot02();
    virtual void UnmappedSlot03();
    virtual void UnmappedSlot04();
    virtual void UnmappedSlot05();
    virtual void UnmappedSlot06();
    virtual void UnmappedSlot07();
    virtual void UnmappedSlot08();
    virtual void UnmappedSlot09();
    virtual void UnmappedSlot10();
    virtual void UnmappedSlot11();
    virtual void UnmappedSlot12();
    virtual void UnmappedSlot13();
    virtual void UnmappedSlot14();
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

private:
    char menuState[0xD8];
};

class NiNode;
class BSGeometry;

// src: PC_PDB_2019 0x141258330
class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

protected:
    // src: PC_PDB_2019 0x141258d00
    void AnimatePageFlip(bool nextPage);

private:
    BSTArrayHeapAllocator bookTextureAllocator;
    BSTArrayBase bookTextureArray;
    NiNode* spBookModel;
    BSGeometry* spTextSpecifierGeom;
    unsigned short uiStartAnimating;
    bool bCloseMenu;
    bool bNote;
    bool bBookInitialized;
    unsigned int uiOffsetX;
    unsigned int uiOffsetY;
};

// src: PC_PDB_2019 0x14204cb90
enum UI_MESSAGE_TYPE {
    kHide = 3
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

class BSInputDeviceManager {
public:
    // src: PC_PDB_2019 BSInputDeviceManager::IsGamepadConnected (not bound by name in the symbol map)
    bool BSInputDeviceManager_QUsingGamepad();
};

namespace UserEvents {
const BSFixedString& QActivate();
}

namespace InterfaceStrings {
const BSFixedString& QBookMenu();
}

extern BSInputDeviceManager* DAT_145a5f668;
extern const BSFixedString strPageFlipping_f; // src: PC_PDB_2019 strPageFlipping
extern TESObjectREFR* BookMenu_spBookREFR; // src: PDB 1.10.155 spBookREFR
extern PlayerCharacter* pPlayer; // src: reasoned player singleton
extern UIMessageQueue* DAT_1458d0ac8;

void BSFixedString_ctor(BSFixedString* string, const char* text);
extern const char DAT_142d852b0[]; // "PrevPage"
extern const char DAT_142d852a0[]; // "NextPage"
extern const char DAT_142cde5c0[]; // "Cancel"
extern const char DAT_142cde5d0[]; // "Accept"

extern BSFixedString DAT_145adb2e0;
extern unsigned int DAT_145adb2e8;
void QPrevPage_2_destroy_PrevPageStr();
extern BSFixedString DAT_145adb2d0;
extern unsigned int DAT_145adb2d8;
void QNextPage_2_destroy_NextPageStr();
extern BSFixedString DAT_145a66d70;
extern unsigned int DAT_145a66d78;
void QCancel_2_destroy_CancelStr();
extern BSFixedString DAT_145a67198;
extern unsigned int DAT_145a671a0;
void QAccept_2_destroy_AcceptStr();

namespace UserEvents {

inline const BSFixedString& QPrevPage()
{
    const unsigned int initialized = DAT_145adb2e8;
    if ((initialized & 1) == 0) {
        DAT_145adb2e8 = initialized | 1;
        BSFixedString_ctor(&DAT_145adb2e0, DAT_142d852b0);
        atexit(QPrevPage_2_destroy_PrevPageStr);
    }
    return DAT_145adb2e0;
}

inline const BSFixedString& QNextPage()
{
    const unsigned int initialized = DAT_145adb2d8;
    if ((initialized & 1) == 0) {
        DAT_145adb2d8 = initialized | 1;
        BSFixedString_ctor(&DAT_145adb2d0, DAT_142d852a0);
        atexit(QNextPage_2_destroy_NextPageStr);
    }
    return DAT_145adb2d0;
}

inline const BSFixedString& QCancel()
{
    const unsigned int initialized = DAT_145a66d78;
    if ((initialized & 1) == 0) {
        DAT_145a66d78 = initialized | 1;
        BSFixedString_ctor(&DAT_145a66d70, DAT_142cde5c0);
        atexit(QCancel_2_destroy_CancelStr);
    }
    return DAT_145a66d70;
}

inline const BSFixedString& QAccept()
{
    const unsigned int initialized = DAT_145a671a0;
    if ((initialized & 1) == 0) {
        DAT_145a671a0 = initialized | 1;
        BSFixedString_ctor(&DAT_145a67198, DAT_142cde5d0);
        atexit(QAccept_2_destroy_AcceptStr);
    }
    return DAT_145a67198;
}

} // namespace UserEvents

// src: PC_PDB_2019 0x141258330
bool BookMenu::OnButtonEventRelease(const BSFixedString& arEventName)
{
    bool bhandled;
    bool banimating = false;
    GetGraphVariableImpl(strPageFlipping_f, banimating);

    if ((arEventName.pData == UserEvents::QPrevPage().pData ||
         arEventName.pData == UserEvents::QNextPage().pData) &&
        DAT_145a5f668->BSInputDeviceManager_QUsingGamepad()) {
        bhandled = true;
        AnimatePageFlip(arEventName.pData == UserEvents::QNextPage().pData);
    } else if (arEventName.pData == UserEvents::QCancel().pData && !banimating) {
        UIMessageQueue* messageQueue = DAT_1458d0ac8;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else if ((arEventName.pData == UserEvents::QAccept().pData || arEventName.pData == UserEvents::QActivate().pData) &&
               BookMenu_spBookREFR && !banimating && !bCloseMenu) {
        pPlayer->PickUpObject(BookMenu_spBookREFR, 1, true);
        UIMessageQueue* messageQueue = DAT_1458d0ac8;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else {
        bhandled = false;
    }
    return bhandled;
}
}   // namespace f4m_141258330

// @f4 0x141258540
// BookMenu::MapCodeObjectFunctions   bookmenu.cpp:774
namespace f4m_141258550 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "SetButtonVisibility" and 0.  src: STRING "SetButtonVisibility"
void CallSetButtonVisibility(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "SetButtonVisibility", 0);
}
}   // namespace f4m_141258550

// @f4 0x141258560
// BookMenu::Call   bookmenu.cpp:780
namespace f4m_141258570 {
void BookMenu_SetButtonVisibility(char*, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BookMenu_Call(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    if (value1 == 3) {
        char* value2 = *reinterpret_cast<char**>((arg1 + 0x20));
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x50));
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value2 + 0x30));
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value2 + 0x10));
        BookMenu_SetButtonVisibility(arg0, value5, value4, value3);
    }
}
}   // namespace f4m_141258570

// @f4 0x141258a10
// BookMenu::SetBookVisibility   bookmenu.cpp:847
namespace f4m_141258a20 {
extern char* DAT_145adb180;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BookMenu_SetBookVisibility(uint8_t arg0)
{
    char* value1 = DAT_145adb180;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x118));
        if (value2 != 0) {
            char* value3 = *reinterpret_cast<char**>(value2);
            bool value4 = arg0 == 0;
            (*reinterpret_cast<void (***)(char*, bool)>(value2))[45](value2, value4);
        }
        return;
    }
}
}   // namespace f4m_141258a20

// @f4 0x141259110
// BookMenu::GetIMGTagFilename   bookmenu.cpp:674
namespace f4m_141259120 {
// src: PC_PDB_2019 0x141259120 (function name)
// src: PDB 1.10.155 (class, class template, member, method and parameter names and the layout of the stand-in types)

// src: PDB 1.10.155 (class template and members)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();

protected:
    BSTSingletonImplicit();
    ~BSTSingletonImplicit();
};

namespace BSResource
{
    // src: PDB 1.10.155 (class and members)
    class RemapTable : public BSTSingletonImplicit<RemapTable>
    {
    public:
        RemapTable();
        ~RemapTable();

        const char* QTable() const;
        int RemapChar(int aiChar) const { return TableA[aiChar & 0xFF]; }

    private:
        char TableA[256];
    };
}

// src: PC_PDB_2019 0x140127220
char* BSstristr(char*, const char*);

// src: PDB 1.10.155 (class and member)
class BookMenu
{
protected:
    void GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename);
};

// src: PC_PDB_2019 0x141259120
void BookMenu::GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename)
{
    unsigned int uiNameStart = auiTagOffset + 9;
    unsigned int uiNameEnd = 0;

    if (uiNameStart < auiStrLength)
    {
        for (unsigned int uiScan = uiNameStart + 1; uiNameEnd == 0 && uiScan < auiStrLength; ++uiScan)
        {
            if (astrBookText[uiScan] == '\'' || astrBookText[uiScan] == '"')
                uiNameEnd = uiScan;
        }

        if (uiNameEnd != 0)
        {
            for (unsigned int uiScan = uiNameStart + 7; uiScan <= uiNameEnd; ++uiScan)
                astrBookText[uiScan] = (char)BSTSingletonImplicit<BSResource::RemapTable>::QInstance().RemapChar(astrBookText[uiScan]);

            if (BSstristr(astrBookText + uiNameStart, "img://"))
                uiNameStart += 6;

            if (uiNameEnd > uiNameStart + 1)
                strncpy_s(astrFilename, uiNameEnd - uiNameStart - 1 + sizeof(char), astrBookText + uiNameStart + 1, uiNameEnd - uiNameStart - 1);
        }
    }
}
}   // namespace f4m_141259120

// @f4 0x141259200
// BookMenu::InitBook   bookmenu.cpp:299
namespace f4m_141259210 {
// The global mode flag.  src: reasoned name
extern "C" char BookMenu_bFromInventory;

// Applies the new selection to the object.  src: reasoned name
extern "C" void BookMenu_SetButtonVisibility(void* aSelf, int a2, int aFlag, int a4);

// Rebuilds the object's state.  src: reasoned name
extern "C" void BookMenu_SetBookText(void* aSelf);

// Applies the selection and rebuilds the state.
// src: reasoned name
void BookMenu_InitBook(void* self, int a2)
{
    int flag = (BookMenu_bFromInventory == 0);
    BookMenu_SetButtonVisibility(self, a2 | -1, flag, -1);
    BookMenu_SetBookText(self);
}
}   // namespace f4m_141259210

// @f4 0x141259700
// BookMenu::ProcessEvent   bookmenu.cpp:809
namespace f4m_141259710 {
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" bool BGSAnimSoundStateManager_IsAnimSoundTag(void* self, uint32_t value);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void UIUtils_PlayMenuSound(void* self);

extern "C" int BookMenu_ProcessEvent(void* self, uint8_t* obj)
{
    uint32_t value = BSFixedString_QLength(obj + 0x10);
    if (BGSAnimSoundStateManager_IsAnimSoundTag(obj + 8, value)) {
        void* p = BSFixedString_QString(obj + 0x10);
        UIUtils_PlayMenuSound(p);
    }
    return 1;
}
}   // namespace f4m_141259710

// @f4 0x141259750
// BookMenu::SetupAnimEventSinks   bookmenu.cpp:820
namespace f4m_141259760 {
struct Object;
struct BookMenu;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct BookMenu
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void BSTEventSource_RegisterSink(void*, void*, void*);

bool BookMenu_SetupAnimEventSinks(BookMenu* apThis, Object* aspNewGraph)
{
    if (aspNewGraph->m0 != 0)
    {
        if (((uint8_t*)apThis - 0xe0) != 0)
        {
            BSTEventSource_RegisterSink(&aspNewGraph->m0->m68, &apThis->m18, aspNewGraph->m0);
            return true;
        }
        BSTEventSource_RegisterSink(&aspNewGraph->m0->m68, 0, aspNewGraph->m0);
        return true;
    }
    return false;
}
}   // namespace f4m_141259760

// @f4 0x1412597a0
// BookMenu::ModifyInitialAnimationStateImpl   bookmenu.cpp:833
namespace f4m_1412597b0 {
extern char strOpen_f[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BookMenu_ModifyInitialAnimationStateImpl(char* p0)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, char*)>(p0))[1](p0, strOpen_f);
}
}   // namespace f4m_1412597b0

// @f4 0x1412597c0
// BookMenu::BackgroundTaskFinishedLoading   bookmenu.cpp:839
namespace f4m_1412597d0 {
// Reasoned: hands the object at 0x38 to IAnimationGraphManagerHolder_SetAnimationGraphTargets (with the flag set) when there is one.
struct FUN_1412597d0_Owner
{
    void IAnimationGraphManagerHolder_SetAnimationGraphTargets(void* object, bool flag);
    void BookMenu_BackgroundTaskFinishedLoading();

    uint8_t unk00[0x38];
    void*   object; // 0x38
};

void FUN_1412597d0_Owner::BookMenu_BackgroundTaskFinishedLoading()
{
    if (object)
        IAnimationGraphManagerHolder_SetAnimationGraphTargets(object, true);
}
}   // namespace f4m_1412597d0

// @f4 0x1412597e0
// <lambda_98fab872f77b2055598d7ab000722390>::<lambda_98fab872f77b2055598d7ab000722390>   bsqueuedresourcecollection.h:216
namespace f4m_1412597f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_98fab872_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1412597f0

// @f4 0x1412597f0
// <lambda_98fab872f77b2055598d7ab000722390>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141259800 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_98fab872_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259800

// @f4 0x141259870
// <lambda_bfef8d31bcc128d3a1bdc7f95d735f3f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141259880 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bfef8d31_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259880

// @f4 0x1412598f0
// <lambda_70ef4a16105e2766764df565fed11f9f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141259900 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_70ef4a16_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259900

// @f4 0x141259970
// <lambda_a041e1863e982fa0453b3c3bb6c0793e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141259980 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a041e186_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259980

// @f4 0x1412599f0
// <lambda_c463fb3b90ccf38c10cd6193af63b839>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141259a00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c463fb3b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259a00

// @f4 0x141259a80
// <lambda_1a9be0f555defa56e2869eee3d794648>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141259a90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a9be0f5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141259a90

// @f4 0x141259ad0
// <lambda_1a9be0f555defa56e2869eee3d794648>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141259ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a9be0f5(ManagedObject* const& object)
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
}   // namespace f4m_141259ae0

// @f4 0x141259b30
// <lambda_fdbaee6b050b4a9622273bd2243d60e0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141259b40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141259b40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141259b40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141259b40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141259b40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fdbaee6b_op_call(void* context, Entry141259b40** item)
{
    EntryManager141259b40* manager = DAT_1458cd0a0;
    Entry141259b40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141259b40

// @f4 0x141259b80
// <lambda_fdbaee6b050b4a9622273bd2243d60e0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141259b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fdbaee6b(ManagedObject* const& object)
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
}   // namespace f4m_141259b90

// @f4 0x141259be0
// <lambda_bcedc6756a7475da1c4d491eea94058a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141259bf0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bcedc675_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141259bf0

// @f4 0x141259c00
// <lambda_bcedc6756a7475da1c4d491eea94058a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141259c10 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_bcedc675(void* entry)
{
    BSResource_EntryDB_Force(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_141259c10

// @f4 0x141259c30
// <lambda_afd48ea8e3416595b33fcca8e244a123>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141259c40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_afd48ea8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141259c40

// @f4 0x141259c50
// <lambda_afd48ea8e3416595b33fcca8e244a123>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141259c60 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_afd48ea8(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_141259c60

// @f4 0x141259ca0
// <lambda_3931d931a003431299c472dc6ef04bf3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141259cb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_3931d931_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141259cb0

// @f4 0x141259cc0
// <lambda_3931d931a003431299c472dc6ef04bf3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141259cd0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_3931d931(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141259cd0

// @f4 0x141259d10
// BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>::BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141259d20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141259d20

// @f4 0x141259d30
// TMenuFactory<BookMenu,&g_pBookMenuNameA>::TMenuFactory<BookMenu,&g_pBookMenuNameA>   tmenufactory.h:39
namespace f4m_141259d40 {
struct BookMenuRegistration;
struct UIRegistry;
struct UIRegistryStorage;
struct MenuOpenContext;
struct Menu;

extern UIRegistry* DAT_1458d0898;
extern UIRegistryStorage DAT_145a66dd0;
UIRegistry* UI_ctor(UIRegistryStorage* storage);
Menu* TMenuFactory_CreateMenu();
void UI_RegisterMenu(UIRegistry* registry, const char* name, Menu* (*create)(), MenuOpenContext* context);

inline UIRegistry* GetMenuRegistry()
{
    UIRegistry* registry = DAT_1458d0898;
    if (!registry)
    {
        registry = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = registry;
    }
    return registry;
}

BookMenuRegistration* TMenuFactory_ctor(BookMenuRegistration* registration, MenuOpenContext* context)
{
    UI_RegisterMenu(GetMenuRegistry(), "BookMenu", TMenuFactory_CreateMenu, context);
    return registration;
}
}   // namespace f4m_141259d40

// @f4 0x141259d90
// `anonymous namespace'::LocationRotationInterpolator::LocationRotationInterpolator   bookmenu.cpp:124
namespace f4m_141259da0 {
void* LocationRotationInterpolator_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141259da0

// @f4 0x141259da0
// BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>::~BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141259db0 {
extern void BSScaleformExternalTexture_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSScaleformExternalTexture_dtor(data);
                data += 0x18;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_141259db0

// @f4 0x141259e20
// BSResource::RemapTable::~RemapTable   bsresourceid.h:34
namespace f4m_141259e30 {
// Does nothing (an empty override or callback).
void BSResource_RemapTable_dtor()
{
}
}   // namespace f4m_141259e30

// @f4 0x141259e30
// BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141259e40 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTArray_op_at(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace f4m_141259e40

// @f4 0x141259e70
// BookMenu::`scalar deleting destructor'
namespace f4m_141259e80 {
extern "C" void BookMenu_dtor(void *obj);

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
    void *BookMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::BookMenu_scalar_deleting_destructor(unsigned int flag)
{
    BookMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_141259e80

// @f4 0x141259f20
// BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141259f30 {
struct BSScaleformExternalTexture;  // BSScaleformExternalTexture

// BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>
struct BSScaleformExternalTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScaleformExternalTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSScaleformExternalTexture) */);
}
}   // namespace f4m_141259f30

// @f4 0x141259f60
// BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141259f70 {
struct Element_141259f70
{
    void BSScaleformExternalTexture_dtor() throw();
    char pad[0x18];
};

class Array_141259f70 : public BSTArrayHeapAllocator
{
public:
    void BSTArray_Clear(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

void Array_141259f70::BSTArray_Clear(bool freeMemory)
{
    Element_141259f70* element = (Element_141259f70*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].BSScaleformExternalTexture_dtor();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_141259f70

// @f4 0x141259fd0
// BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141259fe0 {
void BSScaleformExternalTexture_ctor(void* item);

struct Item_141259fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemArray_141259fe0
{
    Item_141259fe0* items;
};

void BSTArray_ConstructDefaultItems(ItemArray_141259fe0* array, uint32_t index, uint32_t count)
{
    Item_141259fe0* item = &array->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            BSScaleformExternalTexture_ctor(item);
        ++item;
    }
}
}   // namespace f4m_141259fe0

// @f4 0x14125a0a0
// BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14125a0b0 {
void BSScaleformExternalTexture_dtor(void* element);

struct Element24_14125a0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ElementTable_14125a0b0
{
    Element24_14125a0b0* items;
};

void BSTArray_DestructItems(ElementTable_14125a0b0* table, uint32_t index, uint32_t count)
{
    Element24_14125a0b0* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSScaleformExternalTexture_dtor(item);
        ++item;
    }
}
}   // namespace f4m_14125a0b0

// @f4 0x14125a0f0
// `anonymous namespace'::LocationRotationInterpolator::GetLocation   bookmenu.cpp:167
namespace f4m_14125a100 {
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x - b.x, a.y - b.y, a.z - b.z };
    return result;
}

inline NiPoint3 operator*(const NiPoint3& value, float factor)
{
    NiPoint3 result = { value.x * factor, value.y * factor, value.z * factor };
    return result;
}

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x + b.x, a.y + b.y, a.z + b.z };
    return result;
}

extern "C" float LocationRotationInterpolator_GetPercent();

namespace
{
class LocationRotationInterpolator
{
public:
    void GetLocation(NiPoint3& arLocation);

    NiPoint3 start;
    NiPoint3 end;
};

// src: PC_PDB_2019 0x14125a100
void LocationRotationInterpolator::GetLocation(NiPoint3& arLocation)
{
    const NiPoint3 delta = end - start;
    const float factor = LocationRotationInterpolator_GetPercent();
    arLocation = start + delta * factor;
}
}
}   // namespace f4m_14125a100

// @f4 0x14125a180
// `anonymous namespace'::LocationRotationInterpolator::GetOffsetMult   bookmenu.cpp:176
namespace f4m_14125a190 {
// A value that moves between two ends as a progress goes from 0 to 1 (its ends at +0x38 and +0x3C).
struct Interpolator_14125a190
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	float m_start;
	float m_end;

	float LocationRotationInterpolator_GetPercent();
	float LocationRotationInterpolator_GetOffsetMult();
};

// The value at the present progress: start + (end - start) * progress.
float Interpolator_14125a190::LocationRotationInterpolator_GetOffsetMult()
{
	float progress = LocationRotationInterpolator_GetPercent();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace f4m_14125a190

// @f4 0x14125a2a0
// `anonymous namespace'::LocationRotationInterpolator::GetRotation   bookmenu.cpp:172
namespace f4m_14125a2b0 {
struct RotationQuat_14125a2b0
{
    float w;
    float x;
    float y;
    float z;
};

struct Interp_14125a2b0
{
    uint8_t unk00[0x18];
    RotationQuat_14125a2b0 rotations[2];
};

float LocationRotationInterpolator_GetPercent(Interp_14125a2b0* interpolator);
void NiQuaternion_Slerp(RotationQuat_14125a2b0* result, float percent, RotationQuat_14125a2b0* from, RotationQuat_14125a2b0* to);

// Interpolates the rotation between the two stored quaternions, at the fraction LocationRotationInterpolator_GetPercent returns.
void LocationRotationInterpolator_GetRotation(Interp_14125a2b0* self, RotationQuat_14125a2b0* out)
{
    NiQuaternion_Slerp(out, LocationRotationInterpolator_GetPercent(self), &self->rotations[0], &self->rotations[1]);
}
}   // namespace f4m_14125a2b0

// @f4 0x14125a2e0
// `anonymous namespace'::LocationRotationInterpolator::GetScale   bookmenu.cpp:177
namespace f4m_14125a2f0 {
// A value that moves between two ends as a progress goes from 0 to 1.
struct Interpolator
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	float m_start;
	float m_end;

	float LocationRotationInterpolator_GetPercent();
	float LocationRotationInterpolator_GetScale();
};

// The value at the present progress: start + (end - start) * progress.
float Interpolator::LocationRotationInterpolator_GetScale()
{
	float progress = LocationRotationInterpolator_GetPercent();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace f4m_14125a2f0

// @f4 0x14125a340
// BSTSingletonImplicit<BSResource::RemapTable>::QInstance   bstsingleton.h:412
namespace f4m_14125a350 {
struct LS { volatile long v; };
extern LS DAT_145adb2ec;
extern "C" {
    extern int DAT_145adb3f0;
    extern char DAT_145adb2f0;
    extern char QInstance_10_destroy_instance;
    void BSResource_RemapTable_ctor(void*);
    void atexit_f(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_QInstance();
};

void* Factory::BSTSingletonImplicit_QInstance()
{
    long state = DAT_145adb2ec.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_145adb2ec.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_145adb2ec.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_145adb3f0;
    void* obj = &DAT_145adb2f0;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_145adb3f0 = flags;
        BSResource_RemapTable_ctor(obj);
        atexit_f(&QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145adb2ec.v = 2;
    }
    return obj;
}
}   // namespace f4m_14125a350

// @f4 0x14125a400
// UserEvents::QNextPage   usereventdefines.h:142
namespace f4m_14125a410 {
extern int DAT_145adb2d8;
extern unsigned char DAT_145adb2d0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QNextPage_2_destroy_NextPageStr();

void* UserEvents_QNextPage()
{
    if ((DAT_145adb2d8 & 1) == 0)
    {
        DAT_145adb2d8 = DAT_145adb2d8 | 1;
        BSFixedString_ctor(DAT_145adb2d0, "NextPage");
        atexit_f(QNextPage_2_destroy_NextPageStr);
    }
    return DAT_145adb2d0;
}
}   // namespace f4m_14125a410

// @f4 0x14125a460
// UserEvents::QPrevPage   usereventdefines.h:154
namespace f4m_14125a470 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_145adb2e8;
extern Obj DAT_145adb2e0;
extern void* QPrevPage_2_destroy_PrevPageStr_2;
void BSFixedString_ctor(Obj* obj, const char* name);
void atexit_f(void* reg);
// Returns the singleton, constructing it on first use.
Obj* UserEvents_QPrevPage()
{
    if (!(DAT_145adb2e8 & 1)) {
        DAT_145adb2e8 |= 1;
        BSFixedString_ctor(&DAT_145adb2e0, "PrevPage");
        atexit_f(&QPrevPage_2_destroy_PrevPageStr_2);
    }
    return &DAT_145adb2e0;
}
}   // namespace f4m_14125a470

// @f4 0x14125a4d0
// `anonymous namespace'::LocationRotationInterpolator::StartInterpolation   bookmenu.cpp:133
namespace f4m_14125a4e0 {
struct Int3_14125a4e0 {
    uint32_t x;      
    uint32_t y;      
    uint32_t z;      
};

union FloatBits_14125a4e0 {
    float value;     
    uint32_t bits;   
};

struct Vector4_14125a4e0 {
    FloatBits_14125a4e0 x;   
    FloatBits_14125a4e0 y;   
    FloatBits_14125a4e0 z;   
    FloatBits_14125a4e0 w;   
    float Dot(const Vector4_14125a4e0& q) const { return x.value * q.x.value + y.value * q.y.value + z.value * q.z.value + w.value * q.w.value; }
};

struct State_14125a4e0 {
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
    uint32_t unk14;              
    Vector4_14125a4e0 direction; 
    Vector4_14125a4e0 opposite;  
    float unk38;                 
    float unk3c;                 
    float unk40;                 
    float unk44;                 
    uint32_t unk48;              
    float unk4c;                 
    float unk50;                 
    bool unk54;                  
};

extern uint64_t DAT_145b5b6d8;

void NiQuaternion_FromRotation(Vector4_14125a4e0* out, const Int3_14125a4e0* in);
Vector4_14125a4e0* NiQuaternion_op_minus(Vector4_14125a4e0* value, Vector4_14125a4e0* scratch);

void LocationRotationInterpolator_StartInterpolation(State_14125a4e0* state,
                               const Int3_14125a4e0* sourceA,
                               const Int3_14125a4e0* sourceB,
                               const Int3_14125a4e0* sourceC,
                               const Int3_14125a4e0* sourceD,
                               float value1, float value2,
                               float value3, float value4,
                               uint32_t value5, float value6)
{
    state->unk00 = sourceA->x;
    state->unk04 = sourceA->y;
    state->unk08 = sourceA->z;
    NiQuaternion_FromRotation(&state->direction, sourceB);

    state->unk0c = sourceC->x;
    state->unk10 = sourceC->y;
    state->unk14 = sourceC->z;
    NiQuaternion_FromRotation(&state->opposite, sourceD);

    float dot = state->opposite.Dot(state->direction);
    if (!(dot >= 0.0f)) {
        Vector4_14125a4e0 scratch;
        Vector4_14125a4e0* result = NiQuaternion_op_minus(&state->opposite, &scratch);
        state->opposite.x.bits = result->x.bits;
        state->opposite.y.bits = result->y.bits;
        state->opposite.z.bits = result->z.bits;
        state->opposite.w.bits = result->w.bits;
    }

    state->unk38 = value1;
    state->unk3c = value2;
    state->unk40 = value3;
    state->unk48 = value5;
    state->unk54 = false;
    state->unk4c = value6;
    state->unk44 = value4;
    state->unk50 = (float)DAT_145b5b6d8;
}
}   // namespace f4m_14125a4e0

// @f4 0x142ac6470
// `dynamic initializer for 'BookMenu::BookLoc''   bookmenu.cpp:58
namespace f4m_142ac6480 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float BookMenu_BookLoc;
extern float DAT_145adb1e4;
extern float DAT_145adb1e8;

void init_BookLoc()
{
    BookMenu_BookLoc = NiPoint3_ZERO;
    DAT_145adb1e4 = DAT_145c08da4;
    DAT_145adb1e8 = DAT_145c08da8;
}
}   // namespace f4m_142ac6480

// @f4 0x142ac64b0
// `dynamic initializer for 'BookMenu::BookRot''   bookmenu.cpp:59
namespace f4m_142ac64c0 {
struct Matrix3_142ac64c0 {
    __m128 rows[3];
};
extern Matrix3_142ac64c0 NiMatrix3_ZERO;
extern Matrix3_142ac64c0 BookMenu_BookRot;

// Copies the 3x4 matrix at 0x145c08e40 into 0x145adb1f0.
void init_BookRot()
{
    BookMenu_BookRot = NiMatrix3_ZERO;
}
}   // namespace f4m_142ac64c0

// @f4 0x142ac64e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac64f0 {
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
}   // namespace f4m_142ac64f0

// @f4 0x142ac6510
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac6520 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac6520

// @f4 0x142ac6520
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ac6530 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac6530()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac6530

// @f4 0x142ac6570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac6580 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac6580

// @f4 0x142ac6580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac6590 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac6590

// @f4 0x142ac6590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142ac65a0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac65a0

// @f4 0x142ac65a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ac65b0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ac65b0

// @f4 0x142ac65b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac65c0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ac65c0

// @f4 0x142ac65c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ac65d0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ac65d0

// @f4 0x142ac65d0
// `dynamic initializer for 'BookMenu::spBookREFR''   bookmenu.cpp:55
namespace f4m_142ac65e0 {
void destroy_spBookREFR();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spBookREFR()
{
    atexit_f(destroy_spBookREFR);
}
}   // namespace f4m_142ac65e0

// @f4 0x142ac65e0
// `dynamic initializer for 'BookMenu::strBookText''   bookmenu.cpp:52
namespace f4m_142ac65f0 {
void destroy_strBookText();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_strBookText()
{
    atexit_f(destroy_strBookText);
}
}   // namespace f4m_142ac65f0

// @f4 0x142ac65f0
// `anonymous namespace'::`dynamic initializer for 'BookMovement''   bookmenu.cpp:192
namespace f4m_142ac6600 {
extern unsigned char DAT_145adb250[];
void LocationRotationInterpolator_ctor(void*);

void init_BookMovement()
{
    LocationRotationInterpolator_ctor(DAT_145adb250);
}
}   // namespace f4m_142ac6600

// @f4 0x142ac6600
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac6610 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac6610

// @f4 0x142ac6620
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac6630 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac6630

// @f4 0x142ac6640
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac6650 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac6650

// @f4 0x142ac6650
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac6660 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac6660

// @f4 0x142ac6d00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac6d10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac6d10

// @f4 0x142ac6d90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac6da0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac6da0

// @f4 0x142ac6db0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac6dc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac6dc0

// @f4 0x142ac6dd0
// `dynamic initializer for 'g_BookMenuFactory''   bookmenu.cpp:51
namespace f4m_142ac6de0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_BookMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "BookMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac6de0

// @f4 0x142ac6e10
// `anonymous namespace'::`dynamic initializer for 'strClose''   bookmenu.cpp:116
namespace f4m_142ac6e20 {
class BSFixedString;

extern BSFixedString strClose_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strClose();
extern int atexit_f(void (*cleanup)());

void init_strClose()
{
    BSFixedString_ctor(&strClose_f, "Close");
    atexit_f(destroy_strClose);
}
}   // namespace f4m_142ac6e20

// @f4 0x142ac6e40
// `anonymous namespace'::`dynamic initializer for 'strNext''   bookmenu.cpp:117
namespace f4m_142ac6e50 {
class BSFixedString;

extern BSFixedString strNext_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strNext();
extern int atexit_f(void (*cleanup)());

void init_strNext()
{
    BSFixedString_ctor(&strNext_f, "PageForward");
    atexit_f(destroy_strNext);
}
}   // namespace f4m_142ac6e50

// @f4 0x142ac6e70
// `anonymous namespace'::`dynamic initializer for 'strOpen''   bookmenu.cpp:115
namespace f4m_142ac6e80 {
class BSFixedString;

extern BSFixedString strOpen_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strOpen();
extern int atexit_f(void (*cleanup)());

void init_strOpen()
{
    BSFixedString_ctor(&strOpen_f, "Open");
    atexit_f(destroy_strOpen);
}
}   // namespace f4m_142ac6e80

// @f4 0x142ac6ea0
// `anonymous namespace'::`dynamic initializer for 'strPageFlipping''   bookmenu.cpp:119
namespace f4m_142ac6eb0 {
class BSFixedString;

extern BSFixedString strPageFlipping_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strPageFlipping();
extern int atexit_f(void (*cleanup)());

void init_strPageFlipping()
{
    BSFixedString_ctor(&strPageFlipping_f, "bPageFlipping");
    atexit_f(destroy_strPageFlipping);
}
}   // namespace f4m_142ac6eb0

// @f4 0x142ac6ed0
// `anonymous namespace'::`dynamic initializer for 'strPrevious''   bookmenu.cpp:118
namespace f4m_142ac6ee0 {
class BSFixedString;

extern BSFixedString strPrevious_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strPrevious();
extern int atexit_f(void (*cleanup)());

void init_strPrevious()
{
    BSFixedString_ctor(&strPrevious_f, "PageBack");
    atexit_f(destroy_strPrevious);
}
}   // namespace f4m_142ac6ee0

// @f4 0x142ac6f00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac6f10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb2c4;
extern float DAT_145adb2c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adb2c4 = fBS2HkScaleSC_f;
	DAT_145adb2c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac6f10

// @f4 0x142ac6f30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac6f40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb2b4;
extern float DAT_145adb2b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb2b4 = fHk2BSScaleSC;
	DAT_145adb2b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac6f40

// @f4 0x142bf0370
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf0380 {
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
void DestroyNiPtrArray_142bf0380() {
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
}   // namespace f4m_142bf0380

// @f4 0x142bf03d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf03e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf03e0

// @f4 0x142bf03e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf03f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf03f0

// @f4 0x142bf03f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bf0400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf0400

// @f4 0x142bf0400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bf0410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf0410

// @f4 0x142bf0410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf0420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf0420

// @f4 0x142bf0420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bf0430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bf0430

// @f4 0x142bf0430
// `dynamic atexit destructor for 'BookMenu::spBookREFR''
namespace f4m_142bf0440 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> BookMenu_spBookREFR;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spBookREFR()
{
    BookMenu_spBookREFR.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bf0440

// @f4 0x142bf0460
// `dynamic atexit destructor for 'BookMenu::strBookText''
namespace f4m_142bf0470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* BookMenu_strBookText;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void destroy_strBookText()
{
    void* rbx = BookMenu_strBookText;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        BookMenu_strBookText = 0;
    }
}
}   // namespace f4m_142bf0470

// @f4 0x142bf04c0
// `UserEvents::QNextPage'::`2'::`dynamic atexit destructor for 'NextPageStr''
namespace f4m_142bf04d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb2d0;
void BSFixedString_dtor(void *object);

void QNextPage_2_destroy_NextPageStr() { BSFixedString_dtor(&DAT_145adb2d0); }
}   // namespace f4m_142bf04d0

// @f4 0x142bf04d0
// `UserEvents::QPrevPage'::`2'::`dynamic atexit destructor for 'PrevPageStr''
namespace f4m_142bf04e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb2e0;
void BSFixedString_dtor(void *object);

void QPrevPage_2_destroy_PrevPageStr() { BSFixedString_dtor(&DAT_145adb2e0); }
}   // namespace f4m_142bf04e0

// @f4 0x142bf08e0
// `BSTSingletonImplicit<BSResource::RemapTable>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bf08f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb2f0;
void BSResource_RemapTable_dtor(void *object);

void QInstance_10_destroy_instance_2() { BSResource_RemapTable_dtor(&DAT_145adb2f0); }
}   // namespace f4m_142bf08f0

// @f4 0x142bf08f0
// `anonymous namespace'::`dynamic atexit destructor for 'strClose''
namespace f4m_142bf0900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strClose_f;
void BSFixedString_dtor(void *object);

void destroy_strClose() { BSFixedString_dtor(&strClose_f); }
}   // namespace f4m_142bf0900

// @f4 0x142bf0900
// `anonymous namespace'::`dynamic atexit destructor for 'strNext''
namespace f4m_142bf0910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strNext_f;
void BSFixedString_dtor(void *object);

void destroy_strNext() { BSFixedString_dtor(&strNext_f); }
}   // namespace f4m_142bf0910

// @f4 0x142bf0910
// `anonymous namespace'::`dynamic atexit destructor for 'strOpen''
namespace f4m_142bf0920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strOpen_f;
void BSFixedString_dtor(void *object);

void destroy_strOpen() { BSFixedString_dtor(&strOpen_f); }
}   // namespace f4m_142bf0920

// @f4 0x142bf0920
// `anonymous namespace'::`dynamic atexit destructor for 'strPageFlipping''
namespace f4m_142bf0930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPageFlipping_f;
void BSFixedString_dtor(void *object);

void destroy_strPageFlipping() { BSFixedString_dtor(&strPageFlipping_f); }
}   // namespace f4m_142bf0930

// @f4 0x142bf0930
// `anonymous namespace'::`dynamic atexit destructor for 'strPrevious''
namespace f4m_142bf0940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPrevious_f;
void BSFixedString_dtor(void *object);

void destroy_strPrevious() { BSFixedString_dtor(&strPrevious_f); }
}   // namespace f4m_142bf0940
