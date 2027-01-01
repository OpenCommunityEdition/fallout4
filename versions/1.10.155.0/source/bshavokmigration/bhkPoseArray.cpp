#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkposearray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkPoseArray.cpp"

NiImplementRTTI(bhkPoseArray, NiObject);

bhkPoseArray::bhkPose::~bhkPose() {}

bhkPoseArray::bhkPoseArray(unsigned int auiNumBones, BSFixedString *apBoneNameA, unsigned int auiNumPose,
                           bhkPoseArray::bhkPose **apPoseA) : uiNumBones(auiNumBones), BoneNameA(apBoneNameA), uiNumPose(auiNumPose),
                           PoseA(apPoseA) {}

bhkPoseArray::bhkPoseArray() :
    uiNumBones(0),
    BoneNameA(0),
    uiNumPose(0),
    PoseA(0) {
}

namespace CreateNS_bhkPoseArray {

NiObject *Create() {
    return bhkPoseArray::CreateObject();
}

}  // namespace CreateNS_bhkPoseArray

NiObject *bhkPoseArray::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 83);
    return new bhkPoseArray;
}

void bhkPoseArray::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

void bhkPoseArray::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, uiNumBones);
    for (unsigned int i = 0; i < uiNumBones; ++i)
        arStream.SaveFixedString(BoneNameA[i]);
    NiStreamSaveBinary(arStream, uiNumPose);
    for (unsigned int j = 0; j < uiNumPose; ++j)
        PoseA[j]->SaveBinary(arStream);
}
