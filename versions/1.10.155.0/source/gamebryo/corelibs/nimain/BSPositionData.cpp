#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bspositiondata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

const BSFixedString BSPositionData::TagS("BSPosData");

NiObject *BSPositionData::CreateClone(NiCloningProcess &) {
    return this;
}

void BSPositionData::LoadBinary(NiStream &arStream) {
    NiExtraData::LoadBinary(arStream);
    int iValue = 0;
    NiStreamLoadBinary(arStream, iValue);
    LoadData(arStream, iValue);
}

void BSPositionData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSPositionData::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

void BSPositionData::SaveBinary(NiStream &arStream) {
    NiExtraData::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, uiSize);
    unsigned int n = uiSize;
    if (n) {
        unsigned int bytes = static_cast<unsigned __int64>(n) * 2;
        arStream.Ostr().Write(pData, bytes);
    }
}

bool BSPositionData::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

namespace CreateNS_BSPositionData {

NiObject *Create() {
    return BSPositionData::CreateObject();
}

}  // namespace CreateNS_BSPositionData
