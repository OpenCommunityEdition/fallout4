#pragma once
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgslocalizedstring.h"

class BGSTransform;
class TESBoundObject;
class TESFile;

class TESLoadScreen : public TESForm {
public:
    struct LoadNIFData {
        LoadNIFData() : pLoadNIF(0), pTransform(0) {
            pRotationConstraintsA[0] = -180;
            pRotationConstraintsA[1] = 180;
            pZoomConstraintsA[0] = -1.0f;
            pZoomConstraintsA[1] = 1.0f;
        }
        TESBoundObject *pLoadNIF;
        short pRotationConstraintsA[2];
        TESModel CameraPath;
        BGSTransform *pTransform;
        float pZoomConstraintsA[2];
    };
    TESLoadScreen();
    virtual ~TESLoadScreen();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    bool GetDisplaysOnMainMenu() const { return (GetFormFlags() >> 10) & 1; }
    void SetDisplaysOnMainMenu(bool abVal);
    TESModel *QCameraPath() const {
        if (pLoadNIFData)
            return &pLoadNIFData->CameraPath;
        return 0;
    }
    float QCameraMinRotationConstraint() const {
        return pLoadNIFData ? static_cast<float>(pLoadNIFData->pRotationConstraintsA[0]) : -180.0f;
    }
    float QCameraMaxRotationConstraint() const {
        return pLoadNIFData ? static_cast<float>(pLoadNIFData->pRotationConstraintsA[1]) : 180.0f;
    }
    float QMinZoom() const { return pLoadNIFData ? pLoadNIFData->pZoomConstraintsA[0] : -1.0f; }
    float QMaxZoom() const { return pLoadNIFData ? pLoadNIFData->pZoomConstraintsA[1] : 1.0f; }
    BGSTransform *QTransform() const { return pLoadNIFData ? pLoadNIFData->pTransform : 0; }
    void SetTransform(BGSTransform *);
    bool QNoRotation() const { return (GetFormFlags() & 0x8000) ? true : false; }
    void SetNoRotation(bool);
    bool CanDisplay() const;
    bool IsDefaultLoadScreen() const;
    bool HasLoadNIF() const { return pLoadNIFData && pLoadNIFData->pLoadNIF; }
    const TESModel *GetLoadNIF() const;
    const char *GetLoadingText() const;
protected:
    TESCondition Conditions;
    TESLoadScreen::LoadNIFData *pLoadNIFData;
    BGSLocalizedString LoadingText;
};
