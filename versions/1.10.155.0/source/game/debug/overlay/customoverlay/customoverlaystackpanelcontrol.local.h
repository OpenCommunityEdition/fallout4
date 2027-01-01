#pragma once
#include <functional>
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "sdk/jsoncpp/include/json/json.h"

class TESForm;

namespace CustomOverlay { namespace {

class StackPanelControl : public BaseControl {
public:
    enum Orientation {
        Horizontal,
        Vertical,
    };
private:
    StackPanelControl(const StackPanelControl &);
public:
    StackPanelControl(ICustomOverlay &aParentOverlay, BaseControl *apParentControl);
    virtual ~StackPanelControl();
protected:
    virtual bool SetUpControlImpl(const Json::Value &);
    virtual BSTPoint2<unsigned int> MeasureImpl(const BSTPoint2<unsigned int> &);
    virtual void ArrangeImpl(const BSTPoint2<unsigned int> &, const BSTPoint2<unsigned int> &);
    virtual void UpdateImpl(TESForm *);
    virtual void ShowImpl(bool);
private:
    StackPanelControl &operator=(const StackPanelControl &);
    static const BSFixedString sVerticalOrientationC;
    static const BSFixedString sHorizontalOrientationC;
    BSTArray<std::unique_ptr<BaseControl, std::default_delete<BaseControl> > > ChildrenA;
    StackPanelControl::Orientation eOrientation;
};

}}  // namespace CustomOverlay
