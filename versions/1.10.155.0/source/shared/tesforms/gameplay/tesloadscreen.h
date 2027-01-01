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
        TESBoundObject * pLoadNIF;  // 0x0
        short pRotationConstraintsA[2];  // 0x8
        TESModel CameraPath;  // 0x10
        BGSTransform * pTransform;  // 0x40
        float pZoomConstraintsA[2];  // 0x48
    };
    TESLoadScreen();
    virtual ~TESLoadScreen();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool GetDisplaysOnMainMenu() const;
    void SetDisplaysOnMainMenu(bool abVal);
    TESModel * QCameraPath() const;
    float QCameraMinRotationConstraint() const;
    float QCameraMaxRotationConstraint() const;
    float QMinZoom() const;
    float QMaxZoom() const;
    BGSTransform * QTransform() const;
    void SetTransform(BGSTransform *);
    bool QNoRotation() const;
    void SetNoRotation(bool);
    bool CanDisplay() const;
    bool IsDefaultLoadScreen() const;
    bool HasLoadNIF() const;
    const TESModel * GetLoadNIF() const;
    const char * GetLoadingText() const;
protected:
    TESCondition Conditions;  // 0x20
    TESLoadScreen::LoadNIFData * pLoadNIFData;  // 0x28
    BGSLocalizedString LoadingText;  // 0x30
};
