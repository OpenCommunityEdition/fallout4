#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x14053b900
namespace f4m_14053b900 {
void FUN_14053d3c0(void* apThis);

void* FUN_14053b900(void* apThis)
{
	FUN_14053d3c0(apThis);
	return apThis;
}
}   // namespace f4m_14053b900

// 1.10.163: 0x14053b960
namespace f4m_14053b960 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053b960(Arg* b, Arg* c, Arg* d);
};

void FUN_1405469c0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053b960(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1405469c0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053b960

// 1.10.163: 0x14053baa0
namespace f4m_14053baa0 {
void FUN_14053d470(void* apThis);

void* FUN_14053baa0(void* apThis)
{
	FUN_14053d470(apThis);
	return apThis;
}
}   // namespace f4m_14053baa0

// 1.10.163: 0x14053bb00
namespace f4m_14053bb00 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053bb00(Arg* b, Arg* c, Arg* d);
};

void FUN_140546af0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053bb00(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546af0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053bb00

// 1.10.163: 0x14053be20
namespace f4m_14053be20 {
void FUN_14053d520(void* apThis);

void* FUN_14053be20(void* apThis)
{
	FUN_14053d520(apThis);
	return apThis;
}
}   // namespace f4m_14053be20

// 1.10.163: 0x14053be80
namespace f4m_14053be80 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053be80(Arg* b, Arg* c, Arg* d);
};

void FUN_140546d10(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053be80(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546d10(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053be80

// 1.10.163: 0x14053bee0
namespace f4m_14053bee0 {
extern "C" {
    extern uint64_t DAT_1438cc980;
    extern int DAT_1438cce00;
    extern const void* const DAT_142ca2308[];
    __declspec(dllimport, noreturn) void FUN_142c17848();
    void FUN_141b0f450(uint64_t* heap, int* state);
    void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
}

struct SourcePair_14053bee0
{
    uint64_t first;      
    uint64_t second;     
};

struct FuncImpl_14053bee0
{
    const void* const* vtable;   
    uint64_t unk08;              
    uint64_t unk10;              
};

struct CallableHolder_14053bee0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    FuncImpl_14053bee0* callable;     
};

CallableHolder_14053bee0* FUN_14053bee0(CallableHolder_14053bee0* holder, const SourcePair_14053bee0* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl_14053bee0* impl = (FuncImpl_14053bee0*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (!impl)
        FUN_142c17848();

    impl->vtable = DAT_142ca2308;
    impl->unk08 = source->first;
    impl->unk10 = source->second;
    holder->callable = impl;

    return holder;
}
}   // namespace f4m_14053bee0

// 1.10.163: 0x14053bfd0
namespace f4m_14053bfd0 {
void FUN_14053d5d0(void* apThis);

void* FUN_14053bfd0(void* apThis)
{
	FUN_14053d5d0(apThis);
	return apThis;
}
}   // namespace f4m_14053bfd0
