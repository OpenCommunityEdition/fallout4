#pragma once
#include <functional>
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "sdk/jsoncpp/include/json/json.h"

class TESForm;

namespace CustomOverlay { namespace {

class GridSizeDefinition {
public:
    enum Type {
        Auto,
        Absolute,
        Ratio,
    };
    GridSizeDefinition();
    void SetAutoSize();
    void SetAbsoluteSize(unsigned int auiSize);
    void SetRatioSize(unsigned int auiPercent);
    GridSizeDefinition::Type QType() const;
    unsigned int GetAbsoluteSize() const;
    unsigned int GetRatioSize() const;
    unsigned int GetControlMeasureSize() const;
private:
    unsigned int uiSize;
    GridSizeDefinition::Type aeType;
};

class GridControl : public BaseControl {
public:
    enum Orientation {
        Horizontal,
        Vertical,
    };
    class GridChild {
        GridChild(const GridControl::GridChild &);
    public:
        GridChild(GridControl::GridChild *aOther);
        GridChild(std::unique_ptr<BaseControl, std::default_delete<BaseControl> >, BSTPoint2<unsigned int>);
    private:
        GridControl::GridChild &operator=(const GridControl::GridChild &);
    public:
        GridControl::GridChild &operator=(GridControl::GridChild *);
        std::unique_ptr<BaseControl, std::default_delete<BaseControl> > Control;
        BSTPoint2<unsigned int> GridPosition;
    };
private:
    GridControl(const GridControl &);
public:
    GridControl(ICustomOverlay &aParentOverlay, BaseControl *apParentControl);
    virtual ~GridControl();
protected:
    virtual bool SetUpControlImpl(const Json::Value &);
    virtual BSTPoint2<unsigned int> MeasureImpl(const BSTPoint2<unsigned int> &);
    virtual void ArrangeImpl(const BSTPoint2<unsigned int> &, const BSTPoint2<unsigned int> &);
    virtual void UpdateImpl(TESForm *);
    virtual void ShowImpl(bool);
private:
    GridControl &operator=(const GridControl &);
    BSTArray<GridControl::GridChild> ChildrenA;
    BSTArray<GridSizeDefinition> RowHeightsA;
    BSTArray<GridSizeDefinition> ColumnWidthsA;
    BSTArray<unsigned int> uiDesiredRowHeightsA;
    BSTArray<unsigned int> uiDesiredColumnWidthsA;
    unsigned int uiMinimumWidth;
    unsigned int uiMinimumHeight;
};

}}  // namespace CustomOverlay
