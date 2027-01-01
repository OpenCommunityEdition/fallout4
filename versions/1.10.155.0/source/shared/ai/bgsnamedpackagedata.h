#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BGSPackageDataList;
class BGSPackageDataNameMap;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class IPackageData;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, class U, class V, class W> class BGSPackageDataBasicTemplate;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;

class BGSPackageDataList {
public:
    BGSPackageDataList();
    ~BGSPackageDataList();
    void Load(TESFile * apFile, unsigned int aiSize);
    void InitItems(TESForm * apOwner);
    void Copy(const BGSPackageDataList & apSource);
    unsigned int QSize() const;
    IPackageData * GetByUID(unsigned char aiUid) const;
    void Remove(const IPackageData * apData);
    void RemoveByUID(unsigned char aiUid);
    bool SetByUID(unsigned char aiUid, IPackageData * apValue);
    unsigned char Add(IPackageData * apData, unsigned char aiUID);
    unsigned char GetUIDForData(const IPackageData * apData) const;
    bool MoveTowardFront(const IPackageData * apData);
    bool MoveTowardEnd(const IPackageData * apData);
    void DeleteData();
    void RemapInterruptData(PACK_INTERRUPT_TARGET aeTargetData, PACK_INTERRUPT_LOCATION aeLocationData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool QUsesCurrLoc() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, const BGSPackageDataList * apBaselineData);
    void SaveGameAllData(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer *);
protected:
    unsigned char GetNextUID();
    unsigned int FindData(const IPackageData * apData) const;
    bool SwapPositions(unsigned int aiIndex1, unsigned int aiIndex2);
private:
    IPackageData ** pDataA;  // 0x0
    unsigned char * pUIDsA;  // 0x8
    unsigned short uiDataSize;  // 0x10
    unsigned char ucNextUID;  // 0x12
};

class BGSPackageDataNameMap : public BSIntrusiveRefCounted {
public:
    struct NameMapData {
        struct FindUIDFunctor {
            bool operator()(const BGSPackageDataNameMap::NameMapData & arNameMapData, unsigned char acUID) const;
        };
        NameMapData();
        BSFixedString strName;  // 0x0
        unsigned char ucUID;  // 0x8
        bool bPublic;  // 0x9
    };
    bool Remove(unsigned char aucUID);
    bool Compare(BGSPackageDataNameMap & arOtherMap) const;
    void Copy(BGSPackageDataNameMap & arOtherMap);
    bool GetPublic(unsigned char aucUID) const;
    const char * GetName(unsigned char aucUID) const;
    void SetPublic(unsigned char aucUID, bool abPublic);
    void SetName(unsigned char aucUID, const char * acName);
    void Load(TESFile * apFile);
    unsigned int QSize() const;
private:
    BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator> NameMap;  // 0x8
};

template <class T>
class BGSNamedPackageData : public T {
public:
    BGSNamedPackageData();
    virtual ~BGSNamedPackageData();
    virtual void InitItem(TESForm *);
    virtual void Copy(const IPackageData *);
    virtual bool Compare(const IPackageData * apCompare) const;
    virtual void Load(TESFile * apFile);
    virtual const BSFixedString & QType() const = 0;
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const = 0;
protected:
    bool QUserFlag() const;
    void SetUserFlag(bool abSet);
private:
    static const unsigned __int64 uiPublicFlagC;
    static const unsigned __int64 uiUserFlagC;
    static const unsigned __int64 uiFlagMaskC;
    static const unsigned __int64 uiNameMaskC;
    unsigned __int64 NameAndFlags;
};

template <class T, class U, class V, class W>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T> {
    virtual void InternalLoad(TESFile *) = 0;
public:
    BGSPackageDataBasicTemplate();
    virtual ~BGSPackageDataBasicTemplate();
    virtual void Copy(const IPackageData * apSource);
    virtual bool Compare(const IPackageData * apCompare) const;
    virtual void Load(TESFile * apFile);
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual const BSFixedString & QType() const;
    static const BSFixedString & QTypeS();
    void SetData(U aData);
    U QData() const;
protected:
    U Data;
};

template <class T, class U, class V, class W>
class BGSPackageDataSaveableTemplate : public BGSPackageDataBasicTemplate<IPackageData, U, V, W> {
public:
    struct PACKAGE_DATA_DATA {
        U SavedData;
    };
    typedef BGSPackageDataBasicTemplate<IPackageData, U, V, W> Base;
private:
    virtual void InternalLoad(TESFile * apFile);
};

template <class T, class U, class V>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T> {
    virtual void InternalLoad(TESFile *) = 0;
public:
    BGSPackageDataPointerTemplate();
    virtual ~BGSPackageDataPointerTemplate();
    virtual void Copy(const IPackageData * apSource);
    virtual bool Compare(const IPackageData * apCompare) const;
    virtual void InitItem(TESForm * apOwner);
    virtual void Load(TESFile * apFile);
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual const BSFixedString & QType() const;
    static const BSFixedString & QTypeS();
    void SetData(U * apData);
    U * QData() const;
protected:
    U * Pointer;
};
