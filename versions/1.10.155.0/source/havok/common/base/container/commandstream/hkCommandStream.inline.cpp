// The inline functions and templates of headers that the original's compiler wrote out for hkCommandStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBlockStreamCommandWriter;

#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkBlockStream<hkCommand>::Writer::~Writer();
template struct EmitConversion<hkEnum<hkCommand::PrimaryType, unsigned char>, hkCommand::PrimaryType>;
template hkSecondaryCommandDispatcher * hkRefPtr<hkSecondaryCommandDispatcher>::operator->() const;
template hkCommand * hkBlockStream<hkCommand>::Writer::reserve(int);
