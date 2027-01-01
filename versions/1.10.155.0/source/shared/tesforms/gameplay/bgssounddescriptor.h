#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "shared/formcomponents/tesformdef.h"
#ifdef BETAVERSION
namespace Json { class Value; }
#endif

class BGSSoundCategory;
class TESFile;
class TESForm;

class BGSSoundDescriptor : public BSISoundDescriptor {
public:
    virtual void InitItem(TESForm *apOwner);
    virtual void Load(TESFile *apFile);
#ifdef BETAVERSION
    virtual void SetFromJSON(const Json::Value &arFromJSON) {}
    virtual void GetJSON(Json::Value &arJSON) const {}
#endif
protected:
    virtual unsigned int DoGetType() const = 0;
    virtual float DoGetMaxAudibleDistance() const = 0;
    virtual bool DoGetIsLoop() const = 0;
    virtual bool DoHasChildForm(const TESForm *, unsigned int) const;
public:
    BGSSoundDescriptor() : pCategory(0), uiAlternateID(0) {}
    virtual ~BGSSoundDescriptor();
    const unsigned int GetType() const { return DoGetType(); }
    float GetMaxAudibleDistance() const { return DoGetMaxAudibleDistance(); }
    bool GetIsLoop() const { return DoGetIsLoop(); }
    const BGSSoundCategory *QCategory() const { return pCategory; }
    void SetCategory(BGSSoundCategory *);
    bool HasChildForm(const TESForm *apFormToLookFor, unsigned int auiRecursionLimit) const {
        return DoHasChildForm(apFormToLookFor, auiRecursionLimit);
    }
    unsigned int QAlternate() const { return uiAlternateID; }
protected:
    static const CHUNK_ID CategoryChunkID = GNAM_ID;
    static const CHUNK_ID AlternateChunkID = SNAM_ID;
    BGSSoundCategory *pCategory;
    unsigned int uiAlternateID;
};
