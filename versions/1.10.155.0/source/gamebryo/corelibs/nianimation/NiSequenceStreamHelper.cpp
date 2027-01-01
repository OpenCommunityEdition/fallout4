#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nisequencestreamhelper.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiSequenceStreamHelper.cpp"

namespace CreateNS_NiSequenceStreamHelper {

NiObject *Create() {
    return NiSequenceStreamHelper::CreateObject();
}

}  // namespace CreateNS_NiSequenceStreamHelper

NiObject *NiSequenceStreamHelper::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 25);
    return new NiSequenceStreamHelper;
}

void NiSequenceStreamHelper::LoadBinary(NiStream &stream) {
    NiObjectNET::LoadBinary(stream);
}

void NiSequenceStreamHelper::LinkObject(NiStream &stream) {
    NiObjectNET::LinkObject(stream);
}

bool NiSequenceStreamHelper::RegisterStreamables(NiStream &stream) {
    return NiObjectNET::RegisterStreamables(stream);
}

void NiSequenceStreamHelper::SaveBinary(NiStream &stream) {
    NiObjectNET::SaveBinary(stream);
}

bool NiSequenceStreamHelper::IsEqual(NiObject *pObject) {
    return NiObjectNET::IsEqual(pObject);
}
