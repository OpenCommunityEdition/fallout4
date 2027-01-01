#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguiwidget.h"
#include "bssystem/bstsmartpointer.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class BSOverlayRenderInfo;
class BSTArrayHeapAllocator;
class IBSTextWidget;
class IDEvent;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSTPointDefaultOps;

class BSGUIOverlay : public BSIntrusiveRefCounted {
public:
    struct Info {
        Info(const BSTPoint2<unsigned int> &arPosition, const BSTPoint2<unsigned int> &arDimensions)
            : Position(arPosition), Dimensions(arDimensions) {}
        BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > Position;  // 0x0
        BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > Dimensions;  // 0x8
    };
    virtual ~BSGUIOverlay();
    virtual void Update() {}
    virtual void ProcessInput(const IDEvent &) {}
    virtual void ProcessInput(const BSFixedString &) {}
    virtual void ProcessInput(char) {}
    virtual void NotifyMenuMode(bool) {}
    virtual void SetUserData(void *) {}
protected:
    virtual void DoSetPosition() {}
    virtual void DoSetDimensions() {}
    virtual void DoSetFocus(bool) {}
public:
    const BSOverlayRenderInfo * QRenderInfo() const { return pRenderInfo; }
    bool Show(BSOverlayRenderInfo & arRenderInfo);
    bool QShown() const { return bShown; }
    bool UpdateVisibility();
    bool QRequiresVisibilityUpdate() const { return bUpdateVisibility; }
    bool Hide();
    void SetShowInstanceName(bool abTF);
    bool GetOverlayObj(Scaleform::GFx::Value & arOverlayObj) const;
    bool IsOverlayObjectValid() const;
    void SetOverlayObj(Scaleform::GFx::Value & arOverlayObj);
    const BSGUIOverlay::Info & QInfo() const { return OverlayInfo; }
    void SetInfo(const BSGUIOverlay::Info & arInfo);
    void SetPosition(const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & arPosition);
    void SetDimensions(const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & arDimensions);
    const char * QName() const { return Name.QString(); }
    const char * QType() const { return pType; }
    void SetID(unsigned int auiInstance);
    BSGUIWidget * AddWidget(const BSFixedString & arWidgetType, const BSGUIWidget::Info & arInfo);
    void RemoveWidget(BSGUIWidget * apWidget);
    void RemoveAllWidgets();
    void SetFocus(bool abHasFocus);
    bool QHasFocus() const { return bHasFocus; }
protected:
    BSGUIOverlay(const char * apType);
private:
    BSGUIOverlay::Info OverlayInfo;  // 0xc
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;  // 0x20
    const char * pType;  // 0x30
    BSTArray<BSGUIWidget *, BSTArrayHeapAllocator> Widgets;  // 0x38
    BSOverlayRenderInfo * pRenderInfo;  // 0x50
    IBSTextWidget * pInstanceName;  // 0x58
    Scaleform::GFx::Value OverlayObj;  // 0x60
    bool bShown;  // 0x80
    bool bUpdateVisibility;  // 0x81
    bool bHasFocus;  // 0x82
};
