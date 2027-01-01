#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssafesleep.h"

#undef BS_FILE
#ifdef BS_ALT_BSNONREENTRANTSPINLOCK   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSNonReentrantSpinLock.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSNonReentrantSpinLock.h"
#endif

// A lock that spins, for very short sections. Its thread must not lock it again.
class BSNonReentrantSpinLock {
    BSNonReentrantSpinLock(const BSNonReentrantSpinLock &);

public:
    BSNonReentrantSpinLock() : uiLock(0) {}
    ~BSNonReentrantSpinLock() {}

    void Lock() {
        BSSafeSleep sleeper;
        while (BSAtomicCompareExchange(&uiLock, 0, 1) != 0)
            sleeper.Sleep();
        _mm_mfence();
    }

    bool TryLock() {
        bool bLocked = BSAtomicCompareExchange(&uiLock, 0, 1) == 0;
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }

    void Unlock() {
        BSASSERT(73, uiLock == 1, "Unlock called on lock that isn't locked");
        _mm_mfence();
        BSAtomicAssign(uiLock, 0);
    }

private:
    BSNonReentrantSpinLock &operator=(const BSNonReentrantSpinLock &);

    unsigned int uiLock;
};
