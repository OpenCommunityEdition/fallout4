#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x142aee360
namespace f4m_142aee360 {
void FUN_142bfde70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aee360()
{
    FUN_142936bcc(FUN_142bfde70);
}
}   // namespace f4m_142aee360

// 1.10.163: 0x142aee370
namespace f4m_142aee370 {
void FUN_142bfdea0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aee370()
{
    FUN_142936bcc(FUN_142bfdea0);
}
}   // namespace f4m_142aee370

// 1.10.163: 0x142aee380
namespace f4m_142aee380 {
void DAT_142bfdf00();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aee380()
{
    return FUN_142936bcc(DAT_142bfdf00);
}
}   // namespace f4m_142aee380

// 1.10.163: 0x142aee390
namespace f4m_142aee390 {
void DAT_142bfdf10();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aee390()
{
    return FUN_142936bcc(DAT_142bfdf10);
}
}   // namespace f4m_142aee390

// 1.10.163: 0x142aee3a0
namespace f4m_142aee3a0 {
void DAT_142bfdf20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aee3a0()
{
    return FUN_142936bcc(DAT_142bfdf20);
}
}   // namespace f4m_142aee3a0

// 1.10.163: 0x142aee3d0
namespace f4m_142aee3d0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e94;

// Derives one global setting from another at startup.
void FUN_142aee3d0()
{
    DAT_145c05e94 = DAT_145c05ecc * 10.0f;
}
}   // namespace f4m_142aee3d0

// 1.10.163: 0x142aee3f0
namespace f4m_142aee3f0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e7c;

// Derives one global setting from another at startup.
void FUN_142aee3f0()
{
    DAT_145c05e7c = DAT_145c05ecc * 120.0f;
}
}   // namespace f4m_142aee3f0

// 1.10.163: 0x142aee410
namespace f4m_142aee410 {
extern float DAT_145c05ecc;
extern float DAT_145c05ea8;

// Derives one global setting from another at startup.
void FUN_142aee410()
{
    DAT_145c05ea8 = DAT_145c05ecc * 135.0f;
}
}   // namespace f4m_142aee410

// 1.10.163: 0x142aee430
namespace f4m_142aee430 {
extern float DAT_145c05ecc;
extern float DAT_145c05eac;

// Derives one global setting from another at startup.
void FUN_142aee430()
{
    DAT_145c05eac = DAT_145c05ecc * 150.0f;
}
}   // namespace f4m_142aee430

// 1.10.163: 0x142aee450
namespace f4m_142aee450 {
extern float DAT_145c05ecc;
extern float DAT_145c05e88;

// Derives one global setting from another at startup.
void FUN_142aee450()
{
    DAT_145c05e88 = DAT_145c05ecc * 15.0f;
}
}   // namespace f4m_142aee450

// 1.10.163: 0x142aee470
namespace f4m_142aee470 {
extern float DAT_145c05ecc;
extern float DAT_145c05e8c;

// Derives one global setting from another at startup.
void FUN_142aee470()
{
    DAT_145c05e8c = DAT_145c05ecc * 180.0f;
}
}   // namespace f4m_142aee470

// 1.10.163: 0x142aee490
namespace f4m_142aee490 {
extern float DAT_143847040;
extern float DAT_145c05ecc;

void FUN_142aee490()
{
    DAT_145c05ecc = DAT_143847040;
}
}   // namespace f4m_142aee490

// 1.10.163: 0x142aee4b0
namespace f4m_142aee4b0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e90;

// Derives one global setting from another at startup.
void FUN_142aee4b0()
{
    DAT_145c05e90 = DAT_145c05ecc * 270.0f;
}
}   // namespace f4m_142aee4b0

// 1.10.163: 0x142aee4d0
namespace f4m_142aee4d0 {
extern float DAT_145c05ecc;
extern float DAT_145c05e74;

// Derives one global setting from another at startup.
void FUN_142aee4d0()
{
    DAT_145c05e74 = DAT_145c05ecc * 30.0f;
}
}   // namespace f4m_142aee4d0

// 1.10.163: 0x142aee4f0
namespace f4m_142aee4f0 {
extern float DAT_145c05ecc;
extern float DAT_145c05ea0;

// Derives one global setting from another at startup.
void FUN_142aee4f0()
{
    DAT_145c05ea0 = DAT_145c05ecc * 360.0f;
}
}   // namespace f4m_142aee4f0

// 1.10.163: 0x142aee510
namespace f4m_142aee510 {
extern float DAT_145c05ecc;
extern float DAT_145c05e80;

// Derives one global setting from another at startup.
void FUN_142aee510()
{
    DAT_145c05e80 = DAT_145c05ecc * 45.0f;
}
}   // namespace f4m_142aee510

// 1.10.163: 0x142aee530
namespace f4m_142aee530 {
extern float DAT_145c05ecc;
extern float DAT_145c05e78;

// Derives one global setting from another at startup.
void FUN_142aee530()
{
    DAT_145c05e78 = DAT_145c05ecc * 5.0f;
}
}   // namespace f4m_142aee530

// 1.10.163: 0x142aee550
namespace f4m_142aee550 {
extern float DAT_145c05ecc;
extern float DAT_145c05e84;

// Derives one global setting from another at startup.
void FUN_142aee550()
{
    DAT_145c05e84 = DAT_145c05ecc * 60.0f;
}
}   // namespace f4m_142aee550

// 1.10.163: 0x142aee570
namespace f4m_142aee570 {
extern float DAT_145c05ecc;
extern float DAT_145c05ea4;

// Derives one global setting from another at startup.
void FUN_142aee570()
{
    DAT_145c05ea4 = DAT_145c05ecc * 75.0f;
}
}   // namespace f4m_142aee570

// 1.10.163: 0x142aee590
namespace f4m_142aee590 {
extern float DAT_145c05ecc;
extern float DAT_145c05e98;

// Derives one global setting from another at startup.
void FUN_142aee590()
{
    DAT_145c05e98 = DAT_145c05ecc * 90.0f;
}
}   // namespace f4m_142aee590
