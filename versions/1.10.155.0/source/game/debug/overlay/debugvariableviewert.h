#pragma once
#include <windows.h>
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bsstring.h"
#include "bsdiag/idebugvariablecollection.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/debugvariableviewer.h"

class IBSTextWidget;
class IDebugOverlay;

// A viewer that shows the name of the variable and a text made of its value.
template <class T>
class DebugVariableViewerFormattedString : public DebugVariableViewerTyped<T> {
public:
    virtual void PrintText(char *, unsigned int, const T &) = 0;

    DebugVariableViewerFormattedString(IDebugOverlay &arOverlay, const BSFixedString &arName) : DebugVariableViewerTyped<T>(arOverlay,
                                       arName) {
        BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
        BSTPoint2<unsigned int> dimensions;
        arOverlay.GetDefaultWidgetDimensions(dimensions);
        pTextBox = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
        char buffer[MAX_PATH];
        BSsprintf(buffer, sizeof(buffer), "%s: ", arName.QString());
        pTextBox->SetText(buffer, false);
    }

    virtual bool Update(const T &arValue) {
        char buffer[MAX_PATH];
        BSsprintf(buffer, sizeof(buffer), "%s: ", this->VariableName.QString());
        unsigned int uilength = BSstrlen(buffer);
        PrintText(buffer + uilength, sizeof(buffer) - uilength, arValue);
        pTextBox->SetText(buffer, false);
        return true;
    }

    virtual ~DebugVariableViewerFormattedString() { this->rOverlay.RemoveWidget(pTextBox); }
    virtual void DoSetEnabled(bool abEnabled) { pTextBox->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080); }
private:
    IBSTextWidget *pTextBox;
};

// A viewer with a button that opens an overlay of its own, with more about the variable.
template <class T>
class DebugVariableViewerExpandable : public DebugVariableViewerFormattedString<T> {
public:
    static void GraphExpandCallback(const IBSButtonBar::PressResult &arResult) {
        DebugVariableViewerExpandable<T> *pViewer;
        if (ButtonBarOwners.GetAt(arResult.pButtonBar, pViewer))
            pViewer->OnButtonBarClick(arResult.uiButtonIndex);
    }

    DebugVariableViewerExpandable(IDebugOverlay &arOverlay, const BSFixedString &arName)
        : DebugVariableViewerFormattedString<T>(arOverlay, arName) {
        BSTPoint2<unsigned int> defaultDimensions;
        arOverlay.GetDefaultWidgetDimensions(defaultDimensions);
        pButtonBar = static_cast<IBSButtonBar *>(arOverlay.AddWidget(InterfaceStrings::QButtonBarWidget(),
            defaultDimensions - BSTPoint2<unsigned int>(25, 10), BSTPoint2<unsigned int>(25, defaultDimensions.y)));
        BSTArray<IBSButtonBar::ButtonDefinition> buttons;
        buttons.Add(IBSButtonBar::ButtonDefinition(">>", 0));
        pButtonBar->SetDirection(IBSButtonBar::DIRECTION_HORIZONTAL);
        pButtonBar->SetupButtons(buttons);
        pButtonBar->SetButtonWidth(25);
        pButtonBar->SetPressCallback(&GraphExpandCallback);
        ButtonBarOwners.SetAt(pButtonBar, this);
    }

    virtual void OnButtonBarClick(unsigned int) {}

    virtual void Notify(unsigned int aiNotifyEvent) {
        if (spCollection)
            spCollection->Notify(aiNotifyEvent);
    }

    virtual ~DebugVariableViewerExpandable() {
        this->rOverlay.RemoveWidget(pButtonBar);
        ButtonBarOwners.Remove(pButtonBar);
        if (spCollection) {
            IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
            spCollection = nullptr;
        }
    }

    static BSTHashMap<IBSButtonBar *, DebugVariableViewerExpandable<T> *> ButtonBarOwners;
protected:
    IBSButtonBar *pButtonBar;
    BSTSmartPointer<IDebugVariableCollection> spCollection;
};

template <class T>
BSTHashMap<IBSButtonBar *, DebugVariableViewerExpandable<T> *> DebugVariableViewerExpandable<T>::ButtonBarOwners;

template <class T>
class DebugVariableViewerExpandAsGraph : public DebugVariableViewerExpandable<T> {
public:
    DebugVariableViewerExpandAsGraph(IDebugOverlay &arOverlay, const BSFixedString &arName, const BSFixedString &arGraphType)
        : DebugVariableViewerExpandable<T>(arOverlay, arName), GraphType(arGraphType) {}
    virtual ~DebugVariableViewerExpandAsGraph() {}
    const BSFixedString &QGraphType() const { return GraphType; }
private:
    BSFixedString GraphType;
};
