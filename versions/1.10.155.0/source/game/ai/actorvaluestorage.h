#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"

class ActorValueInfo;
class ActorValueStorage;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
struct Modifiers;
template <class T, class U> struct BSTTuple;

struct Modifiers {
    Modifiers(const Modifiers & arThat);
    Modifiers();
    Modifiers & operator=(const Modifiers & arThat);
    bool operator==(const Modifiers & arThat) const;
    float GetSum() const;
    bool GetAllZero() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert();
    float fModifiers[3];  // 0x0
};

class ActorValueStorage {
public:
    ActorValueStorage();
    ~ActorValueStorage();
    bool IsEmpty() const;
    float GetBaseActorValue(const ActorValueInfo & arInfo) const;
    bool GetBaseValueAt(const ActorValueInfo & arInfo, float & arResult) const;
    void SetBaseActorValue(const ActorValueInfo & arInfo, float afValue);
    void RemoveBaseActorValue(const ActorValueInfo & arInfo);
    void ClearBaseValues();
    const Modifiers * GetModifiers(const ActorValueInfo & arInfo) const;
    Modifiers * AddModifiers(const ActorValueInfo & arInfo);
    void DeleteModifiers(const ActorValueInfo & arInfo);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert();
    void CopyFrom(const ActorValueStorage & arSource);
    bool Compare(const ActorValueStorage & arSource) const;
private:
    void ClearData();
    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> BaseValuesA;  // 0x0
    BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator> ModifiersA;  // 0x18
    BSReadWriteLock AVLock;  // 0x30
};
