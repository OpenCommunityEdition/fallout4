#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"


// 1.10.163: 0x14053c030
namespace f4m_14053c030 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053c030(Arg* b, Arg* c, Arg* d);
};

void FUN_140546e70(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053c030(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546e70(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053c030

// 1.10.163: 0x14053c1d0
namespace f4m_14053c1d0 {
void FUN_14053d720(void* apThis);

void* FUN_14053c1d0(void* apThis)
{
	FUN_14053d720(apThis);
	return apThis;
}
}   // namespace f4m_14053c1d0

// 1.10.163: 0x14053c230
namespace f4m_14053c230 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053c230(Arg* b, Arg* c, Arg* d);
};

void FUN_140546fe0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053c230(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546fe0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053c230
