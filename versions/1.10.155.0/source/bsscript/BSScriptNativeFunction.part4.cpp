#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14270d410
// BSScript::NF_util::NativeFunctionBase::GetSourceFilename   bsscriptnativefunction.cpp:108
namespace f4m_14270d420 {
class BSFixedString;

extern BSFixedString sNativeFilenameC_f;

// A native Papyrus function.  src: modding community (F4SE NativeFunctionBase)
class NativeFunctionBase {
public:
    BSFixedString* GetSourceFile();
};

// The script file a native function belongs to: one shared name for all of them.  src: modding community (F4SE 0.6.23)
BSFixedString* NativeFunctionBase::GetSourceFile()
{
    return &sNativeFilenameC_f;
}
}   // namespace f4m_14270d420
