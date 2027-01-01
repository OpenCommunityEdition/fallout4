#pragma once
#include "bscore/memorycontexttracker.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\formcomponents\\TESTexture.h"

class TESFile;
class TESForm;
class TESObjectREFR;
class TESTexture;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESTexture : public BaseFormComponent {
public:
    virtual unsigned int GetMaxAllowedSize() { return 0; }
    virtual const char *GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol> &aOutFilename) const;
    virtual const char *GetDefaultPath() const;
    TESTexture();
    virtual ~TESTexture();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    bool CompareComponent(BaseFormComponent *apCompareFC);
    static unsigned int GetTextureNameLength(TESForm *apObj);
    unsigned int GetTextureNameLength() const { return TextureName.QLength(); }
    static const char *GetTextureName(TESForm *apObj, TESObjectREFR *apRef);
    const char *GetTextureName() const { return TextureName.QString(); }
    const BSFixedString &GetTextureNameFS() const { return TextureName; }
    void SetTextureName(const char *apTextureName) {
        AutoMemContext kcontext(MC_GAME_FORMS, true, BS_FILE, 52);
        TextureName << apTextureName;
    }
    static void GetAsNormalFile(const char *aOutFilename, char *apTextureName);
    static const char *GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol> &aOutFilename, const char *apTextureName);
    static const char *NormalFileToRegularFile(BSStringT<char, -1, DynamicMemoryManagementPol> &aOutFilename, const char *apTextureName);
    static void GetAsSkinFile(const char *apTextureName, char *apSkinTextureName);
    static bool IsTextureChunk(CHUNK_ID aChunk);
    static void LoadTextureChunk(TESTexture *apTexture, TESFile *apFile);
    static const char *GetMessageIconName(TESForm *apObj, TESObjectREFR *apRef);
    static const unsigned int uiComponentType = 'XETC';
protected:
    BSFixedString TextureName;
};
