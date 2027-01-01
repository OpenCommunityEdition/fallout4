#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstcreatefactory.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatFormObject;
class CombatObject;
class CombatObjectBase;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;
class CombatSharedObject;
template <class T, class U, int V> class BSTCreateFactoryManager;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class CombatObjectBase : public NiRefObject {
public:
    virtual unsigned int GetObjectType() const = 0;
private:
    CombatObjectBase(const CombatObjectBase &);
public:
    CombatObjectBase();
    virtual ~CombatObjectBase();
    static unsigned int GenerateClassType(const char * apClassName);
private:
    CombatObjectBase & operator=(const CombatObjectBase &);
};

template <class T, class U, class V, class W>
class CombatObjectT : public CombatObjectBase {
public:
    virtual void SaveGame(V *) const = 0;
    virtual void LoadGame(W *) = 0;
    static void Save(V * apSaveGameBuffer, T * apCombatObject);
    static T * Load(W * apLoadGameBuffer);
    static void SkipLoad(W * apLoadGameBuffer);
    static void SavePointer(V * apSaveGameBuffer, T * apCombatObject);
    static T * LoadPointer(W * apLoadGameBuffer);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectSaveLoadManager();
    ~CombatObjectSaveLoadManager();
    static CombatObjectSaveLoadManager & QInstance();
    void SetObject(unsigned __int64 auiCombatObjectID, CombatObjectBase * apCombatObject);
    CombatObjectBase * GetObjectA(unsigned __int64 auiCombatObjectID) const;
    bool HasObject(unsigned __int64 auiCombatObjectID) const;
protected:
    static CombatObjectSaveLoadManager * pInstance;
    BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> Map;  // 0x0
};

class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer>, public CombatObjectSaveLoadManager {
public:
    static CombatObjectSaveLoadManager & QInstance();
};

class CombatObjectSaveManager : public CombatObjectSaveLoadManager {
};

class CombatObjectLoadManager : public CombatObjectSaveLoadManager {
};

template <class T>
class AutoRegisterCombatObject : private AutoRegisterCreator<T, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> > {
public:
    AutoRegisterCombatObject();
};
