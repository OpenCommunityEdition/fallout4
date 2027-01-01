#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiNode;
namespace BSAttachTechniques { struct AttachTechniqueInput; }

namespace BSAttachTechniques {

struct AttachTechniqueInput {
    virtual ~AttachTechniqueInput();
    virtual void Clear();
    AttachTechniqueInput();
    void SetRoot(NiNode * apRoot);
    const NiPointer<NiNode> & QRoot() const;
    void SetAttaching(NiAVObject * apAttaching);
    const NiPointer<NiAVObject> & QAttaching() const;
    void SetAttachPoint(unsigned int auiAttachPoint);
    unsigned int QAttachPoint() const;
protected:
    NiPointer<NiNode> spRoot;  // 0x8
    NiPointer<NiAVObject> spAttaching;  // 0x10
    unsigned int uiAttachPoint;  // 0x18
};

class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
    virtual bool Attach(const BSAttachTechniques::AttachTechniqueInput &) = 0;
    virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput &);
    virtual void Init();
    BSAttachTechnique();
};

}  // namespace BSAttachTechniques
