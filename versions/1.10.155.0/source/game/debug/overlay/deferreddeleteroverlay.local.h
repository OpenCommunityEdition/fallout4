#pragma once
#include <functional>
#include <memory>
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/misc/deferreddeleter.h"

class IBSGraphWidget;
class IBSTextWidget;

namespace {

class GraphData {
    GraphData(const GraphData &);
public:
    GraphData(const BSFixedString &, float, float, float, unsigned int, unsigned int);
    const BSFixedString &QName() const;
    unsigned int QColor() const;
    float QAbsMax() const;
    void AddFrame(float);
    void DrawAbsolute(IBSGraphWidget &arGraph) const;
    void DrawRelative(IBSGraphWidget &arGraph) const;
private:
    GraphData &operator=(const GraphData &);
    BSTArray<BSTPoint2<float> > AbsGraphPoints;
    BSTArray<BSTPoint2<float> > RelativeGraphPoints;
    const BSFixedString Name;
    const float AbsMinValue;
    const float AbsMaxValue;
    const float RelativeSize;
    float LastValue;
    const unsigned int LineColor;
};

class LabeledGraph {
    LabeledGraph(const LabeledGraph &);
public:
    LabeledGraph(BasicOverlay &, const char *, const BSTPoint2<unsigned int> &, const BSTPoint2<unsigned int> &);
    IBSGraphWidget &QGraph() const;
    void Clear();
private:
    LabeledGraph &operator=(const LabeledGraph &);
    static const unsigned int LabelHeightC;
    static const float GraphXMinC;
    static const float GraphYMinC;
    static const float GraphXMaxC;
    static const float GraphYMaxC;
    static const float XSectionCountC;
    static const float YSectionCountC;
    IBSTextWidget *pLabel;
    IBSGraphWidget *pGraph;
};

class DeferredDeleterOverlay : public BasicOverlay, public BSTEventSink<DeferredDeleter::QueueStatusEvent> {
    DeferredDeleterOverlay(const DeferredDeleterOverlay &);
public:
    DeferredDeleterOverlay();
    virtual ~DeferredDeleterOverlay();
    virtual BSEventNotifyControl ProcessEvent(const DeferredDeleter::QueueStatusEvent &,
                                              BSTEventSource<DeferredDeleter::QueueStatusEvent> *);
    static const BSFixedString OverlayType;
protected:
    virtual void DoClose();
    virtual void Update();
private:
    DeferredDeleterOverlay &operator=(const DeferredDeleterOverlay &);
    GraphData *GetDataSet(const BSFixedString &aName);
    static const unsigned int WindowTopC;
    static const unsigned int WindowLeftC;
    static const BSTPoint2<unsigned int> WindowPosC;
    static const unsigned int WindowHeightC;
    static const unsigned int WindowWidthC;
    static const BSTPoint2<unsigned int> WindowSizeC;
    static const BasicOverlay::CInfo CInfoC;
    static const unsigned int TitleTopC;
    static const unsigned int TitleLeftC;
    static const BSTPoint2<unsigned int> TitlePosC;
    static const unsigned int TitleHeightC;
    static const unsigned int TitleWidthC;
    static const BSTPoint2<unsigned int> TitleSizeC;
    static const unsigned int LegendTopStartC;
    static const unsigned int LegendLeftC;
    static const unsigned int LegendItemWidthC;
    static const BSTPoint2<unsigned int> LegendStartPosC;
    static const unsigned int LegendItemHeightC;
    static const BSTPoint2<unsigned int> LegendItemSizeC;
    static const unsigned int GraphCtrlLeftC;
    static const unsigned int GraphCtrlHeightC;
    static const unsigned int GraphCtrlWidthC;
    static const BSTPoint2<unsigned int> GraphCtrlSizeC;
    static const unsigned int AbsGraphCtrlTopC;
    static const BSTPoint2<unsigned int> AbsGraphCtrlPosC;
    static const unsigned int RelativeGraphCtrlTopC;
    static const BSTPoint2<unsigned int> RelativeGraphCtrlPosC;
    static const float MinGraphValueC;
    static const float RelativeGraphRangeC;
    static const unsigned int NumGraphSamplesC;
    BSSpinLock DataLock;
    IBSTextWidget *pTitle;
    std::unique_ptr<LabeledGraph, std::default_delete<LabeledGraph> > spAbsoluteGraph;
    std::unique_ptr<LabeledGraph, std::default_delete<LabeledGraph> > spRelativeGraph;
    BSTArray<IBSTextWidget *> pGraphLegendLabels;
    BSTArray<std::unique_ptr<GraphData, std::default_delete<GraphData> > > DataSets;
};

}  // namespace
