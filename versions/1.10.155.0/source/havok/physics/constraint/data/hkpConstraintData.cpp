#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1419c8260
// hkMath::max2<int,int>   hkssemathfuncs.inl:823
namespace f4m_1419c8270 {
int hkMath_max2(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419c8270

// @f4 0x1419c8270
// hkMath::_max2<int>   hkmathfuncs.h:828
namespace f4m_1419c8280 {
int hkMath_max2_2(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419c8280

// @f4 0x1419c8280
// hkpConstraintData::hkpConstraintData   hkpconstraintdata.cpp:16
namespace f4m_1419c8290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5478[];

Object* hkpConstraintData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd5478;
    return apArg1;
}
}   // namespace f4m_1419c8290

// @f4 0x1419c82a0
// hkpConstraintData::setMaximumLinearImpulse   hkpconstraintdata.cpp:187
namespace f4m_1419c82b0 {
struct Obj_1419c82b0
{
    void hkpConstraintData_setMaximumLinearImpulse();
};

void Obj_1419c82b0::hkpConstraintData_setMaximumLinearImpulse()
{
}
}   // namespace f4m_1419c82b0

// @f4 0x1419c82b0
// hkpConstraintData::setMaximumAngularImpulse   hkpconstraintdata.cpp:192
namespace f4m_1419c82c0 {
struct Obj_1419c82c0
{
    void hkpConstraintData_setMaximumAngularImpulse();
};

void Obj_1419c82c0::hkpConstraintData_setMaximumAngularImpulse()
{
}
}   // namespace f4m_1419c82c0

// @f4 0x1419c82c0
// hkpConstraintData::setBreachImpulse   hkpconstraintdata.cpp:197
namespace f4m_1419c82d0 {
// hkpConstraintData::setBodyToNotify - notification hook with no work to do.
// src: PC_PDB_2019 0x1419c82d0

class hkpConstraintData {
public:
    virtual void setBodyToNotify(int bodyIdx);
};

void hkpConstraintData::setBodyToNotify(int bodyIdx) {
}
}   // namespace f4m_1419c82d0

// @f4 0x1419c82d0
// hkpConstraintData::getMaximumLinearImpulse   hkpconstraintdata.cpp:202
namespace f4m_1419c82e0 {
// src: PC_PDB_2019 0x1419c82e0
//
// hkpConstraintData::getMaximumLinearImpulse: the base constraint data has no
// impulse limit, so it reports the largest impulse the solver can hold.

class hkpConstraintData
{
public:
	virtual float getMaximumLinearImpulse() const;
};

float hkpConstraintData::getMaximumLinearImpulse() const
{
	return 3.40282e38f;
}
}   // namespace f4m_1419c82e0

// @f4 0x1419c82e0
// hkpConstraintData::getMaximumAngularImpulse   hkpconstraintdata.cpp:207
namespace f4m_1419c82f0 {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float hkpConstraintData_getMaximumAngularImpulse() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c82f0
// Plain constraints never break: the breaking impulse is the largest real.
// (The linker folded this identical body into slot 11 as well.)
float hkpConstraintData::hkpConstraintData_getMaximumAngularImpulse() const
{
    return HK_REAL_MAX;
}
}   // namespace f4m_1419c82f0

// @f4 0x1419c82f0
// hkpConstraintData::getBreachImpulse   hkpconstraintdata.cpp:212
namespace f4m_1419c8300 {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float getBreachImpulse() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c8300
// Plain constraints never break: the breaking impulse is the largest real.
float hkpConstraintData::getBreachImpulse() const
{
    return HK_REAL_MAX;
}
}   // namespace f4m_1419c8300

// @f4 0x1419c8300
// hkpConstraintData::setBodyToNotify   hkpconstraintdata.cpp:223
namespace f4m_1419c8310 {
struct Obj_1419c8310
{
    void hkpConstraintData_setBodyToNotify();
};

void Obj_1419c8310::hkpConstraintData_setBodyToNotify()
{
}
}   // namespace f4m_1419c8310

// @f4 0x1419c8310
// hkpConstraintData::getNotifiedBodyIndex   hkpconstraintdata.cpp:217
namespace f4m_1419c8320 {
unsigned char hkpConstraintData_getNotifiedBodyIndex()
{
    return 0xff;
}
}   // namespace f4m_1419c8320

// @f4 0x1419c8320
// hkpConstraintData::setSolvingMethod   hkpconstraintdata.cpp:228
namespace f4m_1419c8330 {
struct Obj_1419c8330
{
    void hkpConstraintData_setSolvingMethod();
};

void Obj_1419c8330::hkpConstraintData_setSolvingMethod()
{
}
}   // namespace f4m_1419c8330

// @f4 0x1419c8330
// hkpConstraintData::setInertiaStabilizationFactor   hkpconstraintdata.cpp:233
namespace f4m_1419c8340 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkpConstraintData_setInertiaStabilizationFactor(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1419c8340

// @f4 0x1419c8340
// hkpConstraintData::getInertiaStabilizationFactor   hkpconstraintdata.cpp:238
namespace f4m_1419c8350 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkpConstraintData_getInertiaStabilizationFactor(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1419c8350

// @f4 0x1419c8350
// hkpConstraintData::getSolverResults   hkpconstraintdata.cpp:31
namespace f4m_1419c8360 {
// src: PC_PDB_2019 0x1419c8360  virtual hkpSolverResults* hkpConstraintData::getSolverResults(hkpConstraintRuntime* runtime) const
void* hkpConstraintData_getSolverResults(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419c8360

// @f4 0x1419c8360
// hkpConstraintData::addInstance   hkpconstraintdata.cpp:23
namespace f4m_1419c8370 {
extern void hkString_memSet(uint64_t, uint64_t);

void hkpConstraintData_addInstance(uint64_t argument1,int64_t argument2)
{
  if (argument2 == 0) {
    return;
  }
  hkString_memSet((uint64_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace f4m_1419c8370

// @f4 0x1419c8380
// hkpConstraintData::buildJacobian   hkpconstraintdata.cpp:243
namespace f4m_1419c8390 {
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: PC_PDB_2019 0x1419c8390
class hkpConstraintData
{
public:
    virtual void hkpConstraintData_buildJacobian(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

void hkpConstraintData::hkpConstraintData_buildJacobian(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out)
{
}
}   // namespace f4m_1419c8390

// @f4 0x1419c8390
// hkpConstraintData::buildJacobianCallback   hkpconstraintdata.cpp:248
namespace f4m_1419c83a0 {
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

class hkpConstraintData {
public:
    virtual void buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

// src: PC_PDB_2019 0x1419c83a0
void hkpConstraintData::buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out) {}
}   // namespace f4m_1419c83a0

// @f4 0x1419c8600
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::AngularLimits1D>   hkpconstraintinfo.h:326
namespace f4m_1419c8610 {
// src: PC_PDB_2019 0x1419c8610
namespace hkpJacobianSchemaInfo {
struct Bilateral1D;
}

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <class T> void add();
};

template <> void hkpConstraintInfo::add<hkpJacobianSchemaInfo::Bilateral1D>()
{
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace f4m_1419c8610

// @f4 0x1419c8610
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::AngularMotor1D>   hkpconstraintinfo.h:326
namespace f4m_1419c8620 {
// src: PC_PDB_2019 0x1419c8620
//
// Adds the angular-motor schema's contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
};

void hkpConstraintInfo_add(hkpConstraintInfo* apInfo)
{
    apInfo->m_uiMaxSchemaSize += 0x40;
    apInfo->m_uiSchemaSize += 2;
    apInfo->m_uiNumSolverResults += 2;
}
}   // namespace f4m_1419c8620

// @f4 0x1419c8620
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::Bilateral1D>   hkpconstraintinfo.h:326
namespace f4m_1419c8630 {
struct hkpJacobianSchemaInfo {
    struct BilateralUserTau1D {};
};

struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <typename T> void add();
};

// src: PC_PDB_2019 0x1419c8630
template <>
void hkpConstraintInfo::add<hkpJacobianSchemaInfo::BilateralUserTau1D>() {
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace f4m_1419c8630

// @f4 0x1419c8630
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::BilateralUserTau1D>   hkpconstraintinfo.h:326
namespace f4m_1419c8640 {
struct Counter_1419c8640
{
    uint32_t unk00;   
    uint32_t a;       
    uint32_t b;       
    uint32_t c;       
};

void hkpConstraintInfo_add_2(Counter_1419c8640* counter)
{
    counter->a += 0x40;
    counter->b++;
    counter->c++;
}
}   // namespace f4m_1419c8640

// @f4 0x1419c8640
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::DeformableAngular3D>   hkpconstraintinfo.h:326
namespace f4m_1419c8650 {
struct Counter_1419c8650
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpConstraintInfo_add_3(Counter_1419c8650* counter)
{
    counter->unk04 -= 0xFFFFFF80;
    counter->unk08 += 3;
    counter->unk0c += 3;
}
}   // namespace f4m_1419c8650

// @f4 0x1419c8650
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::DeformableLinear3D>   hkpconstraintinfo.h:326
namespace f4m_1419c8660 {
struct Counter_1419c8660
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpConstraintInfo_add_4(Counter_1419c8660* counter)
{
    counter->unk04 -= 0xFFFFFF80;
    counter->unk08 += 3;
    counter->unk0c += 3;
}
}   // namespace f4m_1419c8660

// @f4 0x1419c8660
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::LinearMotor1D>   hkpconstraintinfo.h:326
namespace f4m_1419c8670 {
struct Counter_1419c8670
{
    uint32_t unk00;
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

void hkpConstraintInfo_add_5(Counter_1419c8670* counter)
{
    counter->a += 0x50;
    counter->b += 2;
    counter->c += 2;
}
}   // namespace f4m_1419c8670

// @f4 0x1419c8670
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::Pulley1D>   hkpconstraintinfo.h:326
namespace f4m_1419c8680 {
struct Counter_1419c8680
{
    uint32_t unk00;   
    uint32_t a;       
    uint32_t b;       
    uint32_t c;       
};

void hkpConstraintInfo_add_6(Counter_1419c8680* counter)
{
    counter->a += 0x40;
    counter->b++;
    counter->c++;
}
}   // namespace f4m_1419c8680

// @f4 0x1419c8680
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableAngular3D>   hkpconstraintinfo.h:326
namespace f4m_1419c8690 {
namespace hkpJacobianSchemaInfo
{
	struct StableAngular3D
	{
		enum
		{
			SCHEMA_SIZE = 48,
			NUM_SOLVER_RESULTS = 3,
			NUM_SOLVER_ELEM_TEMPS = 3
		};
	};
}

struct hkpConstraintInfo
{
	int m_maxSizeOfSchema;
	int m_sizeOfSchemas;
	int m_numSolverResults;
	int m_numSolverElemTemps;

	template <typename T>
	void add()
	{
		m_sizeOfSchemas += T::SCHEMA_SIZE;
		m_numSolverResults += T::NUM_SOLVER_RESULTS;
		m_numSolverElemTemps += T::NUM_SOLVER_ELEM_TEMPS;
	}
};

// src: PC_PDB_2019 0x1419c8690
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableAngular3D>();
}   // namespace f4m_1419c8690

// @f4 0x1419c8690
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableStiffSpring>   hkpconstraintinfo.h:326
namespace f4m_1419c86a0 {
// The schema sizes and solver result counts of one constraint atom type.
struct hkpJacobianSchemaInfo {
    struct StableStiffSpring {
        enum { Sizeof = 0x30, NumSolverResults = 1, NumSolverElemTemps = 1 };
    };
};

// What a constraint needs from the solver: schema bytes, results and temporaries.
struct hkpConstraintInfo {
    // Accounts for one atom of the given schema type.
    template <typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

// src: PC_PDB_2019 0x1419c86a0
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableStiffSpring>();
}   // namespace f4m_1419c86a0

// @f4 0x1419c86a0
// hkpConstraintInfo::add<hkpJacobianSchemaInfo::WheelFriction>   hkpconstraintinfo.h:326
namespace f4m_1419c86b0 {
struct hkpJacobianSchemaInfo
{
    struct WheelFriction
    {
        enum
        {
            Sizeof = 0x70,
            NumSolverResults = 0,
            NumSolverElemTemps = 2
        };
    };
};

struct hkpConstraintInfo
{
    // src: PC_PDB_2019 0x1419c86b0
    template<typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::WheelFriction>();
}   // namespace f4m_1419c86b0

// @f4 0x1419c86b0
// hkpConstraintInfo::addMultiple<hkpJacobianSchemaInfo::Angular1D>   hkpconstraintinfo.h:327
namespace f4m_1419c86c0 {
// src: PC_PDB_2019 0x1419c86c0
//
// hkpConstraintInfo::addMultiple: adds n solver results and n element temporaries,
// and grows the schema-size total by the block each schema of the given kind
// takes, which is 32 bytes for the angular 1-D schema.

namespace hkpJacobianSchemaInfo
{
struct Angular1D
{
};
}

class hkpConstraintInfo
{
public:
	template <class Schema>
	void addMultiple(int n)
	{
		m_sizeOfSchemas += n * 32;
		m_numSolverResults += n;
		m_numSolverElemTemps += n;
	}

	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

template void hkpConstraintInfo::addMultiple<hkpJacobianSchemaInfo::Angular1D>(int n);
}   // namespace f4m_1419c86c0

// @f4 0x1419c86c0
// hkpConstraintInfo::addMultiple<hkpJacobianSchemaInfo::AngularFriction1D>   hkpconstraintinfo.h:327
namespace f4m_1419c86d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

void hkpConstraintInfo_addMultiple(hkpConstraintInfo* info, int n)
{
    info->m_sizeOfSchemas += (n * 3) * 16;
    info->m_numSolverResults += n * 2;
    info->m_numSolverElemTemps += n * 2;
}
}   // namespace f4m_1419c86d0

// @f4 0x1419c86e0
// hkpConstraintInfo::addMultiple<hkpJacobianSchemaInfo::AngularMotor1D>   hkpconstraintinfo.h:327
namespace f4m_1419c86f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

void hkpConstraintInfo_addMultiple_2(hkpConstraintInfo* object, int n)
{
    object->m_sizeOfSchemas += n << 6;
    object->m_numSolverResults += n + n;
    object->m_numSolverElemTemps += n + n;
}
}   // namespace f4m_1419c86f0

// @f4 0x1419c8700
// hkAddByteOffsetConst<hkpConstraintAtom const >   hkbasetypes.h:57
namespace f4m_1419c8710 {
// hkAddByteOffsetConst_f: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_f(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1419c8710

// @f4 0x1419c8710
// hkEnum<enum hkpConstraintAtom::AtomType,unsigned short>::operator enum hkpConstraintAtom::AtomType   hkbasetypes.h:759
namespace f4m_1419c8720 {
// src: PC_PDB_2019 0x1419c8720  hkEnum<hkpConstraintAtom::AtomType,unsigned short>::operator hkpConstraintAtom::AtomType() const
struct hkEnum_operator_enum_hkpConstraintAtom_AtomType
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int hkEnum_operator_enum_hkpConstraintAtom_AtomType::get() const
{
    return value;
}
}   // namespace f4m_1419c8720

// @f4 0x1419c8720
// hkp2dAngConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:709
namespace f4m_1419c8730 {
struct AllocationStats {
    uint32_t pad0;
    uint32_t bytes;
    uint32_t countA;
    uint32_t countB;
};

void hkp2dAngConstraintAtom_addToConstraintInfo(void*, AllocationStats* stats) {
    stats->bytes += 0x40;
    stats->countA += 2;
    stats->countB += 2;
}
}   // namespace f4m_1419c8730

// @f4 0x1419c8730
// hkp3dAngConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:235
namespace f4m_1419c8740 {
struct Counter_1419c8740
{
    uint32_t unk00;
    uint32_t a;   
    uint32_t b;   
    uint32_t c;   
};

void hkp3dAngConstraintAtom_addToConstraintInfo(void* unused, Counter_1419c8740* counters)
{
    counters->a += 0x30;
    counters->b += 3;
    counters->c += 3;
}
}   // namespace f4m_1419c8740

// @f4 0x1419c8740
// hkpAngConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:737
namespace f4m_1419c8750 {
// src: PC_PDB_2019 0x1419c8750
//
// hkpAngConstraintAtom::addToConstraintInfo: one angular row per constrained axis
// goes into the constraint's totals, each row taking a 32-byte schema block.

class hkpConstraintInfo
{
public:
	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

class hkpConstraintAtom
{
public:
	unsigned short m_type;   // +0
};

class hkpAngConstraintAtom : public hkpConstraintAtom
{
public:
	void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

	unsigned char m_firstConstrainedAxis;   // +2
	unsigned char m_numConstrainedAxes;     // +3
};

void hkpAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
	unsigned char ucAxes = m_numConstrainedAxes;
	infoOut.m_sizeOfSchemas += ucAxes * 32;
	infoOut.m_numSolverResults += ucAxes;
	infoOut.m_numSolverElemTemps += ucAxes;
}
}   // namespace f4m_1419c8750

// @f4 0x1419c8760
// hkpAngFrictionConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:899
namespace f4m_1419c8770 {
struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

struct hkpAngFrictionConstraintAtom {
    unsigned short m_type;
    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    unsigned char m_pad5;
    unsigned char m_pad6;
    unsigned char m_pad7;
    float m_maxFrictionTorque;
    int m_padding;

    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c8770
void hkpAngFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    int n = m_numFrictionAxes;
    infoOut.m_sizeOfSchemas += 48 * n;
    infoOut.m_numSolverResults += 2 * n;
    infoOut.m_numSolverElemTemps += 2 * n;
}
}   // namespace f4m_1419c8770

// @f4 0x1419c8780
// hkpAngLimitConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:774
namespace f4m_1419c8790 {
struct Stats_1419c8790
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpAngLimitConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8790* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8790

// @f4 0x1419c8790
// hkpAngMotorConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:942
namespace f4m_1419c87a0 {
// src: PC_PDB_2019 0x1419c87a0
//
// Adds the angular-motor atom's schema contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
};

class hkpAngMotorConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& apInfo) const;
};

void hkpAngMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& apInfo) const
{
    apInfo.m_uiMaxSchemaSize += 0x40;
    apInfo.m_uiSchemaSize += 2;
    apInfo.m_uiNumSolverResults += 2;
}
}   // namespace f4m_1419c87a0

// @f4 0x1419c87a0
// hkpBallSocketConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:390
namespace f4m_1419c87b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct hkpBallSocketConstraintAtom
{
    uint8_t unknown000[0x10];
};

void hkpBallSocketConstraintAtom_addToConstraintInfo(const hkpBallSocketConstraintAtom* object, hkpConstraintInfo& infoOut)
{
    infoOut.unknown004 += 0x90;
    infoOut.unknown008 += 3;
    infoOut.unknown00c += 3;
}
}   // namespace f4m_1419c87b0

// @f4 0x1419c87b0
// hkpCogWheelConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:1313
namespace f4m_1419c87c0 {
struct Stats_1419c87c0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpCogWheelConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c87c0* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c87c0

// @f4 0x1419c87c0
// hkpConeLimitConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:852
namespace f4m_1419c87d0 {
struct Stats_1419c87d0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpConeLimitConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c87d0* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c87d0

// @f4 0x1419c87d0
// hkpDeformableAngConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:321
namespace f4m_1419c87e0 {
// src: PC_PDB_2019 0x1419c87e0
// hkpDeformableAngConstraintAtom::addToConstraintInfo
// Adds the size and the solver counts of this constraint atom to the constraint info.

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;      // 0x00
    int m_sizeOfSchemas;        // 0x04
    int m_numSolverResults;     // 0x08
    int m_numSolverElemTemps;   // 0x0c
};

struct hkpDeformableAngConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

void hkpDeformableAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 128;
    infoOut.m_numSolverResults += 3;
    infoOut.m_numSolverElemTemps += 3;
}
}   // namespace f4m_1419c87e0

// @f4 0x1419c87e0
// hkpDeformableLinConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:268
namespace f4m_1419c87f0 {
// The counter block the update touches: three words at +0x04, +0x08 and +0x0c.
struct CounterBlock {
    int m_reserved;   // +0x00
    int m_a;          // +0x04
    int m_b;          // +0x08
    int m_c;          // +0x0c
};

// src: no development-build name is bound to this address
void hkpDeformableLinConstraintAtom_addToConstraintInfo(void* owner, CounterBlock* counters)
{
    counters->m_a += 128;
    counters->m_b += 3;
    counters->m_c += 3;
}
}   // namespace f4m_1419c87f0

// @f4 0x1419c87f0
// hkpLinConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:617
namespace f4m_1419c8800 {
struct Stats_1419c8800
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpLinConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8800* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8800

// @f4 0x1419c8800
// hkpLinFrictionConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:1032
namespace f4m_1419c8810 {
// src: PC_PDB_2019 0x1419c8810

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;     // 0x00
    int m_sizeOfSchemas;       // 0x04
    int m_numSolverResults;    // 0x08
    int m_numSolverElemTemps;  // 0x0c
};

struct hkpLinMotorConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

    unsigned char m_unk000[2];             // 0x00
    bool m_isEnabled;                      // 0x02
    unsigned char m_motorAxis;             // 0x03
    short m_initializedOffset;             // 0x04
    short m_previousTargetPositionOffset;  // 0x06
    float m_targetPosition;                // 0x08
    void* m_motor;                         // 0x10
};

void hkpLinMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 0x40;
    infoOut.m_numSolverResults += 2;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace f4m_1419c8810

// @f4 0x1419c8810
// hkpLinLimitConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:677
namespace f4m_1419c8820 {
struct Stats_1419c8820
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpLinLimitConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8820* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8820

// @f4 0x1419c8820
// hkpLinMotorConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:1201
namespace f4m_1419c8830 {
struct Stats_1419c8830
{
    uint32_t unk00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
};

void hkpLinMotorConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8830* stats)
{
    stats->field04 += 0x50;
    stats->field08 += 2;
    stats->field0c += 2;
}
}   // namespace f4m_1419c8830

// @f4 0x1419c8830
// hkpLinSoftConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:646
namespace f4m_1419c8840 {
struct Stats_1419c8840
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpLinSoftConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8840* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8840

// @f4 0x1419c8840
// hkpPulleyConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:1239
namespace f4m_1419c8850 {
struct Stats_1419c8850
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpPulleyConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8850* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8850

// @f4 0x1419c8850
// hkpRackAndPinionConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:1266
namespace f4m_1419c8860 {
struct Stats_1419c8860
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpRackAndPinionConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8860* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8860

// @f4 0x1419c8860
// hkpRagdollMotorConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:996
namespace f4m_1419c8870 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct hkpRagdollMotorConstraintAtom
{
    uint8_t unknown000[0x4];
};

void hkpRagdollMotorConstraintAtom_addToConstraintInfo(const hkpRagdollMotorConstraintAtom* object, hkpConstraintInfo& info)
{
    info.unknown004 += 0xc0;
    info.unknown008 += 6;
    info.unknown00c += 6;
}
}   // namespace f4m_1419c8870

// @f4 0x1419c8870
// hkpStiffSpringConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:491
namespace f4m_1419c8880 {
struct Stats_1419c8880
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpStiffSpringConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8880* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8880

// @f4 0x1419c8880
// hkpTwistLimitConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:804
namespace f4m_1419c8890 {
struct Stats_1419c8890
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
};

void hkpTwistLimitConstraintAtom_addToConstraintInfo(void* unused, Stats_1419c8890* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace f4m_1419c8890

// @f4 0x1419c8890
// hkpWheelFrictionConstraintAtom::addToConstraintInfo   hkpconstraintatom.h:1137
namespace f4m_1419c88a0 {
struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

class hkpWheelFrictionConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c88a0
void hkpWheelFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const {
    infoOut.m_sizeOfSchemas += 0x70;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace f4m_1419c88a0

// @f4 0x1419c88a0
// hkp2dAngConstraintAtom::next   hkpconstraintatom.h:707
namespace f4m_1419c88b0 {
// src: PC_PDB_2019 0x1419c88b0
struct hkpConstraintAtom;
class hkpAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88b0

// @f4 0x1419c88b0
// hkp3dAngConstraintAtom::next   hkpconstraintatom.h:233
namespace f4m_1419c88c0 {
// src: PC_PDB_2019 0x1419c88c0
struct hkpConstraintAtom;
class hkp3dAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkp3dAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88c0

// @f4 0x1419c88c0
// hkpAngConstraintAtom::next   hkpconstraintatom.h:735
namespace f4m_1419c88d0 {
// src: PC_PDB_2019 0x1419c88d0
struct hkpConstraintAtom;
class hkpAngLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88d0

// @f4 0x1419c88d0
// hkpAngFrictionConstraintAtom::next   hkpconstraintatom.h:897
namespace f4m_1419c88e0 {
// src: PC_PDB_2019 0x1419c88e0
struct hkpConstraintAtom;
class hkpAngFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88e0

// @f4 0x1419c88e0
// hkpAngLimitConstraintAtom::next   hkpconstraintatom.h:772
namespace f4m_1419c88f0 {
// src: PC_PDB_2019 0x1419c88f0
struct hkpConstraintAtom;
class hkpBallSocketConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpBallSocketConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c88f0

// @f4 0x1419c88f0
// hkpAngMotorConstraintAtom::next   hkpconstraintatom.h:940
namespace f4m_1419c8900 {
// src: PC_PDB_2019 0x1419c8900
struct hkpConstraintAtom;
class hkpAngMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28);
}
}   // namespace f4m_1419c8900

// @f4 0x1419c8900
// hkpBallSocketConstraintAtom::next   hkpconstraintatom.h:379
namespace f4m_1419c8910 {
struct Obj_1419c8910
{
    char pad[16];
    char f;
};

void* hkpBallSocketConstraintAtom_next(Obj_1419c8910* p)
{
    return &p->f;
}
}   // namespace f4m_1419c8910

// @f4 0x1419c8910
// hkpCogWheelConstraintAtom::next   hkpconstraintatom.h:1311
namespace f4m_1419c8920 {
// src: PC_PDB_2019 0x1419c8920
struct hkpConstraintAtom;
class hkpCogWheelConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpCogWheelConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8920

// @f4 0x1419c8920
// hkpConeLimitConstraintAtom::next   hkpconstraintatom.h:850
namespace f4m_1419c8930 {
struct Obj_1419c8930
{
    char pad[32];
    char f;
};

void* hkpConeLimitConstraintAtom_next(Obj_1419c8930* p)
{
    return &p->f;
}
}   // namespace f4m_1419c8930

// @f4 0x1419c8930
// hkpDeformableAngConstraintAtom::next   hkpconstraintatom.h:319
namespace f4m_1419c8940 {
// src: PC_PDB_2019 0x1419c8940
struct hkpConstraintAtom;
class hkpDeformableAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpDeformableAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace f4m_1419c8940

// @f4 0x1419c8940
// hkpDeformableLinConstraintAtom::next   hkpconstraintatom.h:266
namespace f4m_1419c8950 {
struct Obj_1419c8950
{
    char pad[96];
    char f;
};

void* hkpDeformableLinConstraintAtom_next(Obj_1419c8950* p)
{
    return &p->f;
}
}   // namespace f4m_1419c8950

// @f4 0x1419c8950
// hkpLinFrictionConstraintAtom::next   hkpconstraintatom.h:1030
namespace f4m_1419c8960 {
// src: PC_PDB_2019 0x1419c8960
struct hkpConstraintAtom;
class hkpLinFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8960

// @f4 0x1419c8960
// hkpLinLimitConstraintAtom::next   hkpconstraintatom.h:675
namespace f4m_1419c8970 {
// src: PC_PDB_2019 0x1419c8970
struct hkpConstraintAtom;
class hkpLinSoftConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinSoftConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8970

// @f4 0x1419c8970
// hkpLinMotorConstraintAtom::next   hkpconstraintatom.h:1199
namespace f4m_1419c8980 {
// src: PC_PDB_2019 0x1419c8980
struct hkpConstraintAtom;
class hkpLinMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x18);
}
}   // namespace f4m_1419c8980

// @f4 0x1419c8980
// hkpLinSoftConstraintAtom::next   hkpconstraintatom.h:644
namespace f4m_1419c8990 {
// src: PC_PDB_2019 0x1419c8990
struct hkpConstraintAtom;
class hkpRackAndPinionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRackAndPinionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8990

// @f4 0x1419c8990
// hkpPulleyConstraintAtom::next   hkpconstraintatom.h:1237
namespace f4m_1419c89a0 {
// src: PC_PDB_2019 0x1419c89a0
struct hkpConstraintAtom;
class hkpPulleyConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpPulleyConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x40);
}
}   // namespace f4m_1419c89a0

// @f4 0x1419c89a0
// hkpRackAndPinionConstraintAtom::next   hkpconstraintatom.h:1264
namespace f4m_1419c89b0 {
// Returns a pointer to the member located at offset 0x10 of the object.
void* hkpRackAndPinionConstraintAtom_next(void* pThis) {
    return static_cast<char*>(pThis) + 0x10;
}
}   // namespace f4m_1419c89b0

// @f4 0x1419c89b0
// hkpRagdollMotorConstraintAtom::next   hkpconstraintatom.h:994
namespace f4m_1419c89c0 {
// src: PC_PDB_2019 0x1419c89c0
struct hkpConstraintAtom;
class hkpRagdollMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRagdollMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace f4m_1419c89c0

// @f4 0x1419c89c0
// hkpSetLocalRotationsConstraintAtom::next   hkpconstraintatom.h:565
namespace f4m_1419c89d0 {
// Object whose data member begins at byte offset 0x70.
struct Container {
    char prefix[0x70];
    int value;
};

// Returns the address of the value member held by the container.
int* hkpSetLocalRotationsConstraintAtom_next(Container* container) {
    return &container->value;
}
}   // namespace f4m_1419c89d0

// @f4 0x1419c89d0
// hkpSetLocalTransformsConstraintAtom::next   hkpconstraintatom.h:517
namespace f4m_1419c89e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* hkpSetLocalTransformsConstraintAtom_next(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace f4m_1419c89e0

// @f4 0x1419c89e0
// hkpSetLocalTranslationsConstraintAtom::next   hkpconstraintatom.h:541
namespace f4m_1419c89f0 {
// hkpSetLocalTranslationsConstraintAtom_next: returns a pointer to the object's data at offset 0x30.
void* hkpSetLocalTranslationsConstraintAtom_next(void* object)
{
    return (char*)object + 0x30;
}
}   // namespace f4m_1419c89f0

// @f4 0x1419c89f0
// hkpSetupStabilizationAtom::next   hkpconstraintatom.h:167
namespace f4m_1419c8a00 {
// src: PC_PDB_2019 0x1419c8a00
struct hkpConstraintAtom;
class hkpSetupStabilizationAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpSetupStabilizationAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_1419c8a00

// @f4 0x1419c8a00
// hkpStiffSpringConstraintAtom::next   hkpconstraintatom.h:489
namespace f4m_1419c8a10 {
// Returns a pointer to the member at offset 0xC of the supplied object.
void* hkpStiffSpringConstraintAtom_next(void* a1) {
    return (char*)a1 + 0xC;
}
}   // namespace f4m_1419c8a10

// @f4 0x1419c8a10
// hkpTwistLimitConstraintAtom::next   hkpconstraintatom.h:802
namespace f4m_1419c8a20 {
// src: PC_PDB_2019 0x1419c8a20
struct hkpConstraintAtom;
class hkpTwistLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpTwistLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace f4m_1419c8a20

// @f4 0x1419c8a20
// hkpWheelFrictionConstraintAtom::next   hkpconstraintatom.h:1135
namespace f4m_1419c8a30 {
// src: PC_PDB_2019 0x1419c8a30
struct hkpConstraintAtom;
class hkpWheelFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpWheelFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x30);
}
}   // namespace f4m_1419c8a30

// @f4 0x1419c8a30
// hkpBallSocketConstraintAtom::numSolverResults   hkpconstraintatom.h:383
namespace f4m_1419c8a40 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkpBallSocketConstraintAtom_numSolverResults()
{
    return 3;
}
}   // namespace f4m_1419c8a40
