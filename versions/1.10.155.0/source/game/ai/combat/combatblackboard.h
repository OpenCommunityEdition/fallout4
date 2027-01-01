#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorstack.h"

class AITimer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class CombatBehaviorContextBase;
class CombatBlackboard;
class CombatBlackboardFlag;
class CombatBlackboardManager;
class CombatBlackboardMemberBase;
class CombatDebugText;
class CombatStaticBlackboardMemberBase;
template <class T, class U> class CombatBehaviorStaticBlackboardBase;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBlackboardMemberBase {
public:
    virtual ~CombatBlackboardMemberBase();
    virtual unsigned int GetObjectSize() const = 0;
    virtual void CreateObject(void *) const = 0;
    virtual void CreateObject(void *, void *) const = 0;
    virtual void DestroyObject(void *) const = 0;
    virtual void MergeObjects(void *, const void *) const = 0;
    virtual void SaveObject(BGSSaveGameBuffer *, void *) const = 0;
    virtual void LoadObject(BGSLoadGameBuffer *, void *) const = 0;
    CombatBlackboardMemberBase(const char * apName);
    const BSFixedString & QName() const;
protected:
    BSFixedString Name;  // 0x8
};

template <class T, class U>
class CombatBlackboardMember : public T {
public:
    CombatBlackboardMember(const char * apName);
    virtual unsigned int GetObjectSize() const;
    virtual void CreateObject(void * apObject, void * apCopyObject) const;
    virtual void CreateObject(void * apObject) const;
    virtual void DestroyObject(void * apObject) const;
    virtual void MergeObjects(void * apObject1, const void * apObject2) const;
    virtual void SaveObject(BGSSaveGameBuffer * apSaveGameBuffer, void * apObject) const;
    virtual void LoadObject(BGSLoadGameBuffer * apLoadGameBuffer, void * apObject) const;
};

template <class T>
class CombatBlackboardKey : public CombatBlackboardMember<CombatBlackboardMemberBase, T> {
public:
    CombatBlackboardKey(const char * apName);
};

class CombatBlackboardFlag {
protected:
    CombatBlackboardFlag(const CombatBlackboardFlag &);
public:
    CombatBlackboardFlag(const char * apName, unsigned int auiIndex);
    const BSFixedString & QName() const;
    unsigned int QFlag() const;
protected:
    BSFixedString Name;  // 0x0
    unsigned int uiFlag;  // 0x8
};

class CombatBlackboard {
public:
    CombatBlackboard();
    ~CombatBlackboard();
    bool QFlag(const CombatBlackboardFlag & arFlag) const;
    bool CheckFlag(const CombatBlackboardFlag * apFlag) const;
    void SetFlag(const CombatBlackboardFlag & arFlag, bool abValue);
    unsigned int QFlags() const;
    bool QEmpty() const;
    void Merge(const CombatBlackboard & arBlackboard);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    bool IsOffsetValid(unsigned int auiOffset) const;
    static const unsigned int REMOVED_FLAG;
    BSTHashMap<const CombatBlackboardMemberBase *, unsigned int, BSTDefaultScatterTable> Map;  // 0x0
    CombatBehaviorStack Stack;  // 0x30
    BSReadWriteLock Lock;  // 0x40
    unsigned int uiFlags;  // 0x48
};

class CombatBlackboardManager : public BSTSingletonImplicit<CombatBlackboardManager> {
public:
    const CombatBlackboardMemberBase * GetMember(const BSFixedString & arName) const;
    void AddMember(const CombatBlackboardMemberBase * apMember);
    const CombatBlackboardFlag * GetFlag(unsigned int auiFlag) const;
    void AddFlag(const CombatBlackboardFlag * apFlag);
protected:
    BSTHashMap<BSFixedString, const CombatBlackboardMemberBase *, BSTDefaultScatterTable> MemberMap;  // 0x0
    BSTHashMap<unsigned int, const CombatBlackboardFlag *, BSTDefaultScatterTable> FlagMap;  // 0x30
};

class CombatStaticBlackboardMemberBase : public CombatBlackboardMemberBase {
public:
    CombatStaticBlackboardMemberBase(const char * apName);
    void SetOffset(unsigned int auiOffset);
    unsigned int QOffset() const;
protected:
    unsigned int uiOffset;  // 0x10
};

template <class T, class U>
class CombatStaticBlackboardMember : public CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer> {
public:
    CombatStaticBlackboardMember(const char * apName);
};

template <class T>
class CombatStaticBlackboardMemberArray : public BSTSingletonImplicit<CombatStaticBlackboardMemberArray<T> > {
public:
    const CombatStaticBlackboardMemberBase * FindMember(const BSFixedString & arName) const;
    unsigned int QMemberSize() const;
    unsigned int QMemberCount() const;
    const CombatStaticBlackboardMemberBase * QMember(unsigned int auiIndex) const;
protected:
    BSTArray<const CombatStaticBlackboardMemberBase *, BSTArrayHeapAllocator> MemberArray;
    unsigned int uiMemberSize;
};

template <class T>
class CombatStaticBlackboard : public T {
public:
    CombatStaticBlackboard();
    ~CombatStaticBlackboard();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
};

template <class T, class U>
class CombatBehaviorStaticBlackboardBase : public CombatBehaviorContextBase {
public:
    void AllocateBuffer(unsigned int auiSize);
    void DeallocateBuffer(unsigned int);
    char * GetBuffer() const;
    static unsigned int GetMemberSize();
};

template <class T, class U>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > {
};
