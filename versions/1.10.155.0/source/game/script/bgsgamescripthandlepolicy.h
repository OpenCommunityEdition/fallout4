#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bsscript/bsscriptobject.h"

class BSFixedString;
class BSStorage;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSScript { struct IObjectHandlePolicy; }
namespace GameScript { class BaseHandleReaderWriter; class DataFileHandleReaderWriter; class SaveFileHandleReaderWriter; }

namespace GameScript {

class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
    virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int & aruiType) const;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const;
    virtual unsigned __int64 EmptyHandle() const;
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void * apObject) const;
    virtual bool HasParent(unsigned __int64 ahChildHandle) const;
    virtual unsigned __int64 GetParentHandle(unsigned __int64 ahChildHandle) const;
    virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 ahNewHandle) const;
    virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 aSaveHandle) const;
    virtual void * GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const;
    virtual void PersistHandle(unsigned __int64 auiHandle);
    virtual void ReleaseHandle(unsigned __int64 auiHandle);
    virtual void ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString & arsString) const;
    static unsigned __int64 GetHandleForFormID(unsigned int auiFormID);
    static unsigned __int64 GetHandleForAliasID(unsigned short ausAliasID, unsigned int auiQuestID);
    static unsigned __int64 GetHandleForInventoryID(unsigned short ausUniqueID, unsigned int auiContainerFormID);
    static unsigned __int64 GetHandleForActiveEffectID(unsigned short ausEffectID, unsigned int auiTargetFormID);
    static unsigned __int64 GetHandleForInputEnableLayerID(unsigned int auiLayerID);
    void GetInventoryObjOrFormFromHandle(unsigned __int64 ahCObj, TESObjectREFR *& arpContainer, unsigned short & arusUniqueID, TESForm *& arpForm);
    void GetInventoryObjFromHandle(unsigned __int64 ahCObj, TESObjectREFR *& arpContainer, unsigned short & arusUniqueID, TESObjectREFR *& arpInWorldREFR);
    void TemporaryPersistHandle(unsigned __int64 auiHandle);
    unsigned int GetPersistCount() const;
    void UpdatePersistence();
    void DropAllPersistenceData();
    void HandleSaveLoadRemap(unsigned int aOldFormID, unsigned int aNewFormID);
    unsigned int GetSaveRemappedFormID(unsigned int aSavedFormID) const;
    void DropSaveLoadRemapData();
private:
    BSSpinLock kPersistLock;  // 0x8
    BSTHashMap<unsigned __int64, unsigned int, BSTDefaultScatterTable> kPersistRefCount;  // 0x10
    BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> kQueuedPromotes;  // 0x40
    BSSpinLock RemapLock;  // 0x70
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ChangedFormIDs;  // 0x78
};

class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter {
protected:
    virtual bool WriteFormID(BSStorage &, unsigned int) const = 0;
    virtual bool ReadFormID(const BSStorage &, unsigned int &) const = 0;
private:
    BaseHandleReaderWriter(const GameScript::BaseHandleReaderWriter & aHandlePolicy);
public:
    BaseHandleReaderWriter(const BSScript::IObjectHandlePolicy & aHandlePolicy);
    virtual unsigned short GetHandleVersion() const;
    virtual bool WriteHandle(BSStorage & arkStorage, unsigned __int64 akObjHandle) const;
    virtual bool ReadHandle(const BSStorage & aStorage, unsigned __int64 & arObjHandle) const;
    virtual bool ReadHandleNoRemap(const BSStorage & aStorage, unsigned __int64 & arObjHandle) const;
private:
    GameScript::BaseHandleReaderWriter & operator=(const GameScript::BaseHandleReaderWriter &);
    const BSScript::IObjectHandlePolicy & TheHandlePolicy;  // 0x8
};

class DataFileHandleReaderWriter : public GameScript::BaseHandleReaderWriter {
    DataFileHandleReaderWriter(const GameScript::DataFileHandleReaderWriter &);
public:
    DataFileHandleReaderWriter(TESFile & arDestFile, const BSScript::IObjectHandlePolicy & aHandlePolicy);
protected:
    virtual bool WriteFormID(BSStorage & arkStorage, unsigned int auiFormID) const;
    virtual bool ReadFormID(const BSStorage & arkStorage, unsigned int & aruiFormID) const;
private:
    GameScript::DataFileHandleReaderWriter & operator=(const GameScript::DataFileHandleReaderWriter &);
    TESFile & rkDestFile;  // 0x10
};

class SaveFileHandleReaderWriter : public GameScript::BaseHandleReaderWriter {
    SaveFileHandleReaderWriter(const GameScript::SaveFileHandleReaderWriter & aHandlePolicy);
public:
    SaveFileHandleReaderWriter(const BSScript::IObjectHandlePolicy & aHandlePolicy);
protected:
    virtual bool WriteFormID(BSStorage & arkStorage, unsigned int auiFormID) const;
    virtual bool ReadFormID(const BSStorage & arkStorage, unsigned int & aruiFormID) const;
private:
    GameScript::SaveFileHandleReaderWriter & operator=(const GameScript::SaveFileHandleReaderWriter &);
};

}  // namespace GameScript
