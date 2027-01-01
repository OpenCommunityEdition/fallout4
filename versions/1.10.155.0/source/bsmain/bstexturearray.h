#pragma once
#include "bscore/bstarray.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

class BSTArrayHeapAllocator;
namespace BSGraphics { class StructuredBuffer; class Texture; }
namespace BSResource { struct ID; }
namespace BSTextureArray { class StaticTextureIndexed; class Texture; struct Info; }

namespace BSTextureArray {

struct Info {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;
};

class Texture : public NiTexture {
public:
    virtual unsigned int AddDataFromTexture(const BSResource::ID & apName) = 0;
    virtual unsigned int AddDataFromTexture(const BSResource::ID & apName, BSGraphics::Texture * apRendererTexture) = 0;
    virtual void RemoveDataFromTexture(unsigned int) = 0;
    virtual unsigned int GetVirtualTextureIndex(const BSResource::ID & apName) = 0;
    virtual void PrefetchVirtualTextureIndex(unsigned int, unsigned int) = 0;
    virtual void ReleaseVirtualIndexes(const unsigned int *, unsigned int) = 0;
    virtual void UpdateVirtualPriority(unsigned int, const unsigned int *, unsigned int) = 0;
    virtual void GetPhysicalIndexes(void *, unsigned int, const unsigned int *, unsigned int) = 0;
    virtual void UpdateMapping() = 0;
    virtual ~Texture();
    virtual BSTextureArray::Texture *IsBSTextureArray();
    void SetLODLevel(unsigned int auiIndex, unsigned int auiLODLevel);
    void PreRender();
    BSGraphics::StructuredBuffer *QLODLevelBuffer() const;
    unsigned int AddDataFromTexture(const char *apName, BSGraphics::Texture *apRendererTexture);
    unsigned int AddDataFromTexture(const char *apName);
    unsigned int GetVirtualTextureIndex(const char *apName);
protected:
    Texture(const BSTextureArray::Info &arInfo);
    float *pfLODLevel;
    BSGraphics::StructuredBuffer *pLODLevelsBuffer;
    bool bDirty;
};

class StaticTexture : public NiTexture {
public:
    struct LoadDesc {
        BSResource::ID ID;
        unsigned int uiIndex;
        unsigned int uiPriority;
#ifdef BETAVERSION
        unsigned int uiArrayWidth;
        unsigned int uiArrayHeight;
        unsigned int uiSourceWidth;
        unsigned int uiSourceHeight;
        bool bFormatMismatch;
        bool bIncompatible;
#endif
        bool bSuccess;
    };
    virtual unsigned int StartLoadSlices(BSTextureArray::StaticTexture::LoadDesc *apToLoadA, unsigned int auiLoadCount);
    StaticTexture(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB);
    virtual ~StaticTexture();
    unsigned int LoadSlices(BSTextureArray::StaticTexture::LoadDesc *apToLoadA, unsigned int auiLoadCount);
    bool PollLoadSlices() const;
    void WaitLoadSlices() const;
    unsigned int GetSliceCount() const { return uiSliceCount; }
protected:
    bool LoadSliceFromDesc(BSTextureArray::StaticTexture::LoadDesc &arToLoad);
public:
    static const unsigned int uiMipCountAll;
protected:
    unsigned int uiSliceCount;
    unsigned int uiMipCount;
    unsigned int uiLoadCount;
    volatile unsigned int uiStreamLoadedCount;
    unsigned int uiLooseLoadedCount;
    unsigned int uiFailureCount;
};

class StaticTextureIndexed : public BSTextureArray::StaticTexture {
public:
    StaticTextureIndexed(unsigned int auiSliceCount, unsigned int auiMipCount, bool abSRGB);
    virtual ~StaticTextureIndexed();
    virtual unsigned int StartLoadSlices(BSTextureArray::StaticTexture::LoadDesc *apToLoadA, unsigned int auiLoadCount);
    void CopyFrom(BSTextureArray::StaticTextureIndexed *apToCopyFrom, bool shareMemory);
    const BSResource::ID &GetSliceID(unsigned int aSlice) const { return ContainedIDs[aSlice]; }
    unsigned int FindSlice(const BSResource::ID &arID) const;
private:
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> ContainedIDs;
};

}  // namespace BSTextureArray
