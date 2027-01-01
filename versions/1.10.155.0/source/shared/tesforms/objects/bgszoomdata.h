#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"

class BGSZoomData;
class TESFile;
class TESImageSpaceModifier;

class BGSZoomData : public TESForm {
public:
    enum Overlay {
        ZO_DEFAULT,
        ZO_FINE,
        ZO_DUPLEX,
        ZO_GERMAN,
        ZO_DOT,
        ZO_MILDOT,
        ZO_CIRCLE,
        ZO_OLD_RANGEFIND,
        ZO_MODERN_RANGEFIND,
        ZO_SVD,
        ZO_HAND_PAINTED,
        ZO_BINOCULARS,
        ZO_CROSS,
        ZO_DOUBLE_ZERO,
        ZO_RANGEFINDER_1,
        ZO_RANGEFINDER_2,
        ZO_RECTANGLE,
        ZO_COUNT,
    };
    struct Data {
        Data(const BGSZoomData::Data &arCopy);
        Data();
        BGSZoomData::Data &operator=(const BGSZoomData::Data &arCopy);
        ~Data();
        float fFOVMult;
        unsigned int uiOverlay;
        unsigned int uiISModFormID;
        NiPoint3 CameraOffset;
    };
    BGSZoomData(const BGSZoomData &arCopy);
    BGSZoomData();
    virtual void InitializeData();
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void Copy(TESForm *apCopy);
    static const float fDefaultFOVMult;
    BGSZoomData::Data ZoomData;
    TESImageSpaceModifier *pISMod;
};
