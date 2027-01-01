#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140b328f0
// GameMenuBase::TransferCachedShaderFXQuadsForRenderer   gamemenubase.cpp:33
namespace f4m_140b32900 {
// A lock taken and released through the two routines.
struct ItemLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for the length of a scope.
struct ItemLockGuard {
    ItemLockGuard(ItemLock& target) throw() : lock(&target) { lock->BSReadWriteLock_LockForRead(); }
    ~ItemLockGuard() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    ItemLock* lock;
};

struct ItemList;
struct ItemFilter;

struct Container {
    void Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(ItemList* items, ItemFilter* filter) throw();
};

struct ContainerSource {
    Container* Interface3D_Renderer_GetByName() throw();
};

// The barter menu.  src: RTTI (the class owning this virtual function)
class BarterMenu {
public:
    void GameMenuBase_TransferCachedShaderFXQuadsForRenderer();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ContainerSource source;
    uint8_t unk49;
    uint16_t unk4A;
    uint32_t unk4C;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t items;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t filter;
    uint64_t unkB8;
    uint64_t unkC0;
    ItemLock itemLock;
};

// Refreshes the menu's item list from its container, when there is one, while holding the item lock.
void BarterMenu::GameMenuBase_TransferCachedShaderFXQuadsForRenderer()
{
    Container* container = source.Interface3D_Renderer_GetByName();
    if (container) {
        ItemLockGuard guard(itemLock);
        container->Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(reinterpret_cast<ItemList*>(&items), reinterpret_cast<ItemFilter*>(&filter));
    }
}
}   // namespace f4m_140b32900

// @f4 0x140b32960
// GameMenuBase::SetViewportRect   gamemenubase.cpp:154
namespace f4m_140b32970 {
class Movie;
template <class T> struct NiRect;

namespace Interface3D {
class Renderer;
}

Interface3D::Renderer* Interface3D_Renderer_GetByName(const BSFixedString* name);
void Interface3D_Renderer_SetViewport(Interface3D::Renderer* renderer, Movie* movie, const NiRect<float>& rect);

// The base of the game's menus: its movie at 0x40, its custom renderer's name at 0x48, flags at 0x58 (0x8000: custom rendering).  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void SetViewportRect(const NiRect<float>& rect);

    char unk00[0x40];
    Movie* uiMovie;
    BSFixedString customRendererName;
    char unk50[0x8];
    uint32_t menuFlags;
};

// Passes the menu's viewport to its custom 3D renderer, for menus that render through one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::SetViewportRect(const NiRect<float>& rect)
{
    if (uiMovie && (menuFlags & 0x8000) > 0) {
        Interface3D::Renderer* renderer = Interface3D_Renderer_GetByName(&customRendererName);
        if (renderer) {
            Interface3D_Renderer_SetViewport(renderer, uiMovie, rect);
        }
    }
}
}   // namespace f4m_140b32970

// @f4 0x140b32b70
// GameMenuBase::OnAddedToMenuStack   gamemenubase.cpp:220
namespace f4m_140b32b80 {
class GameMenuBase;

void IMenu_OnAddedToMenuStack(GameMenuBase* menu);
void SendHUDMessage_PushHudMode(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnAddedToMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then switches the HUD to the menu's HUD mode if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnAddedToMenuStack()
{
    IMenu_OnAddedToMenuStack(this);
    if (menuHUDMode.hasValue) {
        SendHUDMessage_PushHudMode(&menuHUDMode.value);
    }
}
}   // namespace f4m_140b32b80

// @f4 0x140b32bb0
// GameMenuBase::OnRemovedFromMenuStack   gamemenubase.cpp:229
namespace f4m_140b32bc0 {
class GameMenuBase;

void IMenu_OnRemovedFromMenuStack(GameMenuBase* menu);
void SendHUDMessage_PopHudMode(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnRemovedFromMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then takes the menu's HUD mode off the HUD if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnRemovedFromMenuStack()
{
    IMenu_OnRemovedFromMenuStack(this);
    if (menuHUDMode.hasValue) {
        SendHUDMessage_PopHudMode(&menuHUDMode.value);
    }
}
}   // namespace f4m_140b32bc0
