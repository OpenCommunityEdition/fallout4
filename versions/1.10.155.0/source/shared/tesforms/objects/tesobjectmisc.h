#pragma once
#include "bscore/bsttuple.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsfeatureditemmessage.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSComponent;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSTypedFormValuePair { union SharedVal; }

class TESObjectMISC : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon, public TESValueForm, public TESWeightForm, public BGSDestructibleObjectForm, public BGSMessageIcon, public BGSPickupPutdownSounds, public BGSKeywordForm, public BGSFeaturedItemMessage {
protected:
    virtual void SaveImpl() {}
    virtual void LoadImpl(TESFile *, CHUNK_ID) {}
public:
    TESObjectMISC();
    virtual ~TESObjectMISC();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    static bool IsLockpick(TESForm *apForm);
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *QComponentData() const {
        return pComponentDataA;
    }
    unsigned char GetDisplayIndex(BGSComponent *apComponent) const;
    virtual BGSKeyword *GetDefaultKeyword() const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    BGSMod::Attachment::Mod *GetDefaultMod() const;
    void SetDefaultMod(BGSMod::Attachment::Mod *apMod);
    int GetComponentsValue() const;

    template <class Functor>
    void ForEachComponent(const Functor &aFunctor) const {
        BGSTypedFormValuePair::ForEachPair(
            [&](TESForm *apForm, BGSTypedFormValuePair::SharedVal ) -> BSContainer::ForEachResult {
                BGSComponent *pcomponent = GetFormAsTypeChecked<BGSComponent>(apForm);
                if (pcomponent)
                    aFunctor(pcomponent);
                return BSContainer::Continue;
            },
            pComponentDataA);
    }

    template <class Functor>
    void ForEachComponentAndCount(const Functor &aFunctor) const {
        BGSTypedFormValuePair::ForEachPair(
            [&](TESForm *apForm, BGSTypedFormValuePair::SharedVal aCount) -> BSContainer::ForEachResult {
                BGSComponent *pcomponent = GetFormAsTypeChecked<BGSComponent>(apForm);
                if (pcomponent)
                    aFunctor(pcomponent, aCount.i);
                return BSContainer::Continue;
            },
            pComponentDataA);
    }

    static const unsigned int uiTypeID = MISC_ID;
protected:
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pComponentDataA;
    unsigned char *pDisplayIndexA;
};
