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
    unsigned char cFriction;
    unsigned char cRestitution;
};

class TESLandTexture : public TESForm {
public:
    TESLandTexture();
    virtual ~TESLandTexture();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    void QueueTexture(IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    BSSimpleList<TESGrass *> *GetGrassList();
    const BSSimpleList<TESGrass *> *QGrassListC() const;
    void AddGrass(TESGrass *apGrass);
    void RemoveGrass(TESGrass *apGrass);
    BGSTextureSet *GetTextureSet() const { return pTextureSet; }
    void SetTextureSet(BGSTextureSet *apSet) { pTextureSet = apSet; }
    void GetBaseImage(NiPointer<NiTexture> &aspTexture) const;
    unsigned int GetHavokMaterialType() const;
    float GetHavokFrictionValue() const;
    float GetHavokRestitutionValue() const;
    BGSMaterialType *QMaterialType() const;
    void SetMaterialType(BGSMaterialType *apType) { pMaterialType = apType; }
    unsigned char GetSpecularExponent() const;
    void SetSpecularExponent(unsigned char acVal);
    int QShaderTextureIndex() const;
    void SetShaderTextureIndex(int);
private:
    BGSTextureSet *pTextureSet;
    TEXTURE_HAVOK_DATA HavokData;
    BGSMaterialType *pMaterialType;
    unsigned char cSpecularExponent;
    int iShaderTextureIndex;
    BSSimpleList<TESGrass *> TextureGrassList;
};
