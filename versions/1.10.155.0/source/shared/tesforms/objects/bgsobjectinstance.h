#pragma once
#include "shared/tesforms/objects/tesobject.h"
#include "bssystem/bstsmartpointer.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class TBO_InstanceData;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> class BGSObjectInstanceT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance &arCopy);
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData = nullptr);
    TESForm *QObject() const { return pObject; }
    const TBO_InstanceData *QInstanceData() const { return spInstanceData.GetPtr(); }
    const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> &QInstanceDataPtr() const { return spInstanceData; }
    bool IsValid() const { return pObject != 0; }
    BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
    bool operator==(const BGSObjectInstance &arObjectInstance) const {
        return arObjectInstance.pObject == pObject && arObjectInstance.spInstanceData == spInstanceData;
    }
    bool operator!=(const BGSObjectInstance &arObjectInstance) const {
        return arObjectInstance.pObject != pObject || arObjectInstance.spInstanceData != spInstanceData;
    }
    TESForm *operator->() const { return pObject; }
    const TESForm &operator*() const;
    operator void *() const { return pObject; }
    template <class T>
    operator T *() const { return static_cast<T *>(pObject); }
    template <class T>
    bool operator==(T *apObject) const { return apObject == pObject; }
    template <class T>
    bool operator!=(T *apObject) const { return apObject != pObject; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer, TESObjectREFR *apRef, bool abIgnoreFailure) const;
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer, TESObjectREFR *ahRef);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
protected:
    TESForm *pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance &arObjectInstance)
        : BGSObjectInstance(arObjectInstance.QObject(), const_cast<TBO_InstanceData *>(arObjectInstance.QInstanceData())) {}
    BGSObjectInstanceT(T *apObject, TBO_InstanceData *apInstanceData = nullptr) : BGSObjectInstance(apObject, apInstanceData) {}
    T *QObject() const { return static_cast<T *>(pObject); }
    const typename T::InstanceData *QInstanceData() const {
        return static_cast<const typename T::InstanceData *>(spInstanceData.GetPtr());
    }
    T *operator->() const { return static_cast<T *>(pObject); }
    const T &operator*() const { return *static_cast<const T *>(pObject); }
    static const typename T::InstanceData *GetObjectInstanceData(const BGSObjectInstanceT<T> &arObject) {
        return arObject.QInstanceData() ? arObject.QInstanceData()
                                        : static_cast<const typename T::InstanceData *>(arObject.QObject() ? arObject->GetBaseInstanceData() : 0);
    }
};
