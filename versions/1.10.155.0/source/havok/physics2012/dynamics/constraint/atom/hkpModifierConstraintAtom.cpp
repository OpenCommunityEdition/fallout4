#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/dynamics/constraint/atom/hkpmodifierconstraintatom.h"
#include "havok/physics2012/internal/solver/simpleconstraints/hkpsimpleconstraintutil.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

extern hkpBodyVelocity s_bodyVelocities[2];

void hkpMassChangerModifierConstraintAtom::collisionResponseEndCallback(const hkContactPoint &arContactPoint, float afValue,
                                                                        hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput,
                                                                        hkpBodyVelocity &arBodyVelocity,
                                                                        hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput2,
                                                                        hkpBodyVelocity &arBodyVelocity2) {}

void hkpSoftContactModifierConstraintAtom::collisionResponseBeginCallback(const hkContactPoint &arContactPoint,
                                                                          hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput, hkpBodyVelocity &arBodyVelocity, hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput2, hkpBodyVelocity &arBodyVelocity2) {
    s_bodyVelocities[0] = arBodyVelocity;
    s_bodyVelocities[1] = arBodyVelocity2;
}
