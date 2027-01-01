#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07090
// finishLoadedObjecthclBufferLayoutBufferElement   hclbufferlayoutreflection.cpp:100
namespace f4m_141e070a0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayoutBufferElement_f() {
}
}   // namespace f4m_141e070a0

// @f4 0x141e070a0
// cleanupLoadedObjecthclBufferLayoutBufferElement   hclbufferlayoutreflection.cpp:106
namespace f4m_141e070b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayoutBufferElement_f() {
}
}   // namespace f4m_141e070b0

// @f4 0x141e070b0
// finishLoadedObjecthclBufferLayoutSlot   hclbufferlayoutreflection.cpp:152
namespace f4m_141e070c0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayoutSlot_f() {
}
}   // namespace f4m_141e070c0

// @f4 0x141e070c0
// cleanupLoadedObjecthclBufferLayoutSlot   hclbufferlayoutreflection.cpp:158
namespace f4m_141e070d0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayoutSlot_f() {
}
}   // namespace f4m_141e070d0

// @f4 0x141e070d0
// finishLoadedObjecthclBufferLayout   hclbufferlayoutreflection.cpp:207
namespace f4m_141e070e0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayout_f() {
}
}   // namespace f4m_141e070e0

// @f4 0x141e070e0
// cleanupLoadedObjecthclBufferLayout   hclbufferlayoutreflection.cpp:213
namespace f4m_141e070f0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayout_f() {
}
}   // namespace f4m_141e070f0

// @f4 0x141e070f0
// hclBufferLayout::BufferElement::BufferElement   hclbufferlayout.h:65
namespace f4m_141e07100 {
struct Obj_141e07100
{
    void* hclBufferLayout_BufferElement_ctor();
};

void* Obj_141e07100::hclBufferLayout_BufferElement_ctor()
{
    return this;
}
}   // namespace f4m_141e07100

// @f4 0x141e07100
// hclBufferLayout::Slot::Slot   hclbufferlayout.h:81
namespace f4m_141e07110 {
// src: PC_PDB_2019 0x141e07110
class hkFinishLoadedObjectFlag { public: int m_finishing; };
namespace hclBufferLayout {
class Slot {
public:
    Slot(class hkFinishLoadedObjectFlag);
};
}

hclBufferLayout::Slot::Slot(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141e07110

// @f4 0x141e07110
// hclBufferLayout::BufferElement::operator new   hclbufferlayout.h:49
namespace f4m_141e07120 {
// src: PC_PDB_2019 0x141e07120
class hclBufferLayout {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBufferLayout::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07120

// @f4 0x141e07120
// hclBufferLayout::Slot::operator new   hclbufferlayout.h:71
namespace f4m_141e07130 {
// src: PC_PDB_2019 0x141e07130
namespace hclBufferLayout {
class Slot {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hclBufferLayout::Slot::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07130

// @f4 0x141e07130
// hclBufferLayout::operator new   hclbufferlayout.h:18
namespace f4m_141e07140 {
void* hclBufferLayout_op_new(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e07140

// @f4 0x142b11980
// `dynamic initializer for 'hclBufferLayoutBufferElementClass''   hclbufferlayoutreflection.cpp:90
namespace f4m_142b11990 {
extern unsigned char hclBufferLayout_BufferElementClass_Members_f[];
extern unsigned char hclBufferLayoutBufferElementClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutBufferElementClass()
{
    hkClass_ctor(hclBufferLayoutBufferElementClass_f, "hclBufferLayoutBufferElement", 0, 4, 0, 0, 0, 0, hclBufferLayout_BufferElementClass_Members_f, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b11990

// @f4 0x142b119e0
// `dynamic initializer for 'hclBufferLayoutClass''   hclbufferlayoutreflection.cpp:197
namespace f4m_142b119f0 {
extern unsigned char hclBufferLayoutEnums[];
extern unsigned char hclBufferLayoutClass_Members_f[];
extern unsigned char hclBufferLayoutClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutClass()
{
    hkClass_ctor(hclBufferLayoutClass_f, "hclBufferLayout", 0, 26, 0, 0, hclBufferLayoutEnums, 2, hclBufferLayoutClass_Members_f, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b119f0

// @f4 0x142b11a50
// `dynamic initializer for 'hclBufferLayoutClass_Members''   hclbufferlayoutreflection.cpp:180
namespace f4m_142b11a60 {
extern uint64_t hclBufferLayoutTriangleFormatEnum;
extern uint64_t DAT_143861fe8;

void init_hclBufferLayoutClass_Members()
{
    DAT_143861fe8 = hclBufferLayoutTriangleFormatEnum;
}
}   // namespace f4m_142b11a60

// @f4 0x142b11a60
// `dynamic initializer for 'hclBufferLayoutSlotClass''   hclbufferlayoutreflection.cpp:142
namespace f4m_142b11a70 {
extern unsigned char hclBufferLayout_SlotClass_Members_f[];
extern unsigned char hclBufferLayoutSlotClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutSlotClass()
{
    hkClass_ctor(hclBufferLayoutSlotClass_f, "hclBufferLayoutSlot", 0, 2, 0, 0, 0, 0, hclBufferLayout_SlotClass_Members_f, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11a70

// @f4 0x142b11ac0
// `dynamic initializer for 'hclBufferLayout_BufferElementClass_Members''   hclbufferlayoutreflection.cpp:71
namespace f4m_142b11ad0 {
extern uint64_t hclRuntimeConversionInfoVectorConversionEnum;
extern uint64_t DAT_143861e20;

void init_hclBufferLayout_BufferElementClass_Members()
{
    DAT_143861e20 = hclRuntimeConversionInfoVectorConversionEnum;
}
}   // namespace f4m_142b11ad0

// @f4 0x142b11ad0
// `dynamic initializer for 'hclBufferLayout_SlotClass_Members''   hclbufferlayoutreflection.cpp:125
namespace f4m_142b11ae0 {
extern uint64_t hclBufferLayoutSlotFlagsEnum;
extern uint64_t DAT_143861ef0;

void init_hclBufferLayout_SlotClass_Members()
{
    DAT_143861ef0 = hclBufferLayoutSlotFlagsEnum;
}
}   // namespace f4m_142b11ae0
