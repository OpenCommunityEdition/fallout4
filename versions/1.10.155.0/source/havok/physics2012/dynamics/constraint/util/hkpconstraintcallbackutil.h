#pragma once

class hkpConstraintInstance;
struct hkpConstraintBrokenEvent;
struct hkpConstraintRepairedEvent;

class hkpConstraintCallbackUtil {
public:
    static void fireConstraintAdded(hkpConstraintInstance *);
    static void fireConstraintRemoved(hkpConstraintInstance *);
    static void fireConstraintDeleted(hkpConstraintInstance *);
    static void fireConstraintBroken(const hkpConstraintBrokenEvent &);
    static void fireConstraintRepaired(const hkpConstraintRepairedEvent &);
};
