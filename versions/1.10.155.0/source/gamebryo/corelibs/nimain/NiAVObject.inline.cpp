// The inline functions and templates of headers that the original's compiler wrote out for NiAVObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiStream;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiUpdateData;

#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiCollisionObject>::NiPointer();
template NiTFlags<unsigned __int64, NiAVObject>::NiTFlags(unsigned __int64 const &);
template NiTFlags<unsigned __int64, NiAVObject> & NiTFlags<unsigned __int64, NiAVObject>::operator=(unsigned __int64 const &);
template struct EmitConversion<NiTFlags<unsigned __int64, NiAVObject>, unsigned __int64>;
template NiCollisionObject * NiPointer<NiCollisionObject>::getPtr() const;

#ifdef BETAVERSION
template NiPointer<NiCollisionObject>::~NiPointer();
template unsigned __int64 const & NiTFlags<unsigned __int64, NiAVObject>::QFlags() const;
#endif
