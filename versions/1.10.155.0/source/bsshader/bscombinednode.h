#pragma once
#include "gamebryo/corelibs/nimain/ninode.h"

class NiUpdateData;

class BSCombinedNode : public NiNode {
public:
    BSCombinedNode();
    virtual ~BSCombinedNode();
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
#ifdef BETAVERSION
    virtual bool IsCombined() { return true; }
#endif
};
