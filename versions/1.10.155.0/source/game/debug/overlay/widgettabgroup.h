#pragma once
#include "bscore/bstarray.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"

class BSFixedString;
class BasicOverlay;

class WidgetTabGroup {
public:
    class Tab {
    public:
        struct DoShow {
            BSContainer::ForEachResult operator()(BSGUIWidget *apWidget) const {
                apWidget->SetVisible(true);
                return BSContainer::Continue;
            }
        };
        struct DoHide {
            BSContainer::ForEachResult operator()(BSGUIWidget *apWidget) const {
                apWidget->SetVisible(false);
                return BSContainer::Continue;
            }
        };
        virtual ~Tab() {}
        virtual void Update(bool) {}
        virtual bool ProcessInput(BasicOverlay *, const BSFixedString &) { return false; }
        Tab() {}
        void Add(BSGUIWidget *apWidget) { pWidgetA.Add(apWidget); }
        void RemoveWidget(BSGUIWidget *apWidget);
        BSGUIWidget *GetAt(unsigned int) const;
        BSGUIWidget *operator[](unsigned int) const;
        void ShowHide(bool abTF) {
            if (abTF)
                pWidgetA.ForEach(DoShow());
            else
                pWidgetA.ForEach(DoHide());
        }
    protected:
        BSTArray<BSGUIWidget *> pWidgetA;
    };
    WidgetTabGroup(const BSGUIWidget::Info &arInfo, BasicOverlay *apOverlay, const char **apTabNamesA, unsigned int auiTabCount);
    ~WidgetTabGroup();
    void Update();
    bool ProcessInput(const BSFixedString &arEvent) { return QCurrentTab()->ProcessInput(pParentOverlay, arEvent); }
    void Add(Tab *apTab) { pTabsA.Add(apTab); }
    Tab *QCurrentTab() const { return QTab(QCurrentTabIndex()); }
    Tab *QTab(unsigned int auiIndex) const { return pTabsA[auiIndex]; }
    void ShowHide(bool abTF);
    unsigned int QCurrentTabIndex() const { return uiCurrentTab; }
    void SetCurrentTabIndex(unsigned int auiIndex) {
        if (auiIndex < pTabsA.QSize())
            uiCurrentTab = auiIndex;
        ShowCurrentTab();
    }
protected:
    void ShowHideTabs(bool abTF);
    void ShowCurrentTab();
    static void TabButtonCallback(const IBSButtonBar::PressResult &arResult);
    BSTArray<Tab *> pTabsA;
    BSTArray<IBSButtonBar::ButtonDefinition> TabButtons;
    IBSButtonBar *pTabBar;
    BasicOverlay *pParentOverlay;
    unsigned int uiCurrentTab;
};
