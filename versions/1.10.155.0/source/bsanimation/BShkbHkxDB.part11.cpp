#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a5bf0
// BShkbGlobalTransitionData::~BShkbGlobalTransitionData   bshkbhkxdb.cpp:74
namespace f4m_1414a5c00 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142db9790;
extern "C" void hkbBehaviorGraph_GlobalTransitionData_dtor(Obj*);
void BShkbGlobalTransitionData_dtor(Obj* self) { self->m_value = &DAT_142db9790; hkbBehaviorGraph_GlobalTransitionData_dtor(self); }
}   // namespace f4m_1414a5c00

// @f4 0x1414a5c10
// BSAnimationDBData::~BSAnimationDBData   bshkbhkxdb.cpp:77
namespace f4m_1414a5c20 {
// The destructor of BSAnimationDBData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};

BSAnimationDBData::~BSAnimationDBData()
{
}
}   // namespace f4m_1414a5c20

// @f4 0x1414a5c30
// BShkbHkxDBUtils::QHKXExtension   bshkbhkxdb.cpp:81
namespace f4m_1414a5c40 {
extern char HkxExtensionSC;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QHKXExtension() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QHKXExtension() const
{
    return &HkxExtensionSC;
}
}   // namespace f4m_1414a5c40

// @f4 0x1414a5c40
// BShkbHkxDBUtils::QHKTExtension   bshkbhkxdb.cpp:83
namespace f4m_1414a5c50 {
extern char HktExtensionSC;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QHKTExtension() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QHKTExtension() const
{
    return &HktExtensionSC;
}
}   // namespace f4m_1414a5c50

// @f4 0x1414a5c50
// BShkbHkxDBUtils::QTXTExtension   bshkbhkxdb.cpp:85
namespace f4m_1414a5c60 {
extern char TxtExtensionSC;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QTXTExtension() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QTXTExtension() const
{
    return &TxtExtensionSC;
}
}   // namespace f4m_1414a5c60

// @f4 0x1414a5c60
// BShkbHkxDBUtils::QhkxDBDataName   bshkbhkxdb.cpp:88
namespace f4m_1414a5c70 {
extern char hkxDBDataName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QhkxDBDataName() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QhkxDBDataName() const
{
    return &hkxDBDataName;
}
}   // namespace f4m_1414a5c70

// @f4 0x1414a5c70
// BShkbHkxDBUtils::QProjecthkxDBDataName   bshkbhkxdb.cpp:90
namespace f4m_1414a5c80 {
extern char ProjecthkxDBDataName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QProjecthkxDBDataName() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QProjecthkxDBDataName() const
{
    return &ProjecthkxDBDataName;
}
}   // namespace f4m_1414a5c80

// @f4 0x1414a5c80
// BShkbHkxDBUtils::IsHkxDerivativeDBData   bshkbhkxdb.cpp:95
namespace f4m_1414a5c90 {
// The table's second slot resolves the stored value.  src: reasoned name
struct ResolverVTable {
    void* unknown00;
    void* (*Resolve)(void* self);  // 0x08
};

// The object that resolves a value.  src: reasoned name
struct Resolver {
    ResolverVTable* vtable;  // 0x00
};

// The first accepted value.  src: reasoned name
extern "C" void* hkxDBDataName;

// The second accepted value.  src: reasoned name
extern "C" void* ProjecthkxDBDataName;

// Tells whether the resolved value is one of the two accepted ones.
// src: reasoned name
bool Resolver_IsAccepted(Resolver* self)
{
    void* value = self->vtable->Resolve(self);
    return *(void**)value == hkxDBDataName
        || *(void**)value == ProjecthkxDBDataName;
}
}   // namespace f4m_1414a5c90

// @f4 0x1414a5d50
// BShkbHkxDB::hkxDBData::QProjectData   bshkbhkxdb.cpp:274
namespace f4m_1414a5d60 {
namespace BShkbHkxDB {

// src: PC_PDB_2019 (BShkbHkxDB::ProjectDBData), 408 bytes
class ProjectDBData {
public:
    uint8_t m_data[408];
};

// src: PC_PDB_2019 (BShkbHkxDB::hkxDBData), 48 bytes
class hkxDBData {
public:
    virtual ProjectDBData* QProjectData();
};

// No project data is loaded at this point.
// src: PC_PDB_2019 0x1414a5d60
ProjectDBData* hkxDBData::QProjectData()
{
    return NULL;
}

}
}   // namespace f4m_1414a5d60

// @f4 0x1414a5d60
// BShkbHkxDB::hkxDBData::Load   bshkbhkxdb.cpp:249
namespace f4m_1414a5d70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10();
    uint8_t pad8[0x20];
    void* m28; // +0x28
};


void BShkbHkxDB_hkxDBData_Load(Object* apArg1)
{
    apArg1->m28 = apArg1->vf10();
}
}   // namespace f4m_1414a5d70

// @f4 0x1414a5e60
// BShkbHkxDB::hkxDBData::GetDBDataTypeImpl   bshkbhkxdb.cpp:267
namespace f4m_1414a5e70 {
extern unsigned char hkxDBDataName[];

void* BShkbHkxDB_hkxDBData_GetDBDataTypeImpl()
{
    return hkxDBDataName;
}
}   // namespace f4m_1414a5e70
