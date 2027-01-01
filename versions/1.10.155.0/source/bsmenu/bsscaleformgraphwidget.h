#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bsmenu/bsscaleformwidget.h"
#include "bsmenu/ibsgraphwidget.h"

class BSScrapArrayAllocator;
class BSTArrayHeapAllocator;
namespace Scaleform { namespace GFx { class Value; }}

class BSScaleformGraphWidget : public IBSGraphWidget {
public:
    class GraphLine {
    public:
        GraphLine(unsigned int auiNumPoints, unsigned int auiLineColor, unsigned char aucLineWidth);
        BSTArray<Scaleform::GFx::Value> DataPoints;
        unsigned int LineColor;
        unsigned char LineWidth;
    };
    BSScaleformGraphWidget();
    virtual ~BSScaleformGraphWidget();
protected:
    virtual void UpdateVisible(bool abVisible);
    virtual void SetAxisLabels(const char *apXLabel, const char *apYLabel);
    virtual void SetShowLabels(bool abShowXLabel, bool abShowYLabel);
    virtual void SetDrawBackground(bool abDrawWidgetBorder, bool abDrawPlotBorder, bool abDrawGraphGrid);
    virtual void SetExtents(float afXMax, float afXMin, float afXStep, float afYMax, float afYMin, float afYStep);
    virtual void Clear();
    virtual void SetLineColor(unsigned int auiColor);
    virtual void SetLineWidth(unsigned char aucWidth);
    virtual void PlotLine(const BSTArray<BSTPoint2<float, BSTPointDefaultOps<float> >, BSScrapArrayAllocator> &arData);
    virtual void PlotLine(const BSTArray<BSTPoint2<float, BSTPointDefaultOps<float> >> &arData);
    void RedrawGraph();
private:
    void PlotLineData(const BSScaleformGraphWidget::GraphLine &arLine);
    BSScaleformGraphWidget *GetThis() { return this; }
protected:
    BSScaleformWidget ScaleformWidget;
    BSTArray<BSScaleformGraphWidget::GraphLine> GraphLines;
    BSStringT<char, -1, DynamicMemoryManagementPol> XLabel;
    BSStringT<char, -1, DynamicMemoryManagementPol> YLabel;
    BSTPoint2<float, BSTPointDefaultOps<float> > MaxExtent;
    BSTPoint2<float, BSTPointDefaultOps<float> > MinExtent;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStep;
    unsigned int uiLineColor;
    unsigned char ucLineWidth;
    bool bShowXLabel;
    bool bShowYLabel;
    bool bDrawWidgetBorder;
    bool bDrawPlotBorder;
    bool bDrawGraphGrid;
};
