#pragma once
#include "bscore/bstsingleton.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatDebugManager;
class TESObjectREFR;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class CombatDebugManager : public BSTSingletonSDM<CombatDebugManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void Update() {}
    void Debug(const char * apInput, TESObjectREFR * apRef) {}
    void ToggleDebug(const char * apInput, TESObjectREFR * apRef) {}
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const {}
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer) {}
};
