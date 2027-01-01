#pragma once
#include "havok/physics/constraint/atom/hkpconstraintatom.h"

class hkpConstraintInstance;
class hkpConstraintOwner;
class hkpEntity;
class hkpWorld;
struct hkConstraintInternal;
struct hkpModifierConstraintAtom;

class hkpWorldConstraintUtil {
public:
    static void addConstraint(hkpWorld *, hkpConstraintInstance *);
    static void removeConstraint(hkpConstraintInstance *);
    static hkpConstraintInstance *getConstraint(const hkpEntity *, const hkpEntity *);
    static void addModifier(hkpConstraintInstance *, hkpConstraintOwner &, hkpModifierConstraintAtom *);
    static void removeAndDeleteModifier(hkpConstraintInstance *, hkpConstraintOwner &, hkpConstraintAtom::AtomType);
    static hkpModifierConstraintAtom *findModifier(hkpConstraintInstance *, hkpConstraintAtom::AtomType);
    static hkpModifierConstraintAtom *findLastModifier(hkpConstraintInstance *);
    static void updateFatherOfMovedAtom(hkpConstraintInstance *, const hkpConstraintAtom *, const hkpConstraintAtom *, int);
    static hkpConstraintAtom *getTerminalAtom(const hkConstraintInternal *);
};
