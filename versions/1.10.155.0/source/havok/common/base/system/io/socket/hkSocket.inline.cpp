// The inline functions and templates of headers that the original's compiler wrote out for hkSocket.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBsdSocket;
class __declspec(dllexport) hkSocket;

#include <new>
#include "havok/common/base/system/io/platform/bsd/hkbsdsocket.h"
#include "havok/common/base/system/io/socket/hksocket.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkSocket::WriterAdapter(); }
#pragma inline_depth()
