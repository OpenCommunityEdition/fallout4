#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bshavok/bhkworld.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/havokstepoverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"

extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
HavokStepOverlay *HavokStepOverlay::pInstance = nullptr;

HavokStepOverlay *HavokStepOverlay::QInstance() {
    return pInstance;
}

const BSFixedString HavokStepOverlay::NameS("HavokStep");

SettingT<DPageSettingCollection> HavokStepOverlay::iStartPosX("iX:CollisionMesh", 90);

SettingT<DPageSettingCollection> HavokStepOverlay::iStartPosY("iY:CollisionMesh", 30);

BasicOverlay::CInfo HavokStepOverlay::CreateInfo(HavokStepOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(200, 75));

AutoRegisterCreator<HavokStepOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerCollisionMeshOverlay(HavokStepOverlay::NameS);

HavokStepOverlay::HavokStepOverlay() : BasicOverlay(CreateInfo) {
    if (!pInstance)
        pInstance = this;

    BSTPoint2<unsigned int> newPos(iStartPosX.Int(), iStartPosY.Int());
    SetPosition(newPos);
    SetMinimized(false);

    {
        BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(5, 2), BSTPoint2<unsigned int>(200, 20));
        pFrameDeltaText = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        pFrameDeltaText->SetText("Frame Delta = N/A", false);
        pFrameDeltaText->SetFontSize(uiFONTSIZE);
    }

    {
        BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(5, 19), BSTPoint2<unsigned int>(200, 20));
        pStepTimeText = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        pStepTimeText->SetText("Step Time = N/A", false);
        pStepTimeText->SetFontSize(uiFONTSIZE);
    }

    {
        BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(5, 36), BSTPoint2<unsigned int>(200, 20));
        pNumPhysicsStepsText = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        pNumPhysicsStepsText->SetText("Num Physics Steps = N/A", false);
        pNumPhysicsStepsText->SetFontSize(uiFONTSIZE);
    }

    {
        BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(5, 53), BSTPoint2<unsigned int>(200, 20));
        pNumClothStepsText = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
        pNumClothStepsText->SetText("Num Cloth Steps = N/A", false);
        pNumClothStepsText->SetFontSize(uiFONTSIZE);
    }

    SetSize();
}

HavokStepOverlay::~HavokStepOverlay() {
    if (pInstance == this)
        pInstance = nullptr;
}

void HavokStepOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void HavokStepOverlay::Update() {
    if (pInstance) {
        BSString text;

        // Less than 28 frames a second
        float fdeltaTime = bhkWorld::QDeltaTime();
        if (fdeltaTime > 1.0f / 28.0f)
            pFrameDeltaText->SetColor(0xFFFFFF00);
        else
            pFrameDeltaText->SetColor(0xFFFFFFFF);
        text.SPrintF("Frame Delta = %.1f ms", fdeltaTime * 1000.0f);
        pFrameDeltaText->SetText(text.QString(), false);

        text.SPrintF("Step Time = %.1f ms", bhkWorld::QStepTime() * 1000.0f);
        pStepTimeText->SetText(text.QString(), false);

        unsigned int uinumPhysicsSteps = bhkWorld::QNumUpdateSteps();
        text.SPrintF("Num Physics Steps = %u", uinumPhysicsSteps);
        if (uinumPhysicsSteps > 5)
            pNumPhysicsStepsText->SetColor(0xFFFF0000);
        else if (uinumPhysicsSteps > 3)
            pNumPhysicsStepsText->SetColor(0xFFFFFF00);
        else
            pNumPhysicsStepsText->SetColor(0xFFFFFFFF);
        pNumPhysicsStepsText->SetText(text.QString(), false);

        unsigned int uinumClothSteps = bhkWorld::QNumClothUpdateSteps();
        text.SPrintF("Num Cloth Steps = %u", uinumClothSteps);
        if (uinumClothSteps > 5)
            pNumClothStepsText->SetColor(0xFFFF0000);
        else if (uinumClothSteps > 3)
            pNumClothStepsText->SetColor(0xFFFFFF00);
        else
            pNumClothStepsText->SetColor(0xFFFFFFFF);
        pNumClothStepsText->SetText(text.QString(), false);
    }
}
