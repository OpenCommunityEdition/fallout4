#pragma once
#include "shared/tesforms/gameplay/decaldata.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSTextureSet;
class BSShaderTextureSet;
class DecalData;
class NiAVObject;
class NiTexture;
class QueuedFile;
class TESFile;
class TESObjectREFR;
template <class T> class NiPointer;

enum TEXTURE_SET_FLAGS {
    TSF_NO_SPECULAR = 1,
    TSF_FACEGEN,
    TSF_HASMODELSPACENORMALMAP = 4,
};

class BGSTextureSet : public TESBoundObject, public BSTextureSet {
public:
    enum TexType {
        TEXTYPE_BASE,
        TEXTYPE_NORMAL,
        TEXTYPE_GLOW,
        TEXTYPE_HEIGHT,
        TEXTYPE_ENV,
        TEXTYPE_WRINKLES,
        TEXTYPE_MULTILAYER,
        TEXTYPE_BACKLIGHT_MASK,
        TEXTYPE_SMOOTHSPEC = 7,
        TEXTYPE_COUNT,
    };
    BGSTextureSet();
    virtual ~BGSTextureSet();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
    virtual void UnClone3D(TESObjectREFR *apRequester);
    bool HasDecalData() { return pDecalData != 0; }
    DecalData *GetDecalData() { return pDecalData ? pDecalData : DecalData::GetDefaultDecalData(); }
    bool QHasMaterial() const { return cMaterialName.QLength() != 0; }
    TESTexture *GetTESTexture(BGSTextureSet::TexType aeType);
    const char *GetBGSTextureFilename(BGSTextureSet::TexType aeType);
    void SetBGSTextureFilename(BGSTextureSet::TexType aeType, const char *apFilename);
    BSTextureSet *GetAsShaderTextureSet();
    BSShaderTextureSet *CreateShaderTextureSet();
    virtual const BSFixedString &GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual const char *GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture> &aspTexture, bool abSRGB) const;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char *aFilename);
    void GetTexturesFromMaterial();
    void QueueTextureSet(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abNoSpecular) const;
    bool QHasSpecular();
    void SetHasSpecular(bool abValue) {
        if (abValue)
            iFlags &= ~0x1;
        else
            iFlags |= 0x1;
    }
    bool QHasModelSpaceNormalMap();
    void SetHasModelSpaceNormalMap(bool abValue) {
        if (abValue)
            iFlags |= 0x4;
        else
            iFlags &= ~0x4;
    }
    bool QIsFacegenTextureSet();
    void SetIsFacegenTextureSet(bool);
    const char *QMaterialName() const;
    void SetMaterialName(const char *);
    BSShaderData &QMaterialData() { return MaterialData; }
    static void CreateNullTextureSet();
    static void ClearNullTextureSet();
    static BGSTextureSet *GetNullTextureSet();
    static const unsigned int uiTypeID = TXST_ID;
protected:
    static CHUNK_ID pTextTypeChunk[8];
    static BGSTextureSet *pNullTextureSet;
    BSFixedString cMaterialName;
    TESTexture TexturesA[8];
    DecalData *pDecalData;
    unsigned short iFlags;
    BSResource::ID TextureFileIDA[8];
    BSShaderData MaterialData;
};
