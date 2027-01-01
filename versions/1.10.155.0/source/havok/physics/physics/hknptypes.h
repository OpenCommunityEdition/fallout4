#pragma once
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"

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

// The mask of the first N bits of a key.
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpShapeKeyPath {
    hknpShapeKeyPath(unsigned int, int);
    hknpShapeKeyPath() : m_key(0xFFFFFFFF), m_size(0) {}
    void reset() {
        m_key = 0xFFFFFFFF;
        m_size = 0;
    }
    void appendSubKey(unsigned int subkey, int sizeInBits) {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }
    unsigned int makeKey(unsigned int subkey, int sizeInBits) const {
        const int size = m_size + sizeInBits;
        const unsigned int shiftedSubkey = ((subkey + 1) << (sizeof(m_key) * 8 - size)) - 1;
        const unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return shiftedSubkey | maskedOldKey;
    }
    unsigned int getKey() const { return m_key; }
    void setFromKey(unsigned int key, int size) {
        m_key = key;
        m_size = size;
    }
    void setUnusedBits();
    int getKeySize() const;
protected:
    unsigned int m_key;
    int m_size;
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
    enum {
        MASS_PROPERTIES = 0xF100,
    };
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
    int toInt() const { return m_value; }
    void setFrom8Bit(unsigned char value) { m_value = value; }
    unsigned char to8Bit() const;
    unsigned char m_value;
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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpQueryFilterData);
    hknpQueryFilterData(const hknpBody &);
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
    void setFromBody(const hknpBody &body);
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};
