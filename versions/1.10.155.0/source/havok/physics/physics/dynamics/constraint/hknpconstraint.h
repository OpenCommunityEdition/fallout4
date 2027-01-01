#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

class hkClass;
class hknpConstraintCinfo;
struct hkInternalClassMember;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hknpConstraint {
public:
    enum FlagsEnum {
        NO_FLAGS,
        IS_EXPORTABLE,
        IS_IMMEDIATE,
        IS_DISABLED = 4,
        IS_DESTRUCTION_INTERNAL = 8,
        AUTO_REMOVE_ON_DESTRUCTION_RESET = 16,
        AUTO_REMOVE_ON_DESTRUCTION = 32,
        RAISE_CONSTRAINT_FORCE_EVENTS = 64,
        RAISE_CONSTRAINT_FORCE_EXCEEDED_EVENTS = 128,
    };
    typedef hkFlags<FlagsEnum, unsigned char> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConstraint);
    static const hkClass &staticClass();
    hknpConstraint();
    ~hknpConstraint();
    void init(const hknpConstraintCinfo &, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void initImmediate(hknpBodyId, hknpBodyId, hkpConstraintData *);
    void initImmediateExportable(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>);
    bool isValid() const;
    unsigned int isEnabled() const { return m_flags.noneIsSet(IS_DISABLED); }
    unsigned int isDisabled() const { return m_flags.anyIsSet(IS_DISABLED); }
    unsigned int isImmediate() const { return m_flags.anyIsSet(IS_IMMEDIATE); }
    unsigned int isPermanent() const;
    unsigned int isExportable() const;
    unsigned int hasRuntime() const;
private:
    void _initCommon(hknpBodyId, hknpBodyId, hkpConstraintData *);
    void _initPermanent(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkFlags<FlagsEnum, unsigned char>);
    void _initImmediate(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>);
public:
    static const hkInternalClassMember Members[];
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_id;
    hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> m_immediateId;
    hkFlags<FlagsEnum, unsigned char> m_flags;
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type;
    const hkpConstraintAtom *m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    hkpConstraintRuntime *m_runtime;
    unsigned __int64 m_userData;
};

#include "havok/physics/physics/dynamics/constraint/hknpconstraint.inl"
