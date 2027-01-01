#pragma once

class CombatBehaviorThread;
class CombatPtr;

class CombatPtr {
public:
    CombatPtr(CombatBehaviorThread * apThread, const void * apObject);
    CombatPtr(const void * apObject);
    CombatPtr();
    CombatBehaviorThread * QThread() const;
    unsigned int QOffset() const;
    bool operator==(const CombatPtr & arObjectPtr) const;
protected:
    void * GetObjectA() const;
    const void * pPointer;  // 0x0
    unsigned int uiOffset;  // 0x8
};

struct AutoSetCurrentCombatBehaviorThread {
    AutoSetCurrentCombatBehaviorThread(CombatBehaviorThread * apThread);
    ~AutoSetCurrentCombatBehaviorThread();
    CombatBehaviorThread * pPreviousThread;  // 0x0
};
