#include "bscore/bsassert.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/favoritesmenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/objects/tesobject.h"

namespace InterfaceStrings { const BSFixedString &QFavoritesMenu(); }
namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\FavoritesMenu.cpp"
extern NiPointer<PlayerCharacter> pPlayer;

void FavoritesManager::RegisterPlayer() {
    if (this)
        pPlayer->RegisterInventoryEventSink(this);
    else
        pPlayer->RegisterInventoryEventSink(0);
}

FavoritesManager::FAVORITE_SLOT FavoritesManager::GetQuickkeyIndexFromString(const BSFixedString &aEventName) {
    FAVORITE_SLOT quickkeyIdx = FS_COUNT;
    if (operator==(aEventName, UserEvents::QQuickkey1())) {
        quickkeyIdx = FS_LEFT_3;
    } else if (operator==(aEventName, UserEvents::QQuickkey2())) {
        quickkeyIdx = FS_LEFT_2;
    } else if (operator==(aEventName, UserEvents::QQuickkey3())) {
        quickkeyIdx = FS_LEFT_1;
    } else if (operator==(aEventName, UserEvents::QQuickkey4())) {
        quickkeyIdx = FS_RIGHT_1;
    } else if (operator==(aEventName, UserEvents::QQuickkey5())) {
        quickkeyIdx = FS_RIGHT_2;
    } else if (operator==(aEventName, UserEvents::QQuickkey6())) {
        quickkeyIdx = FS_RIGHT_3;
    } else if (operator==(aEventName, UserEvents::QQuickkey7())) {
        quickkeyIdx = FS_UP_3;
    } else if (operator==(aEventName, UserEvents::QQuickkey8())) {
        quickkeyIdx = FS_UP_2;
    } else if (operator==(aEventName, UserEvents::QQuickkey9())) {
        quickkeyIdx = FS_UP_1;
    } else if (operator==(aEventName, UserEvents::QQuickkey10())) {
        quickkeyIdx = FS_DOWN_1;
    } else if (operator==(aEventName, UserEvents::QQuickkey11())) {
        quickkeyIdx = FS_DOWN_2;
    } else if (operator==(aEventName, UserEvents::QQuickkey12()))
        quickkeyIdx = FS_DOWN_3;
    return quickkeyIdx;
}

FavoritesManager::FAVORITE_SLOT FavoritesManager::GetStoredFavSlot(TESBoundObject *apBaseObj) {
    FAVORITE_SLOT eslot = FS_COUNT;
    for (unsigned int i = 0; apBaseObj && eslot == FS_COUNT && i < FS_COUNT; i++) {
        if (StoredFavTypes[i] == apBaseObj)
            eslot = static_cast<FAVORITE_SLOT>(i);
    }
    return eslot;
}

void FavoritesManager::SetStoredFavSlot(TESBoundObject *apBaseObj, FavoritesManager::FAVORITE_SLOT aStoredSlot) {
    BSASSERT(366, aStoredSlot >= FS_LEFT_3 && aStoredSlot <= FS_DOWN_3, "Invalid slot passed to SetStoredFavSlot");
    for (unsigned int i = 0; i < 12; ++i) {
        if (StoredFavTypes[i] == apBaseObj)
            StoredFavTypes[i] = 0;
    }
    if (aStoredSlot >= FS_LEFT_3 && aStoredSlot <= FS_DOWN_3)
        StoredFavTypes[aStoredSlot] = apBaseObj;
}

void FavoritesMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("useQuickkey", 0);
    MapCodeMethodToASFunction("closeMenu", 1);
    MapCodeMethodToASFunction("PlaySound", 2);
}

void FavoritesMenu::Call(const Scaleform::GFx::FunctionHandler::Params &params) {
    switch (static_cast<int>(reinterpret_cast<unsigned __int64>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1 && params.pArgs->IsUInt()) {
            FavoritesManager::QInstance().UseQuickkeyItem(params.pArgs->GetUInt());
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QFavoritesMenu(), UIMT_HIDE);
        }
        break;
    case 1:
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QFavoritesMenu(), UIMT_HIDE);
        break;
    case 2:
        if (params.ArgCount == 1 && params.pArgs->IsString())
            UIUtils::PlayMenuSound(params.pArgs->GetString());
        break;
    }
}

bool FavoritesMenu::CanHandleWhenDisabled(const ButtonEvent *apEvent) {
    return operator==(apEvent->QRawUserEvent(), UserEvents::QPrimaryAttack());
}
