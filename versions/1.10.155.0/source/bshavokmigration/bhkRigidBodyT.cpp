#include "bshavokmigration/bhkrigidbody.h"
#include "bshavokmigration/bhkrigidbodyt.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"

NiImplementRTTI(bhkRigidBodyT, bhkRigidBody);

bhkRigidBodyT::~bhkRigidBodyT() {
    Kill();
    --iCount;
}

namespace CreateNS_bhkRigidBodyT {

NiObject *Create() {
    return bhkRigidBodyT::CreateObject();
}

}  // namespace CreateNS_bhkRigidBodyT

hkTransformf &bhkRigidBodyT::GetTransform(hkTransformf &arTrans) {
    GetPosition(arTrans.getTranslation());
    hkQuaternionf kQuaternionf;
    GetRotation(kQuaternionf);
    arTrans.getRotation().set(kQuaternionf);
    return arTrans;
}
