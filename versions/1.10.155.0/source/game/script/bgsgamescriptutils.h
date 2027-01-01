#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstset.h"
#include "bsmain/bspointerhandle.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class Actor;
class BGSBaseAlias;
class BGSStoryEvent;
class TESForm;
class TESObjectREFR;

namespace ScriptShared {

static const BSFixedString sUserFlagConditional("conditional");

}  // namespace ScriptShared

namespace GameScript {

class FormOrInventoryObj;
class RefrOrInventoryObj;

struct SuspendedScript {
    SuspendedScript() : uiStackID(0) {}
    SuspendedScript(unsigned int auiStackID, BSScript::IVirtualMachine *apVM) : uiStackID(auiStackID), pVM(apVM) {}
    SuspendedScript(const SuspendedScript &akOther) : uiStackID(akOther.uiStackID), pVM(akOther.pVM) {}

    SuspendedScript &operator=(const SuspendedScript &);
    bool Save(BSStorage &arkStorage) const;
    bool Load(const BSStorage &akStorage);
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

bool SaveSuspendedScriptArray(BSStorage &arkStorage, const BSTArray<SuspendedScript, BSTArrayHeapAllocator> &akSuspendedScripts);
bool LoadSuspendedScriptArray(const BSStorage &akStorage, BSTArray<SuspendedScript, BSTArrayHeapAllocator> &arkSuspendedScripts);

// Errors with the name of the object that they are about
void LogFormError(const TESForm *apObj, const char *apError, BSScript::IVirtualMachine *apVM, unsigned int aStackID,
                  BSScript::ErrorLogger::Severity aSeverity);
void LogFormError(const TESForm *apFormOrContainer, unsigned short aUniqueID, const char *apError, BSScript::IVirtualMachine *apVM,
                  unsigned int aStackID, BSScript::ErrorLogger::Severity aSeverity);
void LogFormError(const RefrOrInventoryObj &aObj, const char *asError, BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity);
void LogFormError(const FormOrInventoryObj &aObj, const char *asError, BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity);
void LogAliasError(const BGSBaseAlias *apAlias, const char *apError, BSScript::IVirtualMachine *apVM, unsigned int aStackID,
                   BSScript::ErrorLogger::Severity aSeverity);
void LogHandleError(unsigned __int64 aObjHandle, const char *apError, BSScript::IVirtualMachine *apVM, unsigned int aStackID,
                    BSScript::ErrorLogger::Severity aSeverity);

bool WriteFormIDToSave(BSStorage &arkStorage, unsigned int auiFormID);
bool ReadFormIDFromSave(const BSStorage &aStorage, unsigned int &arFormID);
bool ReadFormIDFromSaveNoRemap(const BSStorage &aStorage, unsigned int &arFormID);

void TranslateAndDispatchStoryEvent(unsigned __int64 ahTargetObj, const BGSStoryEvent &akEvent, BSScript::IVirtualMachine &arVM);

bool DetectionLOSToTarget(Actor *apActorViewer, TESObjectREFR *apTargetRefr, bool &arbPickPerformed);
bool DirectLOSToTarget(const TESObjectREFR *apViewerRefr, const BSFixedString &asViewerNode, TESObjectREFR *apTargetRefr,
                       const BSFixedString &asTargetNode, bool &arbPickPerformed);
bool CheckDetectionLOSValid(Actor *apViewer, TESObjectREFR *apTarget, BSScript::IVirtualMachine *apVM, unsigned int auiStackID);

bool SaveObjectReferenceHandle(BSStorage &arkStorage, const BSPointerHandle<TESObjectREFR> &ahObj);
bool LoadObjectReferenceHandle(const BSStorage &aStorage, BSPointerHandle<TESObjectREFR> &arObj, bool &arDataValid);

bool CreateVarFromValue(unsigned __int64 ahObjToConvert, const BSTSmartPointer<BSScript::ObjectTypeInfo> &apTargetType,
                        BSScript::IVirtualMachine &arVM, BSScript::Variable &arVarOut);

bool SaveEmptyMap(BSStorage &arStorage);
bool SaveEmptySet(BSStorage &arStorage);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine &aVM);

class SortBySaveIDFunctor {
    SortBySaveIDFunctor(const SortBySaveIDFunctor &aSaveLoadInterface);
public:
    SortBySaveIDFunctor(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) : SaveLoadInterface(aSaveLoadInterface) {}
    int operator()(const BSTSmartPointer<BSScript::Object> &apObj1, const BSTSmartPointer<BSScript::Object> &apObj2) const;
private:
    SortBySaveIDFunctor &operator=(const SortBySaveIDFunctor &);
    const BSScript::IVMSaveLoadInterface &SaveLoadInterface;
};

// Saving and loading the maps of the event handlers. A value V has Save, Load, SaveEmpty and QEmpty.

template <class K, class V, class CompareFunctor, class SaveKeyFunctor>
bool SaveMap(const BSTHashMap<K, BSTSmartPointer<V>, BSTDefaultScatterTable> &aMapToSave, const CompareFunctor &aCompareFunctor,
             const SaveKeyFunctor &aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
             const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) {
    bool bRetVal = arStorage.Write(aMapToSave.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        aMapToSave.ForEach([&bRetVal, &aSaveKeyFunctor, &aSaveLoadInterface, &aHandleReaderWriter,
                           &arStorage](const K &aKey, const BSTSmartPointer<V> &apValue) {
            bRetVal = bRetVal && aSaveKeyFunctor(aKey);
            if (apValue != 0)
                bRetVal = bRetVal && apValue->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
            else
                bRetVal = bRetVal && V::SaveEmpty(arStorage);
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        });
    }
    return bRetVal;
}

template <class K, class V, class LoadKeyFunctor>
bool LoadMap(BSTHashMap<K, BSTSmartPointer<V>, BSTDefaultScatterTable> &aMapToLoad, const LoadKeyFunctor &aLoadKeyFunctor,
             const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter,
             const BSStorage &aStorage,
             bool &arDataValid) {
    unsigned int uiValueCount = 0;
    bool bRetVal = aStorage.Read(uiValueCount) == BSStorageDefs::NONE;
    aMapToLoad.Reserve(uiValueCount);

    K key;
    for (unsigned int uiCurValue = 0; bRetVal && uiCurValue < uiValueCount; uiCurValue++) {
        bool bEntryValid = true;
        bRetVal = aLoadKeyFunctor(key, bEntryValid);
        if (bRetVal) {
            BSTSmartPointer<V> spNewValue(new V);
            bRetVal = spNewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, bEntryValid);
            if (bRetVal && bEntryValid && !spNewValue->QEmpty())
                aMapToLoad.SetAt(key, spNewValue);
        }
        arDataValid = arDataValid && bEntryValid;
    }
    return bRetVal;
}

