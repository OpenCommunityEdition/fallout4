#pragma once
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace BSAttachTechniques {

struct AttachTechniqueInput {
    virtual ~AttachTechniqueInput();
    virtual void Clear();
    AttachTechniqueInput() : uiAttachPoint(0) {}
    void SetRoot(NiNode *apRoot) { spRoot = NiPointer<NiNode>(apRoot); }
    const NiPointer<NiNode> &QRoot() const { return spRoot; }
    void SetAttaching(NiAVObject *apAttaching) { spAttaching = NiPointer<NiAVObject>(apAttaching); }
    const NiPointer<NiAVObject> &QAttaching() const { return spAttaching; }
    void SetAttachPoint(unsigned int auiAttachPoint) { uiAttachPoint = auiAttachPoint; }
    unsigned int QAttachPoint() const { return uiAttachPoint; }

protected:
    NiPointer<NiNode> spRoot;
    NiPointer<NiAVObject> spAttaching;
    unsigned int uiAttachPoint;
};

class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
    virtual bool Attach(const AttachTechniqueInput &) = 0;
    virtual bool Detach(const AttachTechniqueInput &);
    virtual void Init();
    BSAttachTechnique() {}
};

static BSTHashMap<BSFixedString, BSAttachTechnique *> AttachTechniqueM;

}  // namespace BSAttachTechniques
