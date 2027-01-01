#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorstack.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatDebugText;

// A name on a blackboard. Its class knows how to handle the data, which are only bytes to the blackboard.
class CombatBlackboardMemberBase {
public:
    virtual ~CombatBlackboardMemberBase();
    virtual unsigned int GetObjectSize() const = 0;
    virtual void CreateObject(void *apObject) const = 0;
    virtual void CreateObject(void *apObject, void *apCopyObject) const = 0;
    virtual void DestroyObject(void *apObject) const = 0;
    virtual void MergeObjects(void *apObject1, const void *apObject2) const = 0;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &, void *) const = 0;
#endif
    virtual void SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, void *apObject) const = 0;
    virtual void LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, void *apObject) const = 0;

    CombatBlackboardMemberBase(const char *apName);

    const BSFixedString &QName() const { return Name; }

protected:
    BSFixedString Name;
};

template <class T, class U>
class CombatBlackboardMember : public T {
public:
    CombatBlackboardMember(const char *apName) : T(apName) {}

    virtual unsigned int GetObjectSize() const { return sizeof(U); }
    virtual void CreateObject(void *apObject) const { new (apObject) U(); }
    virtual void CreateObject(void *apObject, void *apCopyObject) const { new (apObject) U(*static_cast<U *>(apCopyObject)); }
    virtual void DestroyObject(void *apObject) const { static_cast<U *>(apObject)->~U(); }
    virtual void MergeObjects(void *apObject1, const void *apObject2) const;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &arDebugText, void *apObject) const;
#endif
    virtual void SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, void *apObject) const;
    virtual void LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, void *apObject) const;
};

template <class T>
class CombatBlackboardKey : public CombatBlackboardMember<CombatBlackboardMemberBase, T> {
public:
    CombatBlackboardKey(const char *apName);
};

class CombatBlackboardFlag {
protected:
    CombatBlackboardFlag(const CombatBlackboardFlag &);

public:
    CombatBlackboardFlag(const char *apName, unsigned int auiIndex);

    const BSFixedString &QName() const { return Name; }
    unsigned int QFlag() const { return uiFlag; }

protected:
    BSFixedString Name;
    unsigned int uiFlag;
};

// What the behaviors of an actor or of a combat group tell each other. A value is there only after it has been set.
class CombatBlackboard {
public:
    CombatBlackboard();
    ~CombatBlackboard();

    template <class T, class U> void Set(const CombatBlackboardKey<T> &arKey, const U &arData) { Set(arKey, T(arData)); }
    template <class T> void Set(const CombatBlackboardKey<T> &arKey, const T &arData);
    template <class T> bool Get(const CombatBlackboardKey<T> &arKey, T &arData) const;
    template <class T> T *Get(const CombatBlackboardKey<T> &arKey) const;
    template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const;
    template <class T> T &GetData(const CombatBlackboardKey<T> &arKey);
    template <class T> void Remove(const CombatBlackboardKey<T> &arKey);
    template <class T> bool HasData(const CombatBlackboardKey<T> &arKey) const;

    // For keys whose value is a set.
    template <class T, class U> void Add(const CombatBlackboardKey<BSTSet<T> > &arKey, const U &arData);
    template <class T, class U> bool HasData(const CombatBlackboardKey<BSTSet<T> > &arKey, const U &arData) const;

    bool QFlag(const CombatBlackboardFlag &arFlag) const { return (uiFlags & arFlag.QFlag()) > 0; }
    bool CheckFlag(const CombatBlackboardFlag *apFlag) const { return apFlag && QFlag(*apFlag); }
    void SetFlag(const CombatBlackboardFlag &arFlag, bool abValue) {
        if (abValue)
            uiFlags |= arFlag.QFlag();
        else
            uiFlags &= ~arFlag.QFlag();
    }

    unsigned int QFlags() const { return uiFlags; }
    bool QEmpty() const { return Map.QSize() == 0 && uiFlags == 0; }

    void Merge(const CombatBlackboard &arBlackboard);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText &arDebugText) const;

protected:
    // The place of a value that was removed stays in the map, for the next time that the key is set.
    bool IsOffsetValid(unsigned int auiOffset) const { return (auiOffset & REMOVED_FLAG) == 0; }

    static const unsigned int REMOVED_FLAG = 0xF0000000;

    BSTHashMap<const CombatBlackboardMemberBase *, unsigned int> Map;
    CombatBehaviorStack Stack;
    mutable BSReadWriteLock Lock;
    unsigned int uiFlags;
};

class CombatBlackboardManager : public BSTSingletonImplicit<CombatBlackboardManager> {
public:
    const CombatBlackboardMemberBase *GetMember(const BSFixedString &arName) const;
    void AddMember(const CombatBlackboardMemberBase *apMember);
    const CombatBlackboardFlag *GetFlag(unsigned int auiFlag) const;
    void AddFlag(const CombatBlackboardFlag *apFlag);

protected:
    BSTHashMap<BSFixedString, const CombatBlackboardMemberBase *> MemberMap;
    BSTHashMap<unsigned int, const CombatBlackboardFlag *> FlagMap;
};

// A static blackboard has all its members from the start, each at its own offset.
class CombatStaticBlackboardMemberBase : public CombatBlackboardMemberBase {
public:
    CombatStaticBlackboardMemberBase(const char *apName) : CombatBlackboardMemberBase(apName), uiOffset(0) {}

    void SetOffset(unsigned int auiOffset) { uiOffset = auiOffset; }
    unsigned int QOffset() const { return uiOffset; }

protected:
    unsigned int uiOffset;
};

// A member of type U of the blackboards of class T.
template <class T, class U>
class CombatStaticBlackboardMember : public CombatBlackboardMember<CombatStaticBlackboardMemberBase, U> {
public:
    CombatStaticBlackboardMember(const char *apName);
};

template <class T>
class CombatStaticBlackboardMemberArray : public BSTSingletonImplicit<CombatStaticBlackboardMemberArray<T> > {
public:
    template <class U> void AddMember(CombatStaticBlackboardMember<T, U> *apMember, unsigned int auiOffset);
    const CombatStaticBlackboardMemberBase *FindMember(const BSFixedString &arName) const;
    unsigned int QMemberSize() const { return uiMemberSize; }
    unsigned int QMemberCount() const { return MemberArray.QSize(); }
    const CombatStaticBlackboardMemberBase *QMember(unsigned int auiIndex) const { return MemberArray[auiIndex]; }

protected:
    BSTArray<const CombatStaticBlackboardMemberBase *> MemberArray;
    unsigned int uiMemberSize;
};

// T provides the buffer.
template <class T>
class CombatStaticBlackboard : public T {
public:
    CombatStaticBlackboard();
    ~CombatStaticBlackboard();

    template <class U, class V> void SetMember(const CombatStaticBlackboardMember<T, U> &arMember, const V &arData);
    template <class U> U &GetMember(const CombatStaticBlackboardMember<T, U> &arMember);

    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// The members of a context follow it on the stack of its thread. T is the class of the context.
template <class T, class U>
class CombatBehaviorStaticBlackboardBase : public U {
public:
    void AllocateBuffer(unsigned int auiSize);
    void DeallocateBuffer(unsigned int auiSize);
    char *GetBuffer() const;
    template <class V> static void AddMember(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<T, U>, V> *apMember);
    static unsigned int GetMemberSize();
};

template <class T, class U>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, U> > {};

#include "game/ai/combat/combatblackboard.inl"
