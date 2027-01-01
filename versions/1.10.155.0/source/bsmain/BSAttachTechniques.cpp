#include "bsmain/bsattachtechniques.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"

namespace BSAttachTechniques {

AttachTechniqueInput::~AttachTechniqueInput() {}

void AttachTechniqueInput::Clear() {
    spRoot = 0;
    spAttaching = 0;
    uiAttachPoint = 0;
}

BSAttachTechnique::~BSAttachTechnique() {}

bool BSAttachTechnique::Detach(const AttachTechniqueInput &arAttachTechniqueInput) {
    return true;
}

void BSAttachTechnique::Init() {}

}  // namespace BSAttachTechniques
