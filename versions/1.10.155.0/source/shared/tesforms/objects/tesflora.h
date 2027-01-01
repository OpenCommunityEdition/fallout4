#pragma once
#include "shared/formcomponents/tesproduceform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobjectacti.h"

class Actor;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESFlora : public TESObjectACTI, public TESProduceForm {
public:
    TESFlora();
    virtual ~TESFlora();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *, bool, TESObjectREFR *, float) const;
    static const unsigned int uiTypeID = FLOR_ID;
};
