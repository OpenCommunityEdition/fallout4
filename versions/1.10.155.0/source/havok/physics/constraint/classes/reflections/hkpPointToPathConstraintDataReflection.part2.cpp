#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0e70
// finishLoadedObjecthkpPointToPathConstraintData   hkppointtopathconstraintdatareflection.cpp:93
namespace f4m_141de0e80 {
struct ConstructedObject;

extern void* DAT_142dd7018[];

struct ConstraintPart_141de0e80
{
    uint64_t unk00;    
    uint64_t unk08;    
    void* target;      
};

struct ConstraintData_141de0e80
{
    void** vtable;                        
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    ConstraintPart_141de0e80 part;        
};
void hkpConstraintData_ctor(ConstructedObject*);
void hkpBridgeConstraintAtom_init(ConstraintPart_141de0e80* part, void* target);

void finishLoadedObjecthkpPointToPathConstraintData_f(ConstraintData_141de0e80* constraint, uint32_t flag)
{
    if (constraint == 0)
        return;
    hkpConstraintData_ctor((ConstructedObject*)constraint);
    constraint->vtable = DAT_142dd7018;
    ConstraintPart_141de0e80* part = &constraint->part;
    if (flag != 0)
        hkpBridgeConstraintAtom_init(part, part->target);
}
}   // namespace f4m_141de0e80

// @f4 0x141de0f10
// hkpBridgeAtoms::hkpBridgeAtoms   hkpbridgeconstraintatom.h:76
namespace f4m_141de0f20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkpBridgeConstraintAtom_init(Object*, void*);

void* hkpBridgeAtoms_ctor(Object* apArg1, int apArg2)
{
    if (apArg2 != 0)
    {
        hkpBridgeConstraintAtom_init(apArg1, apArg1->m10);
    }
    return apArg1;
}
}   // namespace f4m_141de0f20

// @f4 0x141de0f30
// hkpBridgeConstraintAtom::hkpBridgeConstraintAtom   hkpbridgeconstraintatom.h:34
namespace f4m_141de0f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkpBridgeConstraintAtom_init(Object*, void*);

void* hkpBridgeConstraintAtom_ctor(Object* apArg1, int apArg2)
{
    if (apArg2 != 0)
    {
        hkpBridgeConstraintAtom_init(apArg1, apArg1->m10);
    }
    return apArg1;
}
}   // namespace f4m_141de0f40

// @f4 0x141de0f50
// hkpPointToPathConstraintData::hkpPointToPathConstraintData   hkppointtopathconstraintdata.h:66
namespace f4m_141de0f60 {
class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class hkpConstraintData
{
public:
	hkpConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();
	uint8_t unk08[0x18];
};

class hkpBridgeConstraintAtom
{
public:
	void init(hkpConstraintData* constraintData);

	uint8_t unk00[0x10];
	hkpConstraintData* m_constraintData;  // 10
};

class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
	hkpPointToPathConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();

	struct Atoms
	{
		hkpBridgeConstraintAtom m_bridgeAtom;  // 00
	};

	Atoms m_atoms;  // 20
};

// src: PC_PDB_2019 0x141de0f60
hkpPointToPathConstraintData::hkpPointToPathConstraintData(hkFinishLoadedObjectFlag f) : hkpConstraintData(f)
{
	hkpBridgeConstraintAtom& bridge = m_atoms.m_bridgeAtom;
	if (f.m_finishing)
		bridge.init(bridge.m_constraintData);
}
}   // namespace f4m_141de0f60
