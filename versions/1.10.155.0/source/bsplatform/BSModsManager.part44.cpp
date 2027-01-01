// @f4 0x14258f260
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>   functional:661
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x14258f270
//
// std::function<Sig>::function(function&&) for a callback that receives a name string:
// the wrapper hands the source's state to _Func_class<...>::_Resetm, which moves the
// stored callable or steals its pointer.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};
}

template std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)>&&);
