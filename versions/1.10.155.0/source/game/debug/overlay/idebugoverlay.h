#pragma once
#include "bscore/bstpoint2.h"

class BSFixedString;
class BSGUIWidget;

class IDebugOverlay {
public:
    virtual ~IDebugOverlay() {}
    virtual void GetMaxWidgetDimensions(BSTPoint2<unsigned int> &) const = 0;
    virtual void GetDefaultWidgetDimensions(BSTPoint2<unsigned int> &) const = 0;
    virtual BSGUIWidget *AddWidget(const BSFixedString &, const BSTPoint2<unsigned int> &, const BSTPoint2<unsigned int> &) = 0;
    virtual void RemoveWidget(BSGUIWidget *) = 0;
    virtual bool IsExpanded() const = 0;
protected:
    virtual void DoIncRef() = 0;
    virtual unsigned int DoDecRef() = 0;
public:
    IDebugOverlay() {}
    void IncRef() { DoIncRef(); }
    unsigned int DecRef() { return DoDecRef(); }
};