template <class K, class CompareFunctor, class SaveKeyFunctor>
bool SaveSet(const BSTSet<K, BSTScatterTableDefaultHashPolicy> &aSetToSave, const CompareFunctor &aCompareFunctor,
             const SaveKeyFunctor &aSaveKeyFunctor,
             BSStorage &arStorage) {
    bool bRetVal = arStorage.Write(aSetToSave.QSize()) == BSStorageDefs::NONE;
    if (bRetVal)
        aSetToSave.ForEach(aSaveKeyFunctor);
    return bRetVal;
}

template <class K, class LoadKeyFunctor>
bool LoadSet(BSTSet<K, BSTScatterTableDefaultHashPolicy> &aSetToLoad, const LoadKeyFunctor &aLoadKeyFunctor, const BSStorage &aStorage,
             bool &arDataValid) {
    unsigned int uiKeyCount = 0;
    bool bRetVal = aStorage.Read(uiKeyCount) == BSStorageDefs::NONE;

    K key;
    for (unsigned int uiCurKey = 0; bRetVal && uiCurKey < uiKeyCount; uiCurKey++) {
        bool bKeyValid = true;
        bRetVal = aLoadKeyFunctor(key, bKeyValid);
        if (bRetVal && bKeyValid)
            aSetToLoad.AddElement(key);
        arDataValid = arDataValid && bKeyValid;
    }
    return bRetVal;
}

// Calls the functor with the value of a key, which is added if it is not there.
template <class K, class V, class T>
void AddToMapAndCall(BSTHashMap<K, BSTSmartPointer<V>, BSTDefaultScatterTable> &arMap, const K &arKeyToAdd, const T &aFunctor) {
    BSTSmartPointer<V> pValue;
    if (!arMap.GetAt(arKeyToAdd, pValue) || pValue == 0) {
        pValue = new V;
        arMap.SetAt(arKeyToAdd, pValue);
    }
    aFunctor(pValue);
}

