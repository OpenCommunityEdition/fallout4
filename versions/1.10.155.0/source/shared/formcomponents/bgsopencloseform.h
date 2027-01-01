#pragma once

class BGSOpenCloseForm;
class BSFixedString;
class NiControllerSequence;
class TESForm;
class TESObjectREFR;

class BGSOpenCloseForm {
public:
    enum OPEN_STATE {
        OBJECT_NONE,
        OBJECT_OPEN,
        OBJECT_OPENING,
        OBJECT_CLOSED,
        OBJECT_CLOSING,
    };
    virtual ~BGSOpenCloseForm();
    virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleOpenFinish(TESObjectREFR *, TESObjectREFR *);
    virtual void HandleCloseFinish(TESObjectREFR *, TESObjectREFR *);
    static unsigned int GetComponentType();
    static BGSOpenCloseForm * GetAsOpenCloseForm(TESForm * apForm);
    static bool IsOpenCloseForm(TESForm * apForm);
    static void HandleActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);
    static void HandleAnimEnd(TESObjectREFR * apAnimRef, bool apEndSeq);
    static void HandleAnimEnd(TESObjectREFR * apAnimRef, NiControllerSequence * apEndSeq);
    static bool HandleAnimEndHavok(TESObjectREFR * apAnimRef, NiControllerSequence * apEndSeq);
    static bool IsOpenCloseEvent(const BSFixedString & arEvent, bool & arbOpen);
    static bool HasOnlyOpenCloseAnims(TESObjectREFR * apRef);
    static void AutoCloseRef(TESObjectREFR * apRef);
    static bool SetOpenState(TESObjectREFR * apRef, bool abOpen, bool abSnap);
    static BGSOpenCloseForm::OPEN_STATE GetOpenState(const TESObjectREFR * apRef);
    static void SnapHavokTo3D(TESObjectREFR * apRef);
    static bool IsAnimating(const TESObjectREFR & aRef);
protected:
    static void DoSetOpenState(TESObjectREFR * apRef, bool abOpen, bool abSnap);
public:
    static const BSFixedString OpenStringSC;
    static const BSFixedString CloseStringSC;
    static const unsigned int uiComponentType;
};
