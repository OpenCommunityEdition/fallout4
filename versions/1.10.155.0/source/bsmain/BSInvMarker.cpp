#include "bsmain/bsinvmarker.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern const float NI_TWO_PI;

BSInvMarker::BSInvMarker() {
    SetName(TagS);
}

BSInvMarker::~BSInvMarker() {}

NiObject *BSInvMarker::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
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
