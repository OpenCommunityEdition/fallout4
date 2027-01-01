#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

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

// @f4 0x1414a5e60
// BShkbHkxDB::hkxDBData::GetDBDataTypeImpl   bshkbhkxdb.cpp:267
namespace f4m_1414a5e70 {
extern unsigned char hkxDBDataName[];

void* BShkbHkxDB_hkxDBData_GetDBDataTypeImpl()
{
    return hkxDBDataName;
}
}   // namespace f4m_1414a5e70
