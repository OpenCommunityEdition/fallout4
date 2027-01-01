#include "bsmain/bsinvmarker.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern const float NI_TWO_PI;

const BSFixedString BSInvMarker::TagS("INV");

BSInvMarker::BSInvMarker() {
    SetName(TagS);
}

BSInvMarker::~BSInvMarker() {}

NiObject *BSInvMarker::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSInvMarker::CopyMembers(BSInvMarker *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
    InvMarkerData data = Mark;
    pDest->Mark = data;
}

void BSInvMarker::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSInvMarker::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

void BSInvMarker::SaveBinary(NiStream &arStream) {
    NiExtraData::SaveBinary(arStream);
    Mark.SaveBinary(arStream);
}

bool BSInvMarker::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

namespace CreateNS_BSInvMarker {

NiObject *Create() {
    return BSInvMarker::CreateObject();
}

}  // namespace CreateNS_BSInvMarker

void BSInvMarker::Init() {
    SetName(TagS);
}

unsigned short InvMarkerData::ClampRotation(float afRot) {
    float fValue = afRot;
    if (afRot < 0.0f) {
        float fValue2 = afRot;
        do {
            fValue2 = fValue2 + NI_TWO_PI;
        } while (fValue2 < 0.0f);
        fValue = fValue2;
    }
    float fValue3 = fValue;
    for (; fValue3 >= NI_TWO_PI; fValue3 = fValue3 - NI_TWO_PI)
        ;
    return static_cast<unsigned short>(static_cast<__int64>(fValue3 * 1000.0f));
}

void InvMarkerData::SetXRot(float afRot) {
    float fValue = afRot;
    if (afRot < 0.0f) {
        float fValue2 = afRot;
        do {
            fValue2 = fValue2 + NI_TWO_PI;
        } while (fValue2 < 0.0f);
        fValue = fValue2;
    }
    float fValue3 = fValue;
    if (fValue >= NI_TWO_PI) {
        float fValue4 = fValue;
        do {
            fValue4 = fValue4 - NI_TWO_PI;
        } while (fValue4 >= NI_TWO_PI);
        fValue3 = fValue4;
    }
    usXRot = static_cast<unsigned short>(static_cast<__int64>(fValue3 * 1000.0f));
}

void InvMarkerData::SetYRot(float afRot) {
    float fValue = afRot;
    if (afRot < 0.0f) {
        float fValue2 = afRot;
        do {
            fValue2 = fValue2 + NI_TWO_PI;
        } while (fValue2 < 0.0f);
        fValue = fValue2;
    }
    float fValue3 = fValue;
    if (fValue >= NI_TWO_PI) {
        float fValue4 = fValue;
        do {
            fValue4 = fValue4 - NI_TWO_PI;
        } while (fValue4 >= NI_TWO_PI);
        fValue3 = fValue4;
    }
    usYRot = static_cast<unsigned short>(static_cast<__int64>(fValue3 * 1000.0f));
}

void InvMarkerData::SetZRot(float afRot) {
    float fValue = afRot;
    if (afRot < 0.0f) {
        float fValue2 = afRot;
        do {
            fValue2 = fValue2 + NI_TWO_PI;
        } while (fValue2 < 0.0f);
        fValue = fValue2;
    }
    float fValue3 = fValue;
    if (fValue >= NI_TWO_PI) {
        float fValue4 = fValue;
        do {
            fValue4 = fValue4 - NI_TWO_PI;
        } while (fValue4 >= NI_TWO_PI);
        fValue3 = fValue4;
    }
    usZRot = static_cast<unsigned short>(static_cast<__int64>(fValue3 * 1000.0f));
}

void InvMarkerData::SetScale(float afScale) {
    fScale = afScale;
}

void InvMarkerData::LoadBinary(NiStream &arStream) {
    NiBinaryStream *s = &arStream.Istr();
    NiStreamLoadBinary(arStream, usXRot);
    s = &arStream.Istr();
    NiStreamLoadBinary(arStream, usYRot);
    s = &arStream.Istr();
    NiStreamLoadBinary(arStream, usZRot);
    s = &arStream.Istr();
    s->Read(this, 4);
}

void InvMarkerData::SaveBinary(NiStream &arStream) {
    NiStreamSaveBinary(arStream, usXRot);
    NiStreamSaveBinary(arStream, usYRot);
    NiStreamSaveBinary(arStream, usZRot);
    arStream.Ostr().Write(this, 4);
}
