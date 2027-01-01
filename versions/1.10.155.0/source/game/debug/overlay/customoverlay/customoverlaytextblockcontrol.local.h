#pragma once
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "sdk/jsoncpp/include/json/json.h"

class IBSTextWidget;
class TESForm;

namespace CustomOverlay { namespace {

class TextBlockControl : public BaseControl {
    TextBlockControl(const TextBlockControl &);
public:
    TextBlockControl(ICustomOverlay &, BaseControl *);
    virtual ~TextBlockControl();
protected:
    virtual bool SetUpControlImpl(const Json::Value &);
    virtual BSTPoint2<unsigned int> MeasureImpl(const BSTPoint2<unsigned int> &);
    virtual void ArrangeImpl(const BSTPoint2<unsigned int> &aPosition, const BSTPoint2<unsigned int> &aDimensions);
    virtual void UpdateImpl(TESForm *);
    virtual void ShowImpl(bool abShow);
private:
    TextBlockControl &operator=(const TextBlockControl &);
    static const BSFixedString sTextAlignLeftC;
    static const BSFixedString sTextAlignRightC;
    static const BSFixedString sTextAlignCenterC;
    IBSTextWidget *pTextWidget;
    BSFixedStringCS sJsonText;
};

}}  // namespace CustomOverlay
