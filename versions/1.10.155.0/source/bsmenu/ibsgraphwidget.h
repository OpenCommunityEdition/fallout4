#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bsmenu/bsguiwidget.h"

class BSScrapArrayAllocator;
class BSTArrayHeapAllocator;

class IBSGraphWidget : public BSGUIWidget {
public:
    virtual void SetAxisLabels(const char *, const char *) = 0;
    virtual void SetShowLabels(bool, bool) = 0;
    virtual void SetDrawBackground(bool, bool, bool) = 0;
    virtual void SetExtents(float, float, float, float, float, float) = 0;
    virtual void Clear() = 0;
    virtual void SetLineColor(unsigned int) = 0;
    virtual void SetLineWidth(unsigned char) = 0;
    virtual void PlotLine(const BSTArray<BSTPoint2<float, BSTPointDefaultOps<float> >> &) = 0;
    virtual void PlotLine(const BSTArray<BSTPoint2<float, BSTPointDefaultOps<float> >, BSScrapArrayAllocator> &) = 0;
};
