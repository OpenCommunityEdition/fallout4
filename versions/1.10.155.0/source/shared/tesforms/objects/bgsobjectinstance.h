#pragma once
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
    BGSObjectInstance(const BGSObjectInstance & arCopy);
    BGSObjectInstance(TESForm * apObject, TBO_InstanceData * apInstanceData);
    TESForm * QObject() const;
    const TBO_InstanceData * QInstanceData() const;
    const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> & QInstanceDataPtr() const;
    bool IsValid() const;
    BGSObjectInstance & operator=(const BGSObjectInstance & arCopy);
    bool operator==(const BGSObjectInstance & arObjectInstance) const;
    bool operator!=(const BGSObjectInstance & arObjectInstance) const;
    TESForm * operator->() const;
    const TESForm & operator*() const;
    operator void *() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer, TESObjectREFR * apRef, bool abIgnoreFailure) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer, TESObjectREFR * ahRef);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
protected:
    TESForm * pObject;  // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance & arObjectInstance);
    BGSObjectInstanceT(T * apObject, TBO_InstanceData * apInstanceData);
    T * QObject() const;
    const typename T::InstanceData * QInstanceData() const;
    T * operator->() const;
    const T & operator*() const;
    static const typename T::InstanceData * GetObjectInstanceData(const BGSObjectInstanceT<T> & arObject);
};
