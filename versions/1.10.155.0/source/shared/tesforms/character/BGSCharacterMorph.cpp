#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/character/bgscharactermorph.h"

extern const char *ppWeightComponentNamesA[3];

namespace BGSCharacterMorph {

const char *GetWeightComponentName(WeightComponent aeComponent) {
    return ppWeightComponentNamesA[aeComponent];
}

void Transform::operator=(const Transform &arCopy) {
    kPosition = arCopy.kPosition;
    kRotation = arCopy.kRotation;
    kScale = arCopy.kScale;
}

}  // namespace BGSCharacterMorph
