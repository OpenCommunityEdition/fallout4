#pragma once

class CombatBehaviorThread;

// A pointer to an object that may be on the stack of a behavior thread, where it can move.
class CombatPtr {
public:
    CombatPtr() : pPointer(0), uiOffset(static_cast<unsigned int>(-1)) {}
    CombatPtr(const void *apObject);
    CombatPtr(CombatBehaviorThread *apThread, const void *apObject);

    CombatBehaviorThread *QThread() const { return static_cast<CombatBehaviorThread *>(const_cast<void *>(pPointer)); }
    unsigned int QOffset() const { return uiOffset; }

    template <class T> operator T *() const { return static_cast<T *>(GetObjectA()); }
    bool operator==(const CombatPtr &arObjectPtr) const { return pPointer == arObjectPtr.pPointer && uiOffset == arObjectPtr.uiOffset; }

protected:
    void *GetObjectA() const;

    const void *pPointer;
    unsigned int uiOffset;
};

struct AutoSetCurrentCombatBehaviorThread {
    AutoSetCurrentCombatBehaviorThread(CombatBehaviorThread *apThread);
    ~AutoSetCurrentCombatBehaviorThread();

    CombatBehaviorThread *pPreviousThread;
};
