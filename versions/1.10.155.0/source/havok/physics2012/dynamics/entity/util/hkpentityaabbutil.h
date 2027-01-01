#pragma once

class hkpEntity;
struct hkpCollisionInput;

class hkValueIndexPair {
public:
    bool operator<(const hkValueIndexPair &) const;
    unsigned int m_value;
    unsigned int m_index;
};

class hkpEntityAabbUtil {
public:
    static void entityBatchRecalcAabb(const hkpCollisionInput *, hkpEntity *const *, int);
    static void entityBatchInvalidateAabb(hkpEntity *const *, int);
};
