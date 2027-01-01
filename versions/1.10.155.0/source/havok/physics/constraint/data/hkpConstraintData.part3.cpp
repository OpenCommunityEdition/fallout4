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
