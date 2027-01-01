#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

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
    typedef hkFlags<hknpConstraint::FlagsEnum, unsigned char> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpConstraint();
    ~hknpConstraint();
    void init(const hknpConstraintCinfo &, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void initImmediate(hknpBodyId, hknpBodyId, hkpConstraintData *);
    void initImmediateExportable(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>);
    bool isValid() const;
    unsigned int isEnabled() const;
    unsigned int isDisabled() const;
    unsigned int isImmediate() const;
    unsigned int isPermanent() const;
    unsigned int isExportable() const;
    unsigned int hasRuntime() const;
private:
    void _initCommon(hknpBodyId, hknpBodyId, hkpConstraintData *);
    void _initPermanent(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkFlags<hknpConstraint::FlagsEnum, unsigned char>);
    void _initImmediate(hknpBodyId, hknpBodyId, hkpConstraintData *, hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>);
public:
    static const hkInternalClassMember Members[0];
    hknpBodyId m_bodyIdA;  // 0x0
    hknpBodyId m_bodyIdB;  // 0x4
    hkRefPtr<hkpConstraintData> m_data;  // 0x8
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_id;  // 0x10
    hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> m_immediateId;  // 0x14
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;  // 0x16
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type;  // 0x17
    const hkpConstraintAtom * m_atoms;  // 0x18
    unsigned short m_sizeOfAtoms;  // 0x20
    unsigned short m_sizeOfSchemas;  // 0x22
    unsigned char m_numSolverResults;  // 0x24
    unsigned char m_numSolverElemTemps;  // 0x25
    unsigned short m_runtimeSize;  // 0x26
    hkpConstraintRuntime * m_runtime;  // 0x28
    unsigned __int64 m_userData;  // 0x30
};
