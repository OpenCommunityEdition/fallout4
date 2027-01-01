#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"

class BSTransformDeltaEvent;
struct BSAnimationGraphEvent;
struct BSSubGraphActivationUpdate;

struct BSAnimationGraphEvent {
private:
    BSAnimationGraphEvent(const BSAnimationGraphEvent &);
public:
    BSAnimationGraphEvent(const BSFixedString & arTagC, const BSFixedString & arPayloadC, const __int64 auiHolderIDC)
        : uiHolderIDC(auiHolderIDC), TagC(arTagC), PayloadC(arPayloadC) {}

    BSAnimationGraphEvent(const BSFixedString & arTagC, const __int64 auiHolderIDC) : uiHolderIDC(auiHolderIDC), TagC(arTagC) {}
private:
    BSAnimationGraphEvent & operator=(const BSAnimationGraphEvent &);
public:
    const __int64 uiHolderIDC;  // 0x0
    const BSFixedString TagC;  // 0x8
    const BSFixedString PayloadC;  // 0x10
};

class BSTransformDeltaEvent {
    BSTransformDeltaEvent(const BSTransformDeltaEvent &);
public:
    BSTransformDeltaEvent(const NiTransform & arnimTransformC, const hkQsTransformf & arStartTransformC, const hkQsTransformf & arEndTransformC)
        : nimTransformC(arnimTransformC), StartTransformC(arStartTransformC), EndTransformC(arEndTransformC) {}
    const NiTransform & getTransform() const { return nimTransformC; }
    const hkQsTransformf & QStartTransform() const { return StartTransformC; }
    const hkQsTransformf & QEndTransform() const { return EndTransformC; }
private:
    BSTransformDeltaEvent & operator=(const BSTransformDeltaEvent &);
    const NiTransform nimTransformC;  // 0x0
    const hkQsTransformf StartTransformC;  // 0x40
    const hkQsTransformf EndTransformC;  // 0x70
};

struct BSSubGraphActivationUpdate {
    BSSubGraphActivationUpdate(const BSSubGraphActivationUpdate &);
    BSSubGraphActivationUpdate(const SubgraphIdentifier & arIdentifierC, const bool abActivatedC)
        : IdentifierC(arIdentifierC), bActivatedC(abActivatedC) {}
    BSSubGraphActivationUpdate & operator=(const BSSubGraphActivationUpdate &);
    const SubgraphIdentifier IdentifierC;  // 0x0
    const bool bActivatedC;  // 0x8
};

struct BSMovementDataChangedEvent {
    BSMovementDataChangedEvent() {}
};

struct BSActiveGraphIfInactiveEvent {
    BSActiveGraphIfInactiveEvent() {}
};
