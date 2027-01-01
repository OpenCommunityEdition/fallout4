#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsunloadedformbuffer.h"

class BGSChangeFlags;
class BGSFormChanges;
class BGSUnloadedFormBuffer;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSFormChanges {
public:
    BGSFormChanges(const BGSChangeFlags &ariChangeFlags, BGSUnloadedFormBuffer &arUnloadedFormBuffer)
        : iChangeFlags(ariChangeFlags) { UnloadedFormBuffer = arUnloadedFormBuffer; }

    BGSFormChanges() {}

    BGSChangeFlags iChangeFlags;
    BGSUnloadedFormBuffer UnloadedFormBuffer;
};

class BGSSaveLoadChangesMap : public BSTHashMap<unsigned int, BGSFormChanges, BSTDefaultScatterTable> {
public:
    typedef BSTHashMap<unsigned int, BGSFormChanges, ::BSTDefaultScatterTable> BaseType;
    BGSSaveLoadChangesMap();
    ~BGSSaveLoadChangesMap();
    void RemoveAllChanges();
    bool HasChanges(unsigned int aiFormID);
    bool GetChanges(unsigned int aiFormID, BGSFormChanges &arChanges);
    BGSChangeFlags GetChangeFlags(unsigned int aiFormID) const;
    bool CheckChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags) const;
    BGSUnloadedFormBuffer GetChangeBuffer(unsigned int aiFormID) const;
    void AddChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags);
    void SetChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags);
    void SetChanges(unsigned int aiFormID, const BGSFormChanges &arChanges);
    bool RemoveChanges(unsigned int aiFormID);
    bool RemoveChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags);

    template <class Functor>
    bool SafeConditionalRemoveAt(unsigned int aiFormID, Functor &arFunctor) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(RWLock);
        return BaseType::ConditionalRemoveAt(aiFormID, arFunctor);
    }

private:
    BSReadWriteLock RWLock;
};
