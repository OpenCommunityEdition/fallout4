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

// @f4 0x141de0ec0
// cleanupLoadedObjecthkpPointToPathConstraintData   hkppointtopathconstraintdatareflection.cpp:99
namespace f4m_141de0ed0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPointToPathConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0ed0

// @f4 0x141de0ed0
// getVtablehkpPointToPathConstraintData   hkppointtopathconstraintdatareflection.cpp:103
namespace f4m_141de0ee0 {
// src: PC_PDB_2019 0x141de0ee0

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
    hkpPointToPathConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xc8];
};

// src: PC_PDB_2019 0x141de0ee0
const void* getVtablehkpPointToPathConstraintData_f()
{
    hkpPointToPathConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de0ee0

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

// @f4 0x142afa770
// `dynamic initializer for 'hkpPointToPathConstraintData::Members''   hkppointtopathconstraintdatareflection.cpp:65
namespace f4m_142afa780 {
extern uint64_t hkpPointToPathConstraintDataOrientationConstraintTypeEnum;
extern uint64_t DAT_143856b78;

void init_Members()
{
    DAT_143856b78 = hkpPointToPathConstraintDataOrientationConstraintTypeEnum;
}
}   // namespace f4m_142afa780

// @f4 0x142afa780
// `dynamic initializer for 'hkpPointToPathConstraintDataClass''   hkppointtopathconstraintdatareflection.cpp:83
namespace f4m_142afa790 {
extern const char hkpPointToPathConstraintDataEnums[];
extern unsigned char hkpPointToPathConstraintData_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPointToPathConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPointToPathConstraintDataClass()
{
    hkClass_ctor(hkpPointToPathConstraintDataClass_f, "hkpPointToPathConstraintData", hkpConstraintDataClass, 208, 0, 0, hkpPointToPathConstraintDataEnums, 1, hkpPointToPathConstraintData_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142afa790

// @f4 0x142afa7f0
// `dynamic initializer for 'hkpPointToPathConstraintDataTypeInfo''   hkppointtopathconstraintdatareflection.cpp:125
namespace f4m_142afa800 {
extern const void* hkpPointToPathConstraintDataTypeInfo_f;
extern const void* DAT_146566238;
extern void (*DAT_146566240)();
extern void (*DAT_146566248)();
extern void* DAT_146566250;
extern unsigned __int64 DAT_146566258;
extern char DAT_142e4bd60[];
extern char DAT_142e4bd80[];
void* getVtablehkpPointToPathConstraintData_f();
void finishLoadedObjecthkpPointToPathConstraintData_f();
void cleanupLoadedObjecthkpPointToPathConstraintData_f();

void init_hkpPointToPathConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpPointToPathConstraintData_f();
	hkpPointToPathConstraintDataTypeInfo_f = DAT_142e4bd60;
	DAT_146566238 = DAT_142e4bd80;
	DAT_146566240 = finishLoadedObjecthkpPointToPathConstraintData_f;
	DAT_146566248 = cleanupLoadedObjecthkpPointToPathConstraintData_f;
	DAT_146566250 = pResult;
	DAT_146566258 = 0xd0;
}
}   // namespace f4m_142afa800
