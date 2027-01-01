#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140bc5520
// StreamingInstallMenu::StreamingInstallMenu   streaminginstallmenu.cpp:75
namespace f4m_140bc5530 {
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
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    Allocator allocator;
    BSTArrayBase base;
};
// The engine's string.  src: PC_PDB_2019 (class name)
template <class T, int Size, class Policy>
class BSStringT;
class DynamicMemoryManagementPol;

// The seconds before the install menu plays its next movie.  src: reasoned
extern unsigned int DAT_143782890;
// A flag the install menu clears when it opens.  src: reasoned
extern bool StreamingInstallMenu_MovieIsPreLoading;

// The menu shown while the game installs from a stream.  src: PC_PDB_2019 (class name and field names)
class StreamingInstallMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    StreamingInstallMenu(const UIMessage& arMessage);
    virtual ~StreamingInstallMenu();

    bool isLoopingBinkShown;                                           // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pProgressTextTextbox;         // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pProgressNumberTextbox;       // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pProgressPercentCharTextbox;  // +F8
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;                // +100
    std::unique_ptr<BSGFxShaderFXTarget> pLoadingIcon;                 // +108
    std::unique_ptr<BSGFxShaderFXTarget> pBackgroundScreen;            // +110
    unsigned short MoviePlayIndex;                                     // +118
    float MovieDelayTimer;                                             // +11C
    bool PostIntallationInitialized;                                   // +120
    bool ReadyToStartGame;                                             // +121
    float MovieDelayTimerConfig;                                       // +124
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> RandomMoviePlaylistA;  // +128
};

// Builds the install menu: its timers and movie, then the progress text fields, the loading icon and the background,
// shaded for the HUD.
// src: PC_PDB_2019 0x140bc5530
StreamingInstallMenu::StreamingInstallMenu(const UIMessage&)
    : isLoopingBinkShown(false), MoviePlayIndex(0)
{
    uiMenuFlags |= 0x8281;
    StreamingInstallMenu_MovieIsPreLoading = false;
    eInputContext = 24;
    MovieDelayTimerConfig = static_cast<float>(DAT_143782890);
    MovieDelayTimer = MovieDelayTimerConfig;
    PostIntallationInitialized = false;
    ReadyToStartGame = false;
    if (DAT_1458de410->LoadMovie(*this, pUIMovie, "StreamingInstallMenu", "root1.FilterHolder_mc.Menu_mc",
            Scaleform::GFx::Movie::kNoBorder, 0.0f)) {
        BSGFxObject::make_unique_ptr(pFilterHolder, *pUIMovie.pObject, "root1.FilterHolder_mc.Menu_mc");
        BSGFxObject::make_unique_ptr(pProgressTextTextbox, MenuObj, "ProgressText_tf");
        shaderFXObjects.push_back(pProgressTextTextbox.get());
        BSGFxObject::make_unique_ptr(pProgressNumberTextbox, MenuObj, "ProgressNumber_tf");
        shaderFXObjects.push_back(pProgressNumberTextbox.get());
        BSGFxObject::make_unique_ptr(pProgressPercentCharTextbox, MenuObj, "ProgressPercentChar_tf");
        shaderFXObjects.push_back(pProgressPercentCharTextbox.get());
        BSGFxObject::make_unique_ptr(pLoadingIcon, MenuObj, "VaultTecLoading_mc");
        shaderFXObjects.push_back(pLoadingIcon.get());
        BSGFxObject::make_unique_ptr(pBackgroundScreen, MenuObj, "Background_mc");
        shaderFXObjects.push_back(pBackgroundScreen.get());
        float alpha = DAT_142c48d60;
        pProgressTextTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pProgressNumberTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pProgressPercentCharTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pLoadingIcon->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pBackgroundScreen->CreateAndSetFiltersToHUD(kMenuNoColorBackground, alpha);
    }
}
}   // namespace f4m_140bc5530
