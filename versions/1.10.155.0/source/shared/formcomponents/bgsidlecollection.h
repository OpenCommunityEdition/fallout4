#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"

class Actor;
class TESFile;
class TESForm;
class TESIdleForm;
class TESObjectREFR;
template <class T> class BSScrapArray;

class BGSIdleCollection : public BaseFormComponent {
public:
    enum PICK_TYPE {
        RANDOM,
        SEQUENCE,
    };
    enum IdleFlags {
        ICF_PICKSEQUENCE = 1,
        ICF_OLD_PICKCONDITIONS,
        ICF_DOONCE = 4,
        ICF_LOOSEONLY = 8,
        ICF_NO_SANDBOX = 16,
        ICF_PICK_MASK = 3,
    };
    BGSIdleCollection();
    virtual ~BGSIdleCollection();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    void Load(TESFile * apFile);
    static bool IsValidChunk(CHUNK_ID aeChunk);
    bool CheckFlag(BGSIdleCollection::IdleFlags aeFlag) const;
    void SetFlag(BGSIdleCollection::IdleFlags, bool);
    int GetIdleCount();
    TESIdleForm * GetIdleByIndex(unsigned int);
    BGSIdleCollection::PICK_TYPE GetPickType();
    void SetPickType(BGSIdleCollection::PICK_TYPE aeType);
    bool GetDoOnce() const;
    void SetDoOnce(bool);
    bool QLooseIdlesOnly() const;
    void SetLooseIdlesOnly(bool);
    bool GetNoSandboxAllowed() const;
    float QTimerCheckForIdle() const;
    void InsertIdleAtIndex(TESIdleForm * apIdle, unsigned int aiIndex);
    void RemoveIdleAtIndex(unsigned int aiIndex);
    void SwapIdles(unsigned int aiIndex1, unsigned int aiIndex2);
    bool HasIdleForActor(Actor * apActor, TESObjectREFR * apTargetRef);
    unsigned int GetIdlesForActor(Actor * apActor, TESObjectREFR * apTargetRef, BSScrapArray<TESIdleForm *> * apOutIdleArray);
    static const unsigned int uiComponentType;
protected:
    unsigned char cIdleFlags;  // 0x8
    unsigned char cIdleCount;  // 0x9
    TESIdleForm ** pIdleArray;  // 0x10
    float fTimerCheckForIdle;  // 0x18
};
