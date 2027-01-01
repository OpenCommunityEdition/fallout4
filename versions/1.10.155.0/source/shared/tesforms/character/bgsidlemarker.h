#pragma once
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSKeyword;
class NiAVObject;
class TESFile;
class TESObjectREFR;
template <class T> class NiPointer;

class BGSIdleMarker : public TESBoundObject, public BGSKeywordForm, public TESModel, public BGSIdleCollection {
public:
    BGSIdleMarker();
    virtual ~BGSIdleMarker();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual bool GetIgnoredBySandbox() const;
    virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &);
    virtual void UnClone3D(TESObjectREFR * apRequester);
    BGSKeyword * GetAnimArchType() const;
    void SetAnimArchType(BGSKeyword *);
    BGSKeyword * GetFlavorAnim() const;
    void SetFlavorAnim(BGSKeyword *);
    static const unsigned int uiTypeID;
protected:
    BGSKeyword * pAnimArchType;  // 0xd8
    BGSKeyword * pFlavorAnim;  // 0xe0
};
