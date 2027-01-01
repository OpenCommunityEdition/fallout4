#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"

class hknpBody;

class hknpCollisionCacheRange : public hkBlockStreamBase::Range {
};

struct hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED,
        ACTIVATE,
    };
};

struct hknpActivationBehavior {
    enum Enum {
        KEEP_DEACTIVATED,
        ACTIVATE,
        ACTIVATE_NEW_OVERLAPS,
    };
};

struct hknpCommandDispatchType {
    enum Enum {
        POST_SOLVE,
        AS_SOON_AS_POSSIBLE,
    };
};

struct hknpShapeKeyPath {
    hknpShapeKeyPath(unsigned int, int);
    hknpShapeKeyPath();
    void reset();
    void appendSubKey(unsigned int subkey, int sizeInBits);
    unsigned int makeKey(unsigned int subkey, int sizeInBits) const;
    unsigned int getKey() const;
    void setFromKey(unsigned int, int);
    void setUnusedBits();
    int getKeySize() const;
protected:
    unsigned int m_key;  // 0x0
    int m_size;  // 0x4
};

struct hknpJacobianGridType {
    enum Enum {
        JOINT_CONSTRAINT,
        MOVING_CONTACT,
        FIXED_CONTACT,
        NUM_TYPES,
    };
};

struct hknpConstraintSolverType {
    enum Enum {
        CONTACT_CONSTRAINT_SOLVER,
        ATOM_CONSTRAINT_SOLVER,
        USER_1,
        USER_2,
        USER_3,
        USER_4,
        USER_5,
        USER_6,
        NUM_TYPES,
    };
};

struct hknpContactSolverType {
    enum Enum {
        STREAM,
        MX,
        NUM_TYPES,
    };
};

struct hknpBodyPropertyKeys {
};

struct hknpShapePropertyKeys {
};

struct hknpAngularTimType {
    typedef unsigned char StorageType;
    static int DegreeToInt(int);
    static unsigned char DegreeToInt8(int angle);
    void setZero();
    void setMax();
    void setFromFloat(float);
    void setFromFloatCeil(float);
    float toFloat() const;
    void setFromInt(int);
    int toInt() const;
    void setFrom8Bit(unsigned char);
    unsigned char to8Bit() const;
    unsigned char m_value;  // 0x0
};

struct hknpSolverIdDiscriminant {
};

struct hknpIslandIdDiscriminant {
};

struct hknpCollisionCacheType {
    enum Enum {
        TRIGGER,
        GSK,
        SET_SHAPE_KEY_A,
        COMPOSITE_BASE,
        CONVEX_COMPOSITE = 3,
        COMPOSITE_COMPOSITE,
        DISTANCE_FIELD,
        SHAPE_KEY_ARRAY,
        USER,
        NUM_TYPES,
    };
};

struct hknpCollisionCacheDestructReason {
    enum Enum {
        AABBS_DONT_OVERLAP,
        OBJECTS_TOO_FAR,
        BODY_IS_INVALID,
        SHAPE_TAG_CHANGED,
        CACHE_DISABLED,
        CACHE_DEACTIVATED,
        CACHE_DELETED_BY_USER,
        CACHE_DUPLICATED_ENTRY_FOUND,
        BODY_MOTION_CHANGED,
    };
};

struct hknpQueryFilterData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpQueryFilterData(const hknpBody &);
    hknpQueryFilterData();
    void setFromBody(const hknpBody & body);
    hknpMaterialId m_materialId;  // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;  // 0x4
    hkPadSpu<unsigned __int64> m_userData;  // 0x8
};
