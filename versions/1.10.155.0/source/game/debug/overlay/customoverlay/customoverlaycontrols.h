#pragma once
#include <functional>
#include <memory>
#include "bscore/bstpoint2.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "sdk/jsoncpp/include/json/json.h"

class TESForm;

namespace CustomOverlay {

class BaseControl {
public:
    enum class VerticalAlignment {
        Top,
        Center,
        Bottom,
        Stretch,
    };
    enum class HorizontalAlignment {
        Left,
        Center,
        Right,
        Stretch,
    };
    virtual ~BaseControl();
protected:
    virtual bool SetUpControlImpl(const Json::Value &) = 0;
    virtual BSTPoint2<unsigned int> MeasureImpl(const BSTPoint2<unsigned int> &) = 0;
    virtual void ArrangeImpl(const BSTPoint2<unsigned int> &, const BSTPoint2<unsigned int> &) = 0;
    virtual void UpdateImpl(TESForm *) = 0;
    virtual void ShowImpl(bool) = 0;
    virtual bool GetForegroundColorImpl(unsigned int &);
private:
    BaseControl(const BaseControl &);
public:
    BaseControl(ICustomOverlay &aParentOverlay, BaseControl *apParentControl);
    bool SetUpControl(const Json::Value &aRoot, std::function<void(const char *)> aOutputError);
    void Measure(const BSTPoint2<unsigned int> &aAvailableSize);
    void Arrange(const BSTPoint2<unsigned int> &aPosition, const BSTPoint2<unsigned int> &aDimensions);
    void Update(TESForm *apContext);
    void Show(bool abShow);
    void ExecuteAction(const char *asAction);
    ICustomOverlay &QParentOverlay() { return ParentOverlay; }
    const ICustomOverlay &QParentOverlay() const { return ParentOverlay; }
    BaseControl *QParentControl() { return pParentControl; }
    const BaseControl *QParentControl() const { return pParentControl; }
    BSTPoint2<unsigned int> QDesiredSize() const { return DesiredSize; }
    const std::function<void(const char *)> &QOutputErrorFunc() const { return OutputErrorImpl; }
protected:
    unsigned int GetForegroundColor();
    void OutputError(const char *asErrorMsg);
private:
    BaseControl &operator=(const BaseControl &);
public:
    static const unsigned int uiInfinityC;
private:
    std::function<void(const char *)> OutputErrorImpl;
    ICustomOverlay &ParentOverlay;
    BaseControl *pParentControl;
    TESForm *pContextCache;
    BSTPoint2<unsigned int> DesiredSize;
    BSTPoint2<unsigned int> Position;
    BSTPoint2<unsigned int> Dimensions;
    BSFixedString sFormString;
    unsigned int uiHeight;
    unsigned int uiWidth;
    BSTPoint2<unsigned int> MarginLeftTop;
    BSTPoint2<unsigned int> MarginRightBottom;
    VerticalAlignment eVerticalAlignment;
    HorizontalAlignment eHorizontalAlignment;
};

class IControlFactory {
public:
    virtual std::unique_ptr<BaseControl> Create(ICustomOverlay &, BaseControl *) const = 0;
private:
    IControlFactory(const IControlFactory &);
public:
    IControlFactory() {}
protected:
    ~IControlFactory() {}
private:
    IControlFactory &operator=(const IControlFactory &);
};

void RegisterControlFactory(const BSFixedString &asName, IControlFactory *apFactory);
void RemoveControlFactory(const BSFixedString &asControlName);
std::unique_ptr<BaseControl> CreateControl(const Json::Value &aControlRoot, ICustomOverlay &aParentOverlay, BaseControl *apParentControl,
                                           const std::function<void(const char *)> &aOutputError);

// A global object of this type makes the control known under its name.
template <class Control>
class AutoRegisterControlFactory : private IControlFactory {
public:
    AutoRegisterControlFactory(const char *asControlName) { RegisterControlFactory(BSFixedString(asControlName), this); }
    ~AutoRegisterControlFactory() {}

    virtual std::unique_ptr<BaseControl> Create(ICustomOverlay &aParentOverlay, BaseControl *apParentControl) const {
        return std::unique_ptr<BaseControl>(new Control(aParentOverlay, apParentControl));
    }
private:
    AutoRegisterControlFactory(const AutoRegisterControlFactory &);
    AutoRegisterControlFactory &operator=(const AutoRegisterControlFactory &);
};

}  // namespace CustomOverlay
