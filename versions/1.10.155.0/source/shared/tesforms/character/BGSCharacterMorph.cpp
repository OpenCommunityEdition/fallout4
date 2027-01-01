#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/character/bgscharactermorph.h"

namespace BGSCharacterMorph {

void Transform::operator=(const Transform &arCopy) {
    kPosition = arCopy.kPosition;
    kRotation = arCopy.kRotation;
    kScale = arCopy.kScale;
}

}  // namespace BGSCharacterMorph
