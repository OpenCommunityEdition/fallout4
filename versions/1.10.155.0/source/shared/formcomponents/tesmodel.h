#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"

class BGSModelMaterialSwap;
class QueuedFile;
class TESFile;
class TESForm;
class TESModel;
template <class T, class U> class BSTArray;
template <class T> class BSAutoQueuedResourceCollection;
namespace BSMaterialDB { class QueuedHandles; }
namespace BSResource { struct ID; }
namespace BSTextureDB { class QueuedHandles; }

enum TES_MODEL_FLAGS {
    MF_HAS_FACEBONES_DATA = 1,
    MF_HAS_UPPER_BODY_SKIN,
    MF_HAS_RIGHT_HAND_SKIN = 4,
    MF_HAS_LEFT_HAND_SKIN = 8,
};

class TESModel : public BaseFormComponent {
public:
    virtual const char *GetModel() const { return cModel.QString(); }
    virtual void SetModel(const char *apModel);
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap() { return 0; }
    TESModel();
    virtual ~TESModel();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    static void LoadFlags(TESModel *apModel, TESFile *apFile);
    static unsigned int GetModelLength(TESForm *apObj);
    unsigned int GetModelLength() const { return cModel.QLength(); }
    static const char *GetModel(TESForm *apObj);
    const BSFixedString &QModelAsFixedString() const { return cModel; }
    static void GetDistantModelName(char *apModelName, TESForm *apForm);
    void GetDistantModelName(char *apModelName);
    static bool IsModelChunk(CHUNK_ID aChunk);
    static void LoadModelChunk(TESModel *apModel, TESFile *apFile);
    static void LoadModelChildDataChunk(TESModel *apModel, TESFile *apFile);
    static void LoadModelChildDataChunkIntoArrays(BSResource::ID *&arpTexturesA, unsigned char &aruiTexturesCount,
                                                  unsigned char &aruiNumTexturesSRGB, unsigned int *&arpAddOnsA,
                                                  unsigned char &aruiAddonsCount, BSResource::ID *&arpMaterialsA,
                                                  unsigned char &arMaterialsCount, TESFile *apFile);
    static void LoadModelChildDataChunkIntoArrays(BSTArray<BSResource::ID> &arTextureA, unsigned char &aruiNumTexturesSRGB,
                                                  BSTArray<unsigned int> &arAddOnsA, BSTArray<BSResource::ID> &arMaterialsA,
                                                  TESFile *apFile);
    bool GetFacebonesModelAvailability();
    char QFlags();
    void SetFlags(char acFlags) { cFlags = acFlags; }
    bool QHasFacebonesData() { return cFlags & MF_HAS_FACEBONES_DATA; }
    void SetHasFacebonesData(bool abValue) {
        if (abValue)
            cFlags |= MF_HAS_FACEBONES_DATA;
        else
            cFlags &= ~MF_HAS_FACEBONES_DATA;
    }
    unsigned char GetSkinFlags() { return cFlags & 0xE; }
    void SetSkinFlags(unsigned char);
    void ClearTextureArray();
    unsigned int GetTextureCount() const;
    void QueueAddons(QueuedFile *apParent, unsigned int auiLoadLevel) const;
    void QueueChildData(QueuedFile *apParent, unsigned int auiLoadLevel) const;
    void QueueMaterials(BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles> &arQueuedTask) const;
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> &arQueuedTask, unsigned int auiLoadLevel) const;
protected:
    void SetModelFixedString(const char *apModel) { cModel << apModel; }
public:
    static const unsigned int uiComponentType = 'LDMC';
private:
    BSFixedString cModel;
    BSResource::ID *pTexturesA;
    BSResource::ID *pMaterialsA;
    unsigned int *pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};
