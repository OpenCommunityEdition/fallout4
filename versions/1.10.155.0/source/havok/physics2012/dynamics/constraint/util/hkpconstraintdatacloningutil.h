#pragma once

class hkpConstraintData;

class hkpConstraintDataCloningUtil {
public:
    static hkpConstraintData *deepClone(const hkpConstraintData *);
};
