#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"

class BasicOverlay;

class ListBox {
public:
    struct ColumnInfo : public BSGUIWidget::Info {
        ColumnInfo() : pOwner(nullptr), pName(""), CallbackValue(0xFFFFFFFF), Callback(nullptr), uiFontSize(10), Alignment(IBSTextWidget::ALIGNMENT_LEFT) {}
        ColumnInfo(BasicOverlay *apOwner, const BSTPoint2<unsigned int> &arPosition, const BSTPoint2<unsigned int> &arDimensions)
            : BSGUIWidget::Info(arPosition, arDimensions),
              pOwner(apOwner),
              pName(""),
              CallbackValue(0xFFFFFFFF),
              Callback(nullptr),
              uiFontSize(10),
              Alignment(IBSTextWidget::ALIGNMENT_LEFT) {}
        BasicOverlay *pOwner;
        const char *pName;
        void (*Callback)(const IBSButtonBar::PressResult &);
        unsigned int CallbackValue;
        unsigned int uiFontSize;
        IBSTextWidget::TextAlignment Alignment;
    };
    class Column {
    public:
        Column(const ColumnInfo &arInfo);
        void ShowHide(bool abTF) {
            if (pBar)
                pBar->SetVisible(abTF);
            if (pList)
                pList->SetVisible(abTF);
        }
        void SetText(const char *apText);
    protected:
        static unsigned int uiIndexS;
        IBSButtonBar *pBar;
        BSTArray<IBSButtonBar::ButtonDefinition> Buttons;
        IBSTextWidget *pList;
    };
    struct ColumnShowHide {
        ColumnShowHide(bool abTF) : bShow(abTF) {}
        BSContainer::ForEachResult operator()(Column *apColumn) {
            apColumn->ShowHide(bShow);
            return BSContainer::Continue;
        }
        bool bShow;
    };
    virtual ~ListBox();
    virtual void SetText(const char **appText, unsigned int auiStartIndex, unsigned int auiCount);
    virtual void ShowHide(bool abTF);
    ListBox(BasicOverlay *apOverlay) : pOwner(apOverlay) {}
    void Add(const ColumnInfo &arInfo) { pColumnA.Add(new Column(arInfo)); }
    void SetText(unsigned int auiIndex, const char *apText) { pColumnA[auiIndex]->SetText(apText); }
protected:
    BSTArray<Column *> pColumnA;
    BasicOverlay *pOwner;
};
