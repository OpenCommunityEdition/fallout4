#pragma once
#include "bscore/bssimplelist.h"
#include "bsmain/iomanagerdef.h"
#include "shared/formcomponents/tesform.h"

class BGSMaterialType;
class BGSTextureSet;
class NiTexture;
class QueuedFile;
class TESFile;
class TESGrass;
template <class T> class NiPointer;

struct TEXTURE_HAVOK_DATA {
    void Endian();
    unsigned char cFriction;  // 0x0
    unsigned char cRestitution;  // 0x1
};

class TESLandTexture : public TESForm {
public:
    TESLandTexture();
    virtual ~TESLandTexture();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    void QueueTexture(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    BSSimpleList<TESGrass *> * GetGrassList();
    const BSSimpleList<TESGrass *> * QGrassListC() const;
    void AddGrass(TESGrass * apGrass);
    void RemoveGrass(TESGrass * apGrass);
    BGSTextureSet * GetTextureSet() const;
    void SetTextureSet(BGSTextureSet * apSet);
    void GetBaseImage(NiPointer<NiTexture> & aspTexture) const;
    unsigned int GetHavokMaterialType() const;
    float GetHavokFrictionValue() const;
    float GetHavokRestitutionValue() const;
    BGSMaterialType * QMaterialType() const;
    void SetMaterialType(BGSMaterialType * apType);
    unsigned char GetSpecularExponent() const;
    void SetSpecularExponent(unsigned char acVal);
    int QShaderTextureIndex() const;
    void SetShaderTextureIndex(int);
private:
    BGSTextureSet * pTextureSet;  // 0x20
    TEXTURE_HAVOK_DATA HavokData;  // 0x28
    BGSMaterialType * pMaterialType;  // 0x30
    unsigned char cSpecularExponent;  // 0x38
    int iShaderTextureIndex;  // 0x3c
    BSSimpleList<TESGrass *> TextureGrassList;  // 0x40
};