// Calls the functor with the value of a key if it is there, and removes it if it is empty then.
template <class K, class V, class T>
void GetFromMapCallAndClear(BSTHashMap<K, BSTSmartPointer<V>, BSTDefaultScatterTable> &arMap, const K &arKeyToFind, const T &aFunctor) {
    BSTSmartPointer<V> pValue;
    if (arMap.GetAt(arKeyToFind, pValue)) {
        bool bCleanup = pValue == 0;
        if (!bCleanup) {
            aFunctor(pValue);
            bCleanup = pValue->QEmpty();
        }
        if (bCleanup)
            arMap.Remove(arKeyToFind);
    }
}

// Calls the functor with what is registered for each alias of a reference.
template <class T>
class DispatchAndClean : public TESObjectREFRDef::IAliasFunctor {
public:
    template <class FunctorType>
    DispatchAndClean(const BSScript::IObjectHandlePolicy &aHandlePolicy,
                     BSTHashMap<unsigned __int64, BSTSmartPointer<T>, BSTDefaultScatterTable> &arMap,
                     const FunctorType &aFunctor)
        : HandlePolicy(aHandlePolicy), rMap(arMap), Functor(aFunctor) {}

    virtual ~DispatchAndClean() {}

    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &arRefAlias) {
        unsigned __int64 hAlias = HandlePolicy.EmptyHandle();
        if (BGSRefCollectionAlias::IsRefCollectionAlias(&arRefAlias))
            hAlias = HandlePolicy.GetHandleForObject(BGSRefCollectionAlias::uiTypeID, &arRefAlias);
        else
            hAlias = HandlePolicy.GetHandleForObject(BGSRefAlias::uiTypeID, &arRefAlias);
        GetFromMapCallAndClear(rMap, hAlias, Functor.Functor);
        return BSContainer::Continue;
    }

private:
    DispatchAndClean(const DispatchAndClean<T> &);
    DispatchAndClean<T> &operator=(const DispatchAndClean<T> &);

    const BSScript::IObjectHandlePolicy &HandlePolicy;
    BSTHashMap<unsigned __int64, BSTSmartPointer<T>, BSTDefaultScatterTable> &rMap;
    BSTThreadScrapFunction<void __cdecl(const BSTSmartPointer<T> &)> Functor;
};

// Takes an object out of the values of a map, and those out of the map that are empty then. With an object as the key, the object is in the
// values only.
template <class V>
void ForceReleaseObjectMap(unsigned __int64 aObject, BSTHashMap<unsigned __int64, V, BSTDefaultScatterTable> &aMapToClean) {
    aMapToClean.ConditionalRemove([aObject](unsigned __int64 aTarget, const V &aspList, bool &arRemove) {
        arRemove = aTarget == aObject;
        if (!arRemove && aspList != 0) {
            aspList->ForceReleaseObject(aObject);
            arRemove = aspList->QEmpty();
        }
        return BSContainer::Continue;
    });
}

template <class K, class V>
void ForceReleaseObjectMap(unsigned __int64 aObject, BSTHashMap<K, V, BSTDefaultScatterTable> &aMapToClean) {
    aMapToClean.ConditionalRemove([aObject](const K &, const V &aspList, bool &arRemove) {
        arRemove = false;
        if (aspList != 0) {
            aspList->ForceReleaseObject(aObject);
            arRemove = aspList->QEmpty();
        }
        return BSContainer::Continue;
    });
}

// An object has another handle now.
template <class V>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle,
                      BSTHashMap<unsigned __int64, V, BSTDefaultScatterTable> &aMapToAdjust) {
    aMapToAdjust.ForEach([aOldHandle, aNewHandle](unsigned __int64, const V &aspList) {
        if (aspList != 0)
            aspList->HandleChanged(aOldHandle, aNewHandle);
        return BSContainer::Continue;
    });

    V spListToMove;
    if (aMapToAdjust.GetAt(aOldHandle, spListToMove)) {
        aMapToAdjust.Remove(aOldHandle);
        if (spListToMove != 0)
            aMapToAdjust.SetAt(aNewHandle, spListToMove);
    }
}

template <class K, class V>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<K, V, BSTDefaultScatterTable> &aMapToAdjust) {
    aMapToAdjust.ForEach([aOldHandle, aNewHandle](const K &, const V &aspList) {
        if (aspList != 0)
            aspList->HandleChanged(aOldHandle, aNewHandle);
        return BSContainer::Continue;
    });
}

}  // namespace GameScript
