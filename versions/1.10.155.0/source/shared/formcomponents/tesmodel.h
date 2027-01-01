#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"

class BGSModelMaterialSwap;
class BSTArrayHeapAllocator;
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
    virtual const char * GetModel() const;
    virtual void SetModel(const char * apModel);
    virtual BGSModelMaterialSwap * GetAsModelMaterialSwap();
    TESModel();
    virtual ~TESModel();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    static void LoadFlags(TESModel * apModel, TESFile * apFile);
    static unsigned int GetModelLength(TESForm * apObj);
    unsigned int GetModelLength() const;
    static const char * GetModel(TESForm * apObj);
    const BSFixedString & QModelAsFixedString() const;
    static void GetDistantModelName(char * apModelName, TESForm * apForm);
    void GetDistantModelName(char * apModelName);
    static bool IsModelChunk(CHUNK_ID aChunk);
    static void LoadModelChunk(TESModel * apModel, TESFile * apFile);
    static void LoadModelChildDataChunk(TESModel * apModel, TESFile * apFile);
    static void LoadModelChildDataChunkIntoArrays(BSResource::ID *& arpTexturesA, unsigned char & aruiTexturesCount, unsigned char & aruiNumTexturesSRGB, unsigned int *& arpAddOnsA, unsigned char & aruiAddonsCount, BSResource::ID *& arpMaterialsA, unsigned char & arMaterialsCount, TESFile * apFile);
    static void LoadModelChildDataChunkIntoArrays(BSTArray<BSResource::ID, BSTArrayHeapAllocator> & arTextureA, unsigned char & aruiNumTexturesSRGB, BSTArray<unsigned int, BSTArrayHeapAllocator> & arAddOnsA, BSTArray<BSResource::ID, BSTArrayHeapAllocator> & arMaterialsA, TESFile * apFile);
    bool GetFacebonesModelAvailability();
    char QFlags();
    void SetFlags(char acFlags);
    bool QHasFacebonesData();
    void SetHasFacebonesData(bool abValue);
    unsigned char GetSkinFlags();
    void SetSkinFlags(unsigned char);
    void ClearTextureArray();
    unsigned int GetTextureCount() const;
    void QueueAddons(QueuedFile * apParent, unsigned int auiLoadLevel) const;
    void QueueChildData(QueuedFile * apParent, unsigned int auiLoadLevel) const;
    void QueueMaterials(BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles> & arQueuedTask) const;
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> & arQueuedTask, unsigned int auiLoadLevel) const;
protected:
    void SetModelFixedString(const char * apModel);
public:
    static const unsigned int uiComponentType;
private:
    BSFixedString cModel;  // 0x8
    BSResource::ID * pTexturesA;  // 0x10
    BSResource::ID * pMaterialsA;  // 0x18
    unsigned int * pAddonsA;  // 0x20
    unsigned char uiNumTextures;  // 0x28
    unsigned char uiNumTexturesSRGB;  // 0x29
    unsigned char uiNumAddons;  // 0x2a
    unsigned char NumMaterials;  // 0x2b
    unsigned char cFlags;  // 0x2c
};
