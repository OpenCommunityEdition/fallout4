#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bsttuple.h"
#include "bsdiag/idebugvariablecollection.h"
#include "bsmenu/bsguioverlay.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/idebugoverlay.h"

class BSGUIWidget;
class DebugVariableViewer;
class IBSButtonBar;
class IBSTextWidget;

class DebugOverlayVariableCollection : public IDebugVariableCollection, public IDebugOverlay, public BSGUIOverlay {
public:
    struct LineInfo {
    private:
        LineInfo &operator=(const LineInfo &);
    public:
        LineInfo() { Height = 0; }

        unsigned int Height;
        BSTArray<BSGUIWidget *> pWidgetsA;
        BSFixedString ViewerName;
    };
    DebugOverlayVariableCollection();
    virtual ~DebugOverlayVariableCollection();
    void Init();
    void Kill();
    virtual void SetName(const BSFixedString &arName);
    virtual const BSFixedString &QName() const;
    virtual void Expand();
    virtual void Collapse();
    virtual bool IsExpanded() const;
    virtual unsigned int AddVariable(const BSFixedString &arName, const BSFixedString &arType);
    virtual void RemoveVariable(const BSFixedString &);
    virtual void MoveVariable(unsigned int aiOldLineIndex, unsigned int aiNewLineIndex);
    virtual void MoveVariable(const BSFixedString &arName, unsigned int aiNewLineIndex);
    virtual void SetEnable(const BSFixedString &, bool);
    virtual void StartGroup();
    virtual void EndGroup();
    virtual void Notify(unsigned int);
    virtual void GetMaxWidgetDimensions(BSTPoint2<unsigned int> &arRetDimensions) const;
    virtual void GetDefaultWidgetDimensions(BSTPoint2<unsigned int> &arRetDimensions) const;
    virtual BSGUIWidget *AddWidget(const BSFixedString &, const BSTPoint2<unsigned int> &, const BSTPoint2<unsigned int> &);
    virtual void RemoveWidget(BSGUIWidget *apWidget);
    void HideTitle();
    void ToggleExpandCollapse();
    void IncRef() { DoIncRef(); }
    unsigned int DecRef() { return DoDecRef(); }
private:
    virtual bool DoUpdateVariable(const BSFixedString &, const void *, unsigned int) const;
    void SetupTitleBar();
    void StartNewLine();
    void MoveToNextLine();
    void RemoveLine(unsigned int);
    void MoveWidget(BSGUIWidget *apWidget, const BSTPoint2<unsigned int> &arOffset);
    virtual void DoIncRef();
    virtual unsigned int DoDecRef();
    BSTArray<LineInfo *> Lines;
    BSTHashMap<BSGUIWidget *, unsigned int> WidgetToLineInfoMap;
    BSTHashMap<BSFixedString, BSTTuple<DebugVariableViewer *, BSFixedString> > Viewers;
    BSTPoint2<unsigned int> CurrentWidgetPosition;
    IBSTextWidget *pTitle;
    IBSButtonBar *pButtonBar;
    BSFixedString Name;
    bool bExpanded;
};
