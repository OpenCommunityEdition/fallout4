#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "Setting.h"

// @f4 0x142c090c0
// `dynamic atexit destructor for 'fLensFlareFalloffRange''
namespace f4m_142c090d0 {
// src: PC_PDB_2019 0x142b4b710: fLensFlareFalloffRange. One definition, two functions: its dynamic initializer 0x142b4b710 and its atexit
// destructor 0x142c090d0.
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
}   // namespace f4m_142c090d0
