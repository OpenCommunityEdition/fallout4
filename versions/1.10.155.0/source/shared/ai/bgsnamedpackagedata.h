#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/fileio/tesfile.h"
#include "shared/sharedenums.h"
#ifdef BETAVERSION
class Actor;
class IDebugText;
#endif

#ifdef BETAVERSION
namespace BSCoreMessage {
void Warning(WARNING_TYPES aeType, const char *apFormat, ...);
}
#endif

#undef BS_FILE
#ifdef BS_ALT_BGSNAMEDPACKAGEDATA   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/AI/BGSNamedPackageData.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\ai\\BGSNamedPackageData.h"
#endif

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
#ifdef BETAVERSION
public:
    void RenderDebugInfo(IDebugText *apDebugText, Actor *apActor, TESForm *apParentForm, const BSTSmartPointer<BGSPackageDataNameMap> &arspNameMap) const;
#endif
};

class BGSPackageDataNameMap : public BSIntrusiveRefCounted {
public:
    struct NameMapData {
        struct FindUIDFunctor {
            bool operator()(const BGSPackageDataNameMap::NameMapData &arNameMapData, unsigned char acUID) const {
                return arNameMapData.ucUID == acUID;
            }
        };
        NameMapData() : ucUID(-1), bPublic(true) {}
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

// A package datum whose name is one integer with two flags in the low bits of the string's pointer.
template <class T>
class BGSNamedPackageData : public T {
public:
    BGSNamedPackageData();
    virtual ~BGSNamedPackageData();
    virtual void InitItem(TESForm *) {}
    virtual void Copy(const IPackageData *) {}
    virtual bool Compare(const IPackageData *apCompare) const;
    virtual void Load(TESFile *apFile);
    virtual const BSFixedString &QType() const = 0;
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const = 0;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(IDebugText *, Actor *, TESForm *, const char *) const;
#endif
protected:
    bool QUserFlag() const { return (NameAndFlags & uiUserFlagC) != 0; }
    void SetUserFlag(bool abSet);
private:
    static const unsigned __int64 uiPublicFlagC = 1;
    static const unsigned __int64 uiUserFlagC = 2;
    static const unsigned __int64 uiFlagMaskC = uiPublicFlagC | uiUserFlagC;
    static const unsigned __int64 uiNameMaskC = ~uiFlagMaskC;
    unsigned __int64 NameAndFlags;
};

template <class T>
BGSNamedPackageData<T>::BGSNamedPackageData() : NameAndFlags(uiPublicFlagC) {
    new (&NameAndFlags) BSFixedString;
    BSASSERT(217, (NameAndFlags & uiFlagMaskC) == 0, "BSFixedString's default constructor set unexpected bits");
}

template <class T>
BGSNamedPackageData<T>::~BGSNamedPackageData() {
    NameAndFlags &= uiNameMaskC;
    reinterpret_cast<BSFixedString *>(&NameAndFlags)->~BSFixedString();
}

template <class T>
bool BGSNamedPackageData<T>::Compare(const IPackageData *apCompare) const {
    const BGSNamedPackageData<T> *pcompare = dynamic_cast<const BGSNamedPackageData<T> *>(apCompare);
    if (pcompare && (NameAndFlags & uiNameMaskC) == (pcompare->NameAndFlags & uiNameMaskC))
        return false;
    return true;
}

template <class T>
void BGSNamedPackageData<T>::Load(TESFile *apFile) {
    if (apFile->GetTESChunk() == BNAM_ID) {
        char cname[MAX_PATH];
        apFile->GetChunkData(cname, sizeof(cname));
        apFile->NextChunk();

        unsigned __int64 uiname = NameAndFlags & uiNameMaskC;
        *reinterpret_cast<BSFixedString *>(&uiname) << cname;
        BSASSERT(257, (uiname & uiFlagMaskC) == 0, "BSFixedString's << operator set unexpected bits");
        NameAndFlags = (NameAndFlags & uiFlagMaskC) | uiname;
    }

    if (apFile->GetTESChunk() == PNAM_ID) {
        unsigned int uipublic = 0;
        apFile->GetChunkData(&uipublic, sizeof(uipublic));
        apFile->NextChunk();

        if (uipublic)
            NameAndFlags |= uiPublicFlagC;
        else
            NameAndFlags &= ~uiPublicFlagC;
    }
}

template <class T>
void BGSNamedPackageData<T>::SetUserFlag(bool abSet) {
    if (abSet)
        NameAndFlags |= uiUserFlagC;
    else
        NameAndFlags &= ~uiUserFlagC;
}

template <class T, class DataType, const BSFixedString &TypeName, const DataType *pDefault>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T> {
    virtual void InternalLoad(TESFile *) = 0;
public:
    BGSPackageDataBasicTemplate();
    virtual ~BGSPackageDataBasicTemplate() {}
    virtual void Copy(const IPackageData *apSource);
    virtual bool Compare(const IPackageData *apCompare) const;
    virtual void Load(TESFile *apFile);
    virtual bool Validate(BGSPackageDataValidationContext &) const { return true; }
    virtual const BSFixedString &QType() const { return TypeName; }
    static const BSFixedString &QTypeS() { return TypeName; }
    void SetData(DataType aData) { Data = aData; }
    DataType QData() const { return Data; }
protected:
    DataType Data;
};

template <class T, class DataType, const BSFixedString &TypeName, const DataType *pDefault>
BGSPackageDataBasicTemplate<T, DataType, TypeName, pDefault>::BGSPackageDataBasicTemplate() : Data(pDefault ? *pDefault : DataType()) {
}

template <class T, class DataType, const BSFixedString &TypeName, const DataType *pDefault>
void BGSPackageDataBasicTemplate<T, DataType, TypeName, pDefault>::Copy(const IPackageData *apSource) {
    const BGSPackageDataBasicTemplate *psource = dynamic_cast<const BGSPackageDataBasicTemplate *>(apSource);
    if (psource)
        Data = psource->Data;
}

template <class T, class DataType, const BSFixedString &TypeName, const DataType *pDefault>
bool BGSPackageDataBasicTemplate<T, DataType, TypeName, pDefault>::Compare(const IPackageData *apCompare) const {
    if (BGSNamedPackageData<T>::Compare(apCompare))
        return true;

    const BGSPackageDataBasicTemplate *pcompare = dynamic_cast<const BGSPackageDataBasicTemplate *>(apCompare);
    if (pcompare && Data == pcompare->Data)
        return false;
    return true;
}

template <class T, class DataType, const BSFixedString &TypeName, const DataType *pDefault>
void BGSPackageDataBasicTemplate<T, DataType, TypeName, pDefault>::Load(TESFile *apFile) {
    BGSNamedPackageData<T>::Load(apFile);
    InternalLoad(apFile);
}

template <class T, class DataType, const BSFixedString &TypeName, const DataType *pDefault>
class BGSPackageDataSaveableTemplate : public BGSPackageDataBasicTemplate<T, DataType, TypeName, pDefault> {
public:
    struct PACKAGE_DATA_DATA {
        DataType SavedData;
    };
    typedef BGSPackageDataBasicTemplate<T, DataType, TypeName, pDefault> Base;
private:
    virtual void InternalLoad(TESFile *apFile);
};

template <class T, class DataType, const BSFixedString &TypeName, const DataType *pDefault>
void BGSPackageDataSaveableTemplate<T, DataType, TypeName, pDefault>::InternalLoad(TESFile *apFile) {
    if (apFile->GetTESChunk() == CNAM_ID) {
        PACKAGE_DATA_DATA data;
        memset(&data, 0, sizeof(data));
        apFile->GetChunkData(&data, sizeof(data));
        apFile->NextChunk();
        Data = data.SavedData;
    } else {
        BSWARNING(WARN_MASTERFILE, "Error loading package data of type %s in %s", TypeName.QString(), apFile->GetFilename());
    }
}

template <class T, class PointerType, const BSFixedString &TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T> {
    virtual void InternalLoad(TESFile *) = 0;
public:
    BGSPackageDataPointerTemplate();
    virtual ~BGSPackageDataPointerTemplate();
    virtual void Copy(const IPackageData *apSource);
    virtual bool Compare(const IPackageData *apCompare) const;
    virtual void InitItem(TESForm *apOwner);
    virtual void Load(TESFile *apFile);
    virtual bool Validate(BGSPackageDataValidationContext &) const { return true; }
    virtual const BSFixedString &QType() const { return TypeName; }
    static const BSFixedString &QTypeS() { return TypeName; }
    void SetData(PointerType *apData) { Pointer = apData; }
    PointerType *QData() const { return Pointer; }
protected:
    PointerType *Pointer;
};

template <class T, class PointerType, const BSFixedString &TypeName>
BGSPackageDataPointerTemplate<T, PointerType, TypeName>::BGSPackageDataPointerTemplate() : Pointer(0) {
    Pointer = new PointerType;
}

template <class T, class PointerType, const BSFixedString &TypeName>
BGSPackageDataPointerTemplate<T, PointerType, TypeName>::~BGSPackageDataPointerTemplate() {
    delete Pointer;
}

template <class T, class PointerType, const BSFixedString &TypeName>
void BGSPackageDataPointerTemplate<T, PointerType, TypeName>::Copy(const IPackageData *apSource) {
    const BGSPackageDataPointerTemplate *psource = dynamic_cast<const BGSPackageDataPointerTemplate *>(apSource);
    if (psource) {
        PointerType *pdata = psource->Pointer;
        if (pdata) {
            delete Pointer;
            Pointer = new PointerType;
            Pointer->Copy(pdata);
        }
    }
}

template <class T, class PointerType, const BSFixedString &TypeName>
bool BGSPackageDataPointerTemplate<T, PointerType, TypeName>::Compare(const IPackageData *apCompare) const {
    if (BGSNamedPackageData<T>::Compare(apCompare))
        return true;

    const BGSPackageDataPointerTemplate *pcompare = dynamic_cast<const BGSPackageDataPointerTemplate *>(apCompare);
    if (pcompare && !Pointer->Compare(pcompare->Pointer))
        return false;
    return true;
}

template <class T, class PointerType, const BSFixedString &TypeName>
void BGSPackageDataPointerTemplate<T, PointerType, TypeName>::InitItem(TESForm *apOwner) {
    if (Pointer)
        Pointer->InitItem(apOwner);
}

template <class T, class PointerType, const BSFixedString &TypeName>
void BGSPackageDataPointerTemplate<T, PointerType, TypeName>::Load(TESFile *apFile) {
    BGSNamedPackageData<T>::Load(apFile);
    InternalLoad(apFile);
}
