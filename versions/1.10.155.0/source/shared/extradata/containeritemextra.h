#pragma once

class ContainerItemExtra;
class ExtraDataList;
class TESBoundObject;
class TESFaction;
class TESFile;
class TESForm;
class TESGlobal;
class TESNPC;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct CONTAINER_ITEM_EXTRA {
    unsigned int iOwnerID;
    unsigned int iUnion;
    float fHealthMult;
};

class ContainerItemExtra {
public:
    ContainerItemExtra();
    ~ContainerItemExtra();
    ContainerItemExtra &operator=(const ContainerItemExtra &);
    bool Load(TESFile *apFile);
    void InitItem(TESForm *apOwner);
    bool Compare(const ContainerItemExtra *apCompare) const;
    void Copy(const ContainerItemExtra *apCopy);
    bool IsDefault() const;
    bool IsEmpty() const;
    TESForm *GetOwnerForm();
    TESNPC *GetOwnerNPC();
    void SetOwnerNPC(TESNPC *apNPC);
    TESGlobal *GetOwnerGlobal();
    void SetOwnerGlobal(TESGlobal *apGlobal);
    TESFaction *GetOwnerFaction();
    void SetOwnerFaction(TESFaction *apFaction);
    int GetOwnerFactionRank();
    void SetOwnerFactionRank(int aiRank);
    float QHealthPercent() const { return fHealthMult; }
    static bool CanFormHaveHealthData(TESForm *apForm);
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, TESBoundObject *apBaseObject) const;
    void AdjustHealthPercent(float afHealthPerc);
protected:
    TESForm *pOwnerForm;
    union {
        TESGlobal *pOwnerGlobal;
        int iOwnerRank;
        void *pUnion;
    };
    float fHealthMult;
};
