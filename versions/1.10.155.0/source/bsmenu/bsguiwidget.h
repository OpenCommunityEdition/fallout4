#pragma once
#include "bscore/bstpoint2.h"

class BSGUIOverlay;
template <class T> class BSTPointDefaultOps;

class BSGUIWidget {
public:
    struct Info {
        Info() {}
        Info(const BSTPoint2<unsigned int> &arPosition, const BSTPoint2<unsigned int> &arDimensions)
            : Position(arPosition), Dimensions(arDimensions) {}
        BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > Position;  // 0x0
        BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > Dimensions;  // 0x8
    };
    virtual ~BSGUIWidget();
    virtual void UpdateVisible(bool) {}
    void Init(BSGUIOverlay & arOverlay, const BSGUIWidget::Info & arInfo);
    BSGUIOverlay * QOverlay() const { return pOverlay; }
    const BSGUIWidget::Info & QInfo() const { return WidgetInfo; }
    void SetPosition(const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & arPosition);
    unsigned int QPosX() const { return WidgetInfo.Position.x; }
    unsigned int QPosY() const { return WidgetInfo.Position.y; }
    void SetDimensions(const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & arDimensions);
    unsigned int QWidth() const { return WidgetInfo.Dimensions.x; }
    unsigned int QHeight() const { return WidgetInfo.Dimensions.y; }
    void SetVisible(bool abVisible) {
        if (abVisible != bVisible) {
            bVisible = abVisible;
            UpdateVisible(abVisible);
        }
    }
    bool QVisible() const { return bVisible; }
    void UpdateVisible() { UpdateVisible(bVisible); }
protected:
    BSGUIWidget();
private:
    BSGUIWidget::Info WidgetInfo;  // 0x8
    BSGUIOverlay * pOverlay;  // 0x18
    bool bVisible;  // 0x20
};
