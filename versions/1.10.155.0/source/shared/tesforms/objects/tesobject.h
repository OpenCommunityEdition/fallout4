#pragma once
#include "bsmain/nishortpoint3.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/bgspreviewtransform.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"

class Actor;
class BGSBlockBashData;
class BGSKeywordForm;
class BGSMaterialSwap;
class BGSObjectInstanceExtra;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class BSTArrayHeapAllocator;
class EnchantmentItem;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
class TESWaterForm;
template <class T, class U> class BSTArray;
template <class T, int U, int V, int W> class ConcreteBoundObjectFormFactory;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSMod { namespace Property { class BridgeI; class Mod; }}

class TESObject : public TESForm {
public:
    virtual bool IsBoundAnimObject() { return false; }
    virtual TESWaterForm *GetWaterType() const { return 0; }
    virtual bool IsAutoCalc() const { return false; }
    virtual void SetAutoCalc(bool) {}
    virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
    virtual void UnClone3D(TESObjectREFR *apRequester);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef() { return 0; }
    virtual unsigned int DecRef() { return 0; }
    virtual NiAVObject *LoadGraphics(TESObjectREFR *apRef);
    TESObject();
    virtual ~TESObject();
    virtual unsigned int GetRefCount() const { return 0; }
    unsigned int GetModelCount();
    virtual bool IsObject() const { return true; }
    void ClearRequesterHandle(TESObjectREFR *apRequester);
    bool QIsMarker() const { return (GetFormFlags() & 0x800000) ? true : false; }
    void SetIsMarker(bool abVal) { SetFormFlags(0x800000, abVal); }
    static NiAVObject *FindGeometryByName(NiAVObject *pObject, const char *cpName);
    const char *GetModelFileName(TESObjectREFR *apRef);
    void GetScaledModelFileName(TESObjectREFR *apRef, char *apScaledFileName);
    void GetLODFlatFileName(TESObjectREFR *apRef, char *pnewFileName);
    void GetDirectionalMaterialFilename(TESObjectREFR *apRef, char *apDirMaterialFilename, bool abSinglePass);
    void GetScaledDirectionalMaterialFilename(TESObjectREFR *apRef, char *apScaledDirMaterialFilename, bool abSinglePass);
};

template <class T, int U, int V, int W>
class ConcreteBoundObjectFormFactory : public ConcreteObjectFormFactory<T, U, V, W> {
    ConcreteBoundObjectFormFactory(const ConcreteBoundObjectFormFactory<T, U, V, W> &);
public:
    ConcreteBoundObjectFormFactory(const char *apName, const BGSMod::Property::BridgeI *apBridge)
        : ConcreteObjectFormFactory<T, U, V, W>(apName), pBridge(apBridge) {}
    virtual const BGSMod::Property::BridgeI *GetPropertyBridge() const { return pBridge; }
private:
    ConcreteBoundObjectFormFactory<T, U, V, W> &operator=(const ConcreteBoundObjectFormFactory<T, U, V, W> &);
    const BGSMod::Property::BridgeI *pBridge;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm *GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual BGSBlockBashData *GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual float GetWeight() const;
    virtual int GetValue() const;
    virtual unsigned int GetHealth() const;
    virtual float GetColorRemappingIndex() const;
    virtual void PostAttach3D(NiAVObject *ap3D, TESObjectREFR *apRef) const;
    virtual void PostApplyMods(const TESBoundObject *);
};

class TESBoundObject : public TESObject {
public:
    struct InstanceData : public TBO_InstanceData {
    };
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin;
        NiNPShortPoint3 BoundMax;
    };
    virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *) const { return 0; }
    virtual const TBO_InstanceData *GetBaseInstanceData() const { return 0; }
    virtual bool GetAttachedMarkersVisible(NiAVObject *) const;
    virtual void SetAttachedMarkersVisible(NiAVObject *, bool);
    virtual bool QSupportsCountPerInstance() const { return false; }
    virtual void SetObjectVoiceType(BGSVoiceType *) {}
    virtual BGSVoiceType *GetObjectVoiceType() const { return 0; }
    virtual BGSSoundDescriptorForm *GetSoundForTag(const BSFixedString &arTag) const;
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d);
    virtual bool ReplaceModel(const char *pfilename);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *, bool, TESObjectREFR *, float) const;
    virtual void HandleRemoveItemFromContainer(TESObjectREFR *) {}
    virtual void OnRemove3D(NiAVObject *) {}
    virtual void OnCheckModels() {}
    virtual void OnCopyReference() {}
    virtual void OnFinishScale() {}
    TESBoundObject();
    virtual ~TESBoundObject();
    virtual bool IsBoundObject() const { return true; }
    void ApplyMods(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> &arDest, const BGSMod::Property::Mod *aModA, unsigned int auiCount) const;
    void ApplyMods(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> &arDest, const BGSObjectInstanceExtra *apExtra) const;
    static const BGSMod::Property::BridgeI *GetPropertyBridge(unsigned char aucType) {
        IFormFactory * pFormFactory = IFormFactory::GetFormFactory(aucType);
        if (pFormFactory)
            return pFormFactory->GetPropertyBridge();
        return 0;
    }
    const BGSMod::Property::BridgeI *GetPropertyBridge() const {
        IFormFactory * pFormFactory = IFormFactory::GetFormFactory(GetFormTypeAsChar());
        if (pFormFactory)
            return pFormFactory->GetPropertyBridge();
        return 0;
    }
    void SetBoundMinMax(NiAVObject *apData3D);
    void CopyBoundData(TESBoundObject *apCopy);
    bool CalcBoundingBox(NiAVObject *pObject, NiPoint3 *pMin, NiPoint3 *pMax, const NiPoint3 &rPos, const NiMatrix3 &rRot, const float &rfScale);
    static void CalcBoundingBoxRecursive(NiAVObject *apObject, NiPoint3 *apMin, NiPoint3 *apMax, bool &abHitTriBasedGeom, bool &abHitParticlesGeom, const NiPoint3 &arPos, const NiMatrix3 &arRot, float afScale, bool abAllowMarkers);
    NiPoint3 GetBoundMin() const;
    NiPoint3 GetBoundMax() const;
    float GetBoundSize() const;
    float GetBoundXYSize() const;
    virtual void LoadObjectBound(TESFile *apFile);
    virtual void LoadPreviewTransform(TESFile *apFile);
    virtual BGSMod::Template::Items *GetObjectTemplate() { return &ObjectTemplate; }
    virtual BGSPreviewTransform *GetPreviewTransform() { return &PreviewTransform; }
    void SetPreviewTransform(BGSPreviewTransform *pTransform) { PreviewTransform = *pTransform; }
    virtual BGSSoundTagComponent *GetSoundTagComponent();
    void Clone3DMarker(TESObjectREFR *, NiPointer<NiAVObject> &, const BSFixedString &, const char *, float);
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d, bool aDeepCopy);
    virtual bool ReplaceModel();
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    bool GetLODObjectExists(bool abWarn);
    bool GetRequiresHelperObject() const;
protected:
    void CloneLoadedGraphics(TESObjectREFR *apRequester, NiAVObject *apData3D, NiPointer<NiAVObject> &arsp3d, bool aDeepCopy);
    TESBoundObject::BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class TESBoundAnimObject : public TESBoundObject {
public:
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
    virtual bool IsBoundAnimObject() { return true; }
    virtual bool ReplaceModel(const char *pfilename);
};
