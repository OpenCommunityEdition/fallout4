#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3c300
// `dynamic initializer for 'fPathingFaceTargetLenToSourcePadScaleSC''   bspathingfacetarget.cpp:23
namespace f4m_142b3c310 {
// src: PC_PDB_2019 0x142b3c310: fPathingFaceTargetLenToSourcePadScaleSC. One definition, two functions: its dynamic initializer 0x142b3c310 and its atexit
// destructor 0x142c03120.
SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);
}   // namespace f4m_142b3c310

// @f4 0x142c03110
// `dynamic atexit destructor for 'fPathingFaceTargetLenToSourcePadScaleSC''
namespace f4m_142c03120 {
// src: PC_PDB_2019 0x142b3c310: fPathingFaceTargetLenToSourcePadScaleSC. One definition, two functions: its dynamic initializer 0x142b3c310 and its atexit
// destructor 0x142c03120.
SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);
}   // namespace f4m_142c03120
