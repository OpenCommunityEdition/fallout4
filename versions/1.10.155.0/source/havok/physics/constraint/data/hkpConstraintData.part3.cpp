#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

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
