#pragma once
#include "bsshader/bsshadermanager.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

class BSFixedString;
class BSShaderMaterial;
class BSShaderProperty;
class NiRTTI;

class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
#ifdef BETAVERSION
    enum MATERIAL_DIFFERENCES {
        MD_TYPE,
        MD_END,
    };
#endif
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual BSShaderMaterial * GetDefault() const;
    virtual unsigned int GetFeature() const { return 0; }
    virtual unsigned int GetType() const { return 0; }
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty * apProp) {}
#ifdef BETAVERSION
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
    virtual void Print() const;
#endif
private:
    virtual bool DoIsCopy(const BSShaderMaterial *) const;
public:
    BSShaderMaterial();
    const NiPoint2 & QTexCoordOffset() const { return kTexCoordOffset[BSShaderManager::QTextureTransformBufferIndex()]; }
    const NiPoint2 & QTexCoordScale() const { return kTexCoordScale[BSShaderManager::QTextureTransformBufferIndex()]; }
    bool IsCopy(const BSShaderMaterial * apMaterial) const;
    static void CreateDefault();
    static void DestroyDefault();
    static BSShaderMaterial * pDefault;
    NiPoint2 kTexCoordOffset[2];  // 0xc
    NiPoint2 kTexCoordScale[2];  // 0x1c
    unsigned int uiHashKey;  // 0x2c
    unsigned int uiUniqueCode;  // 0x30
#ifdef BETAVERSION
public:
    void DebugCompare(const BSShaderMaterial &arOther, char *apBuf, unsigned int auiBufLen) const {
        DiffToString(arOther, Compare(arOther), apBuf, auiBufLen);
    }
    void ConcatPrintData(char *apBuffer, unsigned int auiSize) const;
#endif
};

class BSShaderMaterialExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSShaderMaterialExtraData(BSShaderMaterial * apShaderMaterial) : pSecondaryMaterial(apShaderMaterial) { SetName(TagS); }
    virtual ~BSShaderMaterialExtraData() {
        delete pSecondaryMaterial;
        pSecondaryMaterial = 0;
    }
    static const BSFixedString & Tag() { return TagS; }
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString TagS;
public:
    BSShaderMaterial * pSecondaryMaterial;  // 0x18
};
