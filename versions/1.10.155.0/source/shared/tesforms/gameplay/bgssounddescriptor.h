#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "shared/formcomponents/tesformdef.h"

class BGSSoundCategory;
class TESFile;
class TESForm;

class BGSSoundDescriptor : public BSISoundDescriptor {
public:
    virtual void InitItem(TESForm * apOwner);
    virtual void Load(TESFile * apFile);
protected:
    virtual unsigned int DoGetType() const = 0;
    virtual float DoGetMaxAudibleDistance() const = 0;
    virtual bool DoGetIsLoop() const = 0;
    virtual bool DoHasChildForm(const TESForm *, unsigned int) const;
public:
    BGSSoundDescriptor();
    virtual ~BGSSoundDescriptor();
    const unsigned int GetType() const;
    float GetMaxAudibleDistance() const;
    bool GetIsLoop() const;
    const BGSSoundCategory * QCategory() const;
    void SetCategory(BGSSoundCategory *);
    bool HasChildForm(const TESForm * apFormToLookFor, unsigned int auiRecursionLimit) const;
    unsigned int QAlternate() const;
protected:
    static const CHUNK_ID CategoryChunkID;
    static const CHUNK_ID AlternateChunkID;
    BGSSoundCategory * pCategory;  // 0x8
    unsigned int uiAlternateID;  // 0x10
};
