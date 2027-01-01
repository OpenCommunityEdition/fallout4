#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425dad30
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)><<lambda_b868380e375d6a4b1a942c   functional:673
namespace f4m_1425dad40 {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143049698[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143049698;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct_1425dad40(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425dad40

// @f4 0x1425dae00
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform:   functional:673
namespace f4m_1425dae10 {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_1430496d8[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_1430496d8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct_1425dae10(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425dae10
