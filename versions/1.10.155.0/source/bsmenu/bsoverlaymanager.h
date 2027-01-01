#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/bsoverlayrenderinfo.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSGUIOverlay;
class BSOverlayManager;
class BSTArrayHeapAllocator;
class InputEvent;
class MenuModeChangeEvent;
template <class T, class U> class BSTPoint2;
template <class T> class BSTEventSource;
template <class T> class BSTPointDefaultOps;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSOverlayManager : public BSTSingletonSDM<BSOverlayManager, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver, public BSTEventSink<MenuModeChangeEvent> {
public:
    BSOverlayManager();
    virtual ~BSOverlayManager();
    bool AddOverlay(const BSFixedString & arType, BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> & aspOverlay);
    void AddOverlay(const BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> & aspOverlay);
    bool RemoveOverlay(const char * aspOverlay);
    bool RemoveOverlay(const BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> & aspOverlay);
    void GetOverlay(const char * apOverlayName, BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> & arOverlay);
    bool ShowOverlay(const char * aspOverlay);
    bool ShowOverlay(const BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> & aspOverlay);
    bool HideOverlay(const char * aspOverlay);
    bool HideOverlay(const BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> & aspOverlay);
    void UpdateOverlayVisibility();
    void SetRenderOverlays(bool abRender);
    bool QRenderingOverlays() const;
    bool SetOverlayPosition(const char * apOverlay, const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & arPosition);
    bool SetOverlayDimensions(const char * apOverlay, const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & arDimensions);
    bool QShowingOverlays() { return bShowingOverlays; }
    const BSTArray<BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & QOverlays() const {
        return Overlays;
    }
    bool GetFocusedOverlay(BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> & aspFocusedOverlay) const;
    bool ChangeOverlayFocus(bool abNext);
    void RestoreOverlayFocus();
    void ClearOverlayFocus();
    bool QOverlayFocus() const;
    void Update();
    virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
    void SetFocusedOverlay(BSGUIOverlay * apNewFocus);
private:
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    BSTArray<BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Overlays;  // 0x20
    BSOverlayRenderInfo RenderInfo;  // 0x38
    BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> spFocusedOverlay;  // 0x48
    BSGUIOverlay * pPreviousOverlayFocus;  // 0x50
    bool bShowingOverlays;  // 0x58
};
