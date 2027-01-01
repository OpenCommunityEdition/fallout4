#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstcreatefactory.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\combatobject.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatFormObject;
class CombatObject;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;
class CombatSharedObject;

// An object of the combat AI that is saved. The type of its class tells how to make it again when a game is loaded.
class CombatObjectBase : public NiRefObject {
public:
    virtual unsigned int GetObjectType() const = 0;
private:
    CombatObjectBase(const CombatObjectBase &);
public:
    CombatObjectBase() {}
    virtual ~CombatObjectBase();
    static unsigned int GenerateClassType(const char *apClassName);
private:
    CombatObjectBase &operator=(const CombatObjectBase &);
};

// T is the class that derives from this one. An object that several others point to is saved once, which is what the manager is for.
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    virtual void SaveGame(SaveBuffer *apSaveGameBuffer) const = 0;
    virtual void LoadGame(LoadBuffer *apLoadGameBuffer) = 0;

    static void Save(SaveBuffer *apSaveGameBuffer, T *apCombatObject);
    static T *Load(LoadBuffer *apLoadGameBuffer);
    static void SkipLoad(LoadBuffer *apLoadGameBuffer) { Load(apLoadGameBuffer); }
    template <class U> static void Load(LoadBuffer *apLoadGameBuffer, U *&arpCombatObject) {
        arpCombatObject = static_cast<U *>(Load(apLoadGameBuffer));
    }

    template <class U> static void Load(LoadBuffer *apLoadGameBuffer, NiPointer<U> &arspCombatObject) {
        arspCombatObject = static_cast<U *>(Load(apLoadGameBuffer));
    }

    // Only the number of an object that is saved somewhere else.
    static void SavePointer(SaveBuffer *apSaveGameBuffer, T *apCombatObject);
    static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
    template <class U> static void LoadPointer(LoadBuffer *apLoadGameBuffer, NiPointer<U> &arspCombatObject) {
        arspCombatObject = static_cast<U *>(LoadPointer(apLoadGameBuffer));
    }
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectSaveLoadManager() { pInstance = this; }
    ~CombatObjectSaveLoadManager() { pInstance = 0; }

    static CombatObjectSaveLoadManager &QInstance() {
        BSASSERT(77, pInstance, "CombatObjectSaveLoadManager has not been initialized");
        return *pInstance;
    }

    void SetObject(unsigned __int64 auiCombatObjectID, CombatObjectBase *apCombatObject) { Map.SetAt(auiCombatObjectID, apCombatObject); }
    CombatObjectBase *GetObjectA(unsigned __int64 auiCombatObjectID) const {
        NiPointer<CombatObjectBase> spObject;
        Map.GetAt(auiCombatObjectID, spObject);
        return spObject;
    }

    bool HasObject(unsigned __int64 auiCombatObjectID) const { return Map.QContainsKey(auiCombatObjectID); }

protected:
    static __declspec(thread) CombatObjectSaveLoadManager *pInstance;
    BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>> Map;
};

class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager>, public CombatObjectSaveLoadManager {
public:
    static CombatObjectSaveLoadManager &QInstance() {
        return BSTSingletonSDM<CombatObjectSharedSaveLoadManager>::QInstance();
    }
};

class CombatObjectSaveManager : public CombatObjectSaveLoadManager {
};

class CombatObjectLoadManager : public CombatObjectSaveLoadManager {
};

// An object of this class makes class T known to the factory that loading uses.
template <class T>
class AutoRegisterCombatObject : private AutoRegisterCreator<T, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> > {
public:
    AutoRegisterCombatObject()
        : AutoRegisterCreator<T, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> >(T::GetClassType()) {}
};
