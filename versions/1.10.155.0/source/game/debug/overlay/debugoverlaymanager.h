#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstsingleton.h"
#include "bsdiag/idebugvariablecollection.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/debugoverlaymanager.local.h"

class DebugOverlayManager : public IDebugVariableCollectionManager, public BSTSingletonSDM<DebugOverlayManager, BSTSingletonSDMOpStaticBuffer> {
public:
    // Both bases are singletons.
    typedef BSTSingletonSDM<DebugOverlayManager, ::BSTSingletonSDMOpStaticBuffer> SingletonType;
    using SingletonType::QInstance;
    using SingletonType::QInitialized;

    DebugOverlayManager();
    virtual ~DebugOverlayManager();
    void Kill();
    virtual bool AddCollection(BSTSmartPointer<IDebugVariableCollection> &aspRetCollection);
    virtual void RemoveCollection(const BSTSmartPointer<IDebugVariableCollection> &aspCollection);
    void RemoveOverlay(const BSTSmartPointer<DebugOverlayVariableCollection> &aspOverlay);
    void RepositionOverlays();
private:
    void PositionOverlay(const BSTSmartPointer<DebugOverlayVariableCollection> &aspOverlay);
    unsigned int ComputeOverlayWidth() const;
    BSTArray<BSTSmartPointer<DebugOverlayVariableCollection> > spOverlaysA;
    BSTPoint2<unsigned int> CurrentOverlayPosition;
};
