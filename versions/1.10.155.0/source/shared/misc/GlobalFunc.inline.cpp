// The inline functions and templates of headers that the original's compiler wrote out for GlobalFunc.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) NiFrustumPlanes;
class __declspec(dllexport) NiProperty;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) NiPlane;
class __declspec(dllexport) NiMultiTargetTransformController;
class __declspec(dllexport) NiBlendInterpolator;
class __declspec(dllexport) NiTextKeyExtraData;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) NiBound;
class __declspec(dllexport) NiTextKey;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) BSXFlags;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSSystemFile;
class __declspec(dllexport) NiParticleSystem;
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) BSEffectShaderData;
class __declspec(dllexport) NiTimeController;
#ifdef BETAVERSION
class __declspec(dllexport) TextureCollectorFunctor;
#endif

#include <deque>
#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include <xutility>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/unicode.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsxflags.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bseffectshaderdata.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bssystemfile.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/gamebryoenums.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/globalfunc.local.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template std::allocator<Json::Value **>::allocator(std::allocator<Json::Value *> const &);
template std::_Wrap_alloc<std::allocator<Json::Value **>>::_Wrap_alloc(std::_Wrap_alloc<std::allocator<Json::Value *>> const &);
template std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo *>>::_Wrap_alloc(std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>> const &);
template std::allocator<Json::Reader::ErrorInfo *>::allocator(std::allocator<Json::Reader::ErrorInfo> const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<CullChildMarkersFunctor>(NiAVObject *, CullChildMarkersFunctor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<EditorMarkerRemover>(NiAVObject *, EditorMarkerRemover &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSVisit::BSVisitControl (BSGeometry *)>(NiAVObject *, BSVisit::BSVisitControl (&)(BSGeometry *));
template char * std::addressof<char>(char &);
template void std::_Wrap_alloc<std::allocator<char>>::destroy<char *>(char **);
template void std::allocator<char>::destroy<char *>(char **);
template void std::allocator_traits<std::allocator<char>>::destroy<char *>(std::allocator<char> &, char **);
template void std::_Wrap_alloc<std::allocator<Json::Value *>>::destroy<Json::Value **>(Json::Value ***);
template void std::allocator<Json::Value *>::destroy<Json::Value **>(Json::Value ***);
template void std::allocator_traits<std::allocator<Json::Value *>>::destroy<Json::Value **>(std::allocator<Json::Value *> &, Json::Value ***);
template void std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>::destroy<Json::Reader::ErrorInfo *>(Json::Reader::ErrorInfo **);
template void std::allocator<Json::Reader::ErrorInfo>::destroy<Json::Reader::ErrorInfo *>(Json::Reader::ErrorInfo **);
template void std::allocator_traits<std::allocator<Json::Reader::ErrorInfo>>::destroy<Json::Reader::ErrorInfo *>(std::allocator<Json::Reader::ErrorInfo> &, Json::Reader::ErrorInfo **);
template void std::_Wrap_alloc<std::allocator<Json::Value *>>::destroy<Json::Value *>(Json::Value **);
template void std::allocator<Json::Value *>::destroy<Json::Value *>(Json::Value **);
template void std::allocator_traits<std::allocator<Json::Value *>>::destroy<Json::Value *>(std::allocator<Json::Value *> &, Json::Value **);
template void std::_Wrap_alloc<std::allocator<std::_Container_proxy>>::destroy<std::_Container_proxy>(std::_Container_proxy *);
template void std::allocator<std::_Container_proxy>::destroy<std::_Container_proxy>(std::_Container_proxy *);
template void std::allocator_traits<std::allocator<std::_Container_proxy>>::destroy<std::_Container_proxy>(std::allocator<std::_Container_proxy> &, std::_Container_proxy *);
template void std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>::destroy<Json::Reader::ErrorInfo>(Json::Reader::ErrorInfo *);
template void std::allocator<Json::Reader::ErrorInfo>::destroy<Json::Reader::ErrorInfo>(Json::Reader::ErrorInfo *);
template void std::allocator_traits<std::allocator<Json::Reader::ErrorInfo>>::destroy<Json::Reader::ErrorInfo>(std::allocator<Json::Reader::ErrorInfo> &, Json::Reader::ErrorInfo *);
template NiPointer<NiAVObjectPalette>::NiPointer(NiAVObjectPalette *);
template NiTFlags<unsigned short, NiProperty>::NiTFlags();
template std::_Wrap_alloc<std::allocator<char>>::_Wrap_alloc();
template std::_Wrap_alloc<std::allocator<Json::Value *>>::_Wrap_alloc();
template std::_Wrap_alloc<std::allocator<std::_Container_proxy>>::_Wrap_alloc();
template std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>::_Wrap_alloc();
template std::allocator<char>::allocator();
template std::allocator<Json::Value *>::allocator();
template std::allocator<std::_Container_proxy>::allocator();
template std::allocator<Json::Reader::ErrorInfo>::allocator();
template NiPointer<NiAVObjectPalette>::~NiPointer();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::~basic_string();
template NiPointer<NiAVObjectPalette> & NiPointer<NiAVObjectPalette>::operator=(NiAVObjectPalette *);
template NiTFlags<unsigned short, NiProperty> & NiTFlags<unsigned short, NiProperty>::operator=(unsigned short const &);
template struct EmitConversion<NiPointer<NiTextKeyExtraData>, NiTextKeyExtraData *>;
template NiAVObjectPalette * NiPointer<NiAVObjectPalette>::Acquire(NiAVObjectPalette *);
template struct Emit<char * (*)(const char *, unsigned int), &ConvertToUni>;
template void NiPointer<NiAVObjectPalette>::Release(NiAVObjectPalette *);
template void NiTFlags<unsigned short, NiProperty>::SetBit(bool, unsigned short);
template void NiTFlags<unsigned short, NiProperty>::SetField(unsigned short, unsigned short, unsigned short);
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Eos(unsigned __int64);
template std::_Wrap_alloc<std::allocator<Json::Value *>> std::_Deque_alloc<0, std::_Deque_base_types<Json::Value *, std::allocator<Json::Value *>>>::_Getal() const;
template std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>> std::_Deque_alloc<0, std::_Deque_base_types<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo>>>::_Getal() const;
template std::_Wrap_alloc<std::allocator<char>> std::_String_alloc<0, std::_String_base_types<char, std::allocator<char>>>::_Getal() const;
template unsigned __int64 std::_Deque_val<std::_Deque_simple_types<Json::Value *>>::_Getblock(unsigned __int64) const;
template unsigned __int64 std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo>>::_Getblock(unsigned __int64) const;
template char * std::_String_val<std::_Simple_types<char>>::_Myptr();
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Tidy(bool, unsigned __int64);
template void std::deque<Json::Value *, std::allocator<Json::Value *>>::_Tidy();
template void std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo>>::_Tidy();
template struct Emit<void (*)(char &, const char &), &std::char_traits<char>::assign>;
template struct Emit<char * (*)(char *, const char *, unsigned __int64), &std::char_traits<char>::copy>;
template void std::_Wrap_alloc<std::allocator<char>>::deallocate(char *, unsigned __int64);
template void std::_Wrap_alloc<std::allocator<Json::Value **>>::deallocate(Json::Value ***, unsigned __int64);
template void std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo *>>::deallocate(Json::Reader::ErrorInfo **, unsigned __int64);
template void std::_Wrap_alloc<std::allocator<Json::Value *>>::deallocate(Json::Value **, unsigned __int64);
template void std::_Wrap_alloc<std::allocator<std::_Container_proxy>>::deallocate(std::_Container_proxy *, unsigned __int64);
template void std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>::deallocate(Json::Reader::ErrorInfo *, unsigned __int64);
template void std::allocator<char>::deallocate(char *, unsigned __int64);
template void std::allocator<Json::Value **>::deallocate(Json::Value ***, unsigned __int64);
template void std::allocator<Json::Reader::ErrorInfo *>::deallocate(Json::Reader::ErrorInfo **, unsigned __int64);
template void std::allocator<Json::Value *>::deallocate(Json::Value **, unsigned __int64);
template void std::allocator<std::_Container_proxy>::deallocate(std::_Container_proxy *, unsigned __int64);
template void std::allocator<Json::Reader::ErrorInfo>::deallocate(Json::Reader::ErrorInfo *, unsigned __int64);
template bool std::deque<Json::Value *, std::allocator<Json::Value *>>::empty() const;
template bool std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo>>::empty() const;
template void std::deque<Json::Value *, std::allocator<Json::Value *>>::pop_back();
template void std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo>>::pop_back();

#ifdef BETAVERSION
template unsigned int AddUnique<NiTexture *, BSScrapArrayAllocator>(BSTArray<NiTexture *, BSScrapArrayAllocator> &, NiTexture *const &);
template void BSTArray<NiTexture *, BSScrapArrayAllocator>::ConstructItems<NiTexture *const &>(unsigned int, unsigned int, NiTexture *const &);
template void BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::ConstructItems<TESObjectREFR *const &>(unsigned int, unsigned int, TESObjectREFR *const &);
template unsigned int Find<NiTexture *, ArrayEqualFunctor<NiTexture *, NiTexture *>, BSScrapArrayAllocator, NiTexture *>(BSTArray<NiTexture *, BSScrapArrayAllocator> const &, NiTexture *const &, unsigned int, ArrayEqualFunctor<NiTexture *, NiTexture *> const &);
template unsigned int Find<NiTexture *, BSScrapArrayAllocator, NiTexture *>(BSTArray<NiTexture *, BSScrapArrayAllocator> const &, NiTexture *const &);
template unsigned int Find<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *>, BSScrapArrayAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, TESObjectREFR *const &, unsigned int, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *> const &);
template unsigned int Find<TESObjectREFR *, BSScrapArrayAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, TESObjectREFR *const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<TextureCollectorFunctor>(NiAVObject *, TextureCollectorFunctor &);
template BSScrapArray<NiTexture *>::BSScrapArray();
template BSTArray<NiTexture *, BSScrapArrayAllocator>::BSTArray();
template BSScrapArray<NiTexture *>::~BSScrapArray();
template BSTArray<NiTexture *, BSScrapArrayAllocator>::~BSTArray();
template NiTexture *const & BSTArray<NiTexture *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESObjectREFR *const & BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template NiAVObjectPalette * NiPointer<NiAVObjectPalette>::operator->() const;
template bool ArrayEqualFunctor<NiTexture *, NiTexture *>::operator()(NiTexture *const &, NiTexture *const &) const;
template bool ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *>::operator()(TESObjectREFR *const &, TESObjectREFR *const &) const;
template unsigned int BSTArray<NiTexture *, BSScrapArrayAllocator>::Add(NiTexture *const &);
template unsigned int BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::Add(TESObjectREFR *const &);
template unsigned int BSTArray<NiTexture *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<NiTexture *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiTexture *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#endif
