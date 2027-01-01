#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <utility>

// @f4 0x1413d3a90
// `GameScript::BindListFormToScript'::`6'::mem_FormList_Revert::FormList_Revert   bgslistformbindings.cpp:66
namespace f4m_1413d3aa0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSListForm_RemoveAllScriptAddedForms(void*, void*, void*);

void f_6_mem_FormList_Revert_FormList_Revert(void* apArg1, void* apArg2, void* apArg3)
{
    BGSListForm_RemoveAllScriptAddedForms(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413d3aa0
