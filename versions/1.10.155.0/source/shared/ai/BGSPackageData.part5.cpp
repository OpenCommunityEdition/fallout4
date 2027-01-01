#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include "TESForm.h"

// @f4 0x1406adb00
// IPackageData::InitLoadGame   ipackagedata.h:74
namespace f4m_1406adb10 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_InitLoadGame()
{
}
}   // namespace f4m_1406adb10

// @f4 0x1406adf80
// IPackageData::LoadGame   ipackagedata.h:73
namespace f4m_1406adf90 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_LoadGame()
{
}
}   // namespace f4m_1406adf90

// @f4 0x1406adfb0
// IPackageData::QIsCurrLoc   ipackagedata.h:88
namespace f4m_1406adfc0 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Always answers false for this class.
bool IPackageData::IPackageData_QIsCurrLoc()
{
    return false;
}
}   // namespace f4m_1406adfc0

// @f4 0x1406ae100
// IPackageData::RemapInterruptData   ipackagedata.h:63
namespace f4m_1406ae110 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_RemapInterruptData()
{
}
}   // namespace f4m_1406ae110

// @f4 0x1406ae110
// IPackageData::SaveGame   ipackagedata.h:72
namespace f4m_1406ae120 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::IPackageData_SaveGame()
{
}
}   // namespace f4m_1406ae120
