// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGen_Server.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace Scaleform { class __declspec(dllexport) SysAlloc; }
namespace Scaleform { class __declspec(dllexport) SysAllocMalloc; }
namespace Scaleform { class __declspec(dllexport) System; }
namespace Scaleform { class __declspec(dllexport) AcquireInterface; }
namespace Scaleform { class __declspec(dllexport) DefaultAcquireInterface; }
namespace Scaleform { class __declspec(dllexport) SysAllocBase; }
class __declspec(dllexport) BSFaceGenAnimationData;
class __declspec(dllexport) LipSynchAnim;
namespace Scaleform { namespace GFx { class __declspec(dllexport) System; } }
#endif

#ifdef BETAVERSION
#include <deque>
#include <iosfwd>
#include <new>
#include <xmemory0>
#include <xstring>
#include <xutility>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/newoverloads.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/console.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/heapmh/heapmh_sysallocmalloc.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_sysalloc.h"
#include "scaleform/kernel/sf_system.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/src/kernel/sf_sysalloc.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template std::allocator<Json::Value **>::allocator(std::allocator<Json::Value *> const &);
template std::_Wrap_alloc<std::allocator<Json::Value **>>::_Wrap_alloc(std::_Wrap_alloc<std::allocator<Json::Value *>> const &);
template std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo *>>::_Wrap_alloc(std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>> const &);
template std::allocator<Json::Reader::ErrorInfo *>::allocator(std::allocator<Json::Reader::ErrorInfo> const &);
template void BSSwap<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *>(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *&, BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *&);
template bool BSResource::QAvailable<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> const &);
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
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *&& std::move<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *&>(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *&);
template Scaleform::Render::Matrix2x4<float>::Matrix2x4();
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::RHandleType();
template Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc, Scaleform::SysAlloc>::SysAllocBase_SingletonSupport();
template std::_Wrap_alloc<std::allocator<char>>::_Wrap_alloc();
template std::_Wrap_alloc<std::allocator<Json::Value *>>::_Wrap_alloc();
template std::_Wrap_alloc<std::allocator<std::_Container_proxy>>::_Wrap_alloc();
template std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>::_Wrap_alloc();
template std::allocator<char>::allocator();
template std::allocator<Json::Value *>::allocator();
template std::allocator<std::_Container_proxy>::allocator();
template std::allocator<Json::Reader::ErrorInfo>::allocator();
template Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc, Scaleform::SysAlloc>::SysAllocContainer::SysAllocContainer();
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::~RHandleType();
template Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc, Scaleform::SysAlloc>::~SysAllocBase_SingletonSupport();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::~basic_string();
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> &&);
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> const &);
template bool BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator!() const;
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator->() const;
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::Acquire(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *const &);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (*)(), &Console::GetTargetREFR>;
template Scaleform::SysAlloc * Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc, Scaleform::SysAlloc>::InitSystemSingleton();
template void BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, 2>::Push(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, unsigned int);
template LipSynchAnim *const & BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>::QData() const;
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::QueueRelease(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::Release(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::Release(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void Scaleform::Render::Matrix2x4<float>::SetIdentity();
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
template struct Emit<void * (*)(unsigned int, unsigned __int64), &ourMemalign>;
template struct Emit<void (*)(void *), &ourMemalignFree>;
template struct Emit<void * (*)(void *, const void *, unsigned __int64), &ourMemcpy>;
template void std::deque<Json::Value *, std::allocator<Json::Value *>>::pop_back();
template void std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo>>::pop_back();
template bool Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc, Scaleform::SysAlloc>::shutdownHeapEngine();
template struct Emit<char * (*)(char *, int), &strrchr>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, unsigned int a0, unsigned __int64 a1, unsigned __int64 a2, unsigned __int64 a3, unsigned __int64 a4, unsigned __int64 a5, unsigned __int64 a6, unsigned __int64 a7) { ::new (p) Scaleform::MemoryHeap::HeapDesc(a0, a1, a2, a3, a4, a5, a6, a7); }
void EmitCall2(void *p) { ::new (p) Scaleform::MemoryHeap::RootHeapDesc(); }
#endif
#pragma inline_depth()
