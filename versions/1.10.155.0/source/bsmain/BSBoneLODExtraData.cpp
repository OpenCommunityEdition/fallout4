#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.inl"
#include "bsmain/bsbonelodextradata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

const BSFixedString BSBoneLODExtraData::TagS("BSBoneLOD");

BSBoneLODExtraData::BSBoneLODExtraData() {
    SetName(TagS);
}

BSBoneLODExtraData::~BSBoneLODExtraData() {}

void BSBoneLODExtraData::AddBoneLODData(const BSBoneLODTuple &arBoneLOD) { SortedInsert(BoneLODA, arBoneLOD); }

NiObject *BSBoneLODExtraData::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSBoneLODExtraData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSBoneLODExtraData::RegisterStreamables(NiStream &arStream) {
    bool retVal = NiExtraData::RegisterStreamables(arStream);
    if (retVal) {
        for (BSBoneLODTuple &it : BoneLODA) {
            retVal = arStream.RegisterFixedString(it.QBoneName());
            if (!retVal)
                break;
        }
    }
    return retVal;
}

void BSBoneLODExtraData::SaveBinary(NiStream &arStream) {
    NiExtraData::SaveBinary(arStream);
    unsigned int uiboneLODCount = BoneLODA.QSize();
    NiBinaryStream *ostr = &arStream.Ostr();
    NiStreamSaveBinary(arStream, uiboneLODCount);
    for (unsigned int ui = 0; ui < uiboneLODCount; ++ui) {
        ostr = &arStream.Ostr();
        BSBoneLODTuple *entry = &BoneLODA[ui];
        ostr->Write(entry, 4);
        arStream.SaveFixedString(entry->QBoneName());
    }
}

bool BSBoneLODExtraData::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

namespace CreateNS_BSBoneLODExtraData {

NiObject *Create() {
    return BSBoneLODExtraData::CreateObject();
}

}  // namespace CreateNS_BSBoneLODExtraData

void BSBoneLODExtraData::Init() {
    SetName(TagS);
}

bool BSBoneLODTuple::RegisterStreamables(NiStream &arStream) const {
    return arStream.RegisterFixedString(BoneName);
}

void BSBoneLODTuple::LoadBinary(NiStream &arStream) {
    arStream.Istr().Read(this, 4);
    arStream.LoadFixedString(BoneName);
}

void BSBoneLODTuple::SaveBinary(NiStream &arStream) {
    unsigned __int64 written = arStream.Ostr().Write(this, 4);
    arStream.SaveFixedString(BoneName);
}
