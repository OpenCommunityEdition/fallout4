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

template NiPointer<NiCollisionObject>::NiPointer<NiCollisionObject>();
template NiTFlags<unsigned __int64, NiAVObject>::NiTFlags(unsigned __int64 const &);
template NiTFlags<unsigned __int64, NiAVObject> & NiTFlags<unsigned __int64, NiAVObject>::operator=(unsigned __int64 const &);
template NiTFlags<unsigned __int64, NiAVObject>::operator unsigned __int64() const;
template NiCollisionObject * NiPointer<NiCollisionObject>::getPtr() const;

#ifdef BETAVERSION
template NiPointer<NiCollisionObject>::~NiPointer<NiCollisionObject>();
template unsigned __int64 const & NiTFlags<unsigned __int64, NiAVObject>::QFlags() const;
#endif
