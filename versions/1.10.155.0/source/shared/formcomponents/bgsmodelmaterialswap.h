#pragma once
#include "shared/formcomponents/tesmodel.h"

class BGSMaterialSwap;
class BGSModelMaterialSwap;
class BaseFormComponent;
class NiAVObject;
class TBO_InstanceData;
class TESFile;
class TESForm;
class TESObjectREFR;
namespace BSTextureDB { class QueuedHandles; }

class BGSModelMaterialSwap : public TESModel {
public:
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap *apModel, TESFile *apFile);
    static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap *apModel, TESFile *apFile);
    virtual void InitComponent(TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    static void SwapMaterials(NiAVObject *ap3D, const BGSModelMaterialSwap *apBaseSwap, const BGSMaterialSwap *apOverrideSwap,
                              const TBO_InstanceData *apInstData, BSTextureDB::QueuedHandles *apRequestOnlyTask);
    void SwapMaterials(NiAVObject *ap3D) const;
    static bool HasMaterialSwap(TESForm *apForm, TESObjectREFR *apRequester);
    void SetMaterialSwapForm(BGSMaterialSwap *apSwap) { pSwapForm = apSwap; }
    BGSMaterialSwap *QMaterialSwapForm() const { return pSwapForm; }
    void SetColorRemappingIndex(float afIndex) { fColorRemappingIndex = afIndex; }
    float QColorRemappingIndex() const { return fColorRemappingIndex; }
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap() { return this; }
    static void Apply(NiAVObject *ap3D, const BGSMaterialSwap *apSwap, float afBaseColorRemappingIndex, float afColorRemappingIndexOverride,
                      BSTextureDB::QueuedHandles *apRequestOnlyTask);
    static unsigned int CountMaterials(NiAVObject *ap3D);
    static const unsigned int uiComponentType = 'SMMC';
    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
};
