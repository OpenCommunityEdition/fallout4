#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <functional>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1426f2340
// std::_Func_class<bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_1426f2350 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1426f2350
