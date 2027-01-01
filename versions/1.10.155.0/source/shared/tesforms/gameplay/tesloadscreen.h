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
        LoadNIFData();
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
    bool GetDisplaysOnMainMenu() const;
    void SetDisplaysOnMainMenu(bool abVal);
    TESModel *QCameraPath() const;
    float QCameraMinRotationConstraint() const;
    float QCameraMaxRotationConstraint() const;
    float QMinZoom() const;
    float QMaxZoom() const;
    BGSTransform *QTransform() const;
    void SetTransform(BGSTransform *);
    bool QNoRotation() const;
    void SetNoRotation(bool);
    bool CanDisplay() const;
    bool IsDefaultLoadScreen() const;
    bool HasLoadNIF() const;
    const TESModel *GetLoadNIF() const;
    const char *GetLoadingText() const;
protected:
    TESCondition Conditions;
    TESLoadScreen::LoadNIFData *pLoadNIFData;
    BGSLocalizedString LoadingText;
};
