// The inline functions and templates of headers that the original's compiler wrote out for BSScaleformManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSResourceStreamParser;
namespace Scaleform { class __declspec(dllexport) Log; }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) MemoryParams; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Translator; } }
namespace Scaleform { class __declspec(dllexport) SysMemMapper; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBag; } }
#ifdef BETAVERSION
namespace Scaleform { namespace Render { class __declspec(dllexport) Color; } }
namespace Scaleform { class __declspec(dllexport) RefCountNTSImpl; }
#endif

#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsresourcestreamparser.h"
#include "bsmenu/bsscaleformimageloader.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsscaleformmanager.local.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "bsmenu/bsscaleformtranslator.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstreamparser.h"
#include "scaleform/gfx/gfx_fontlib.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_sysalloc.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/src/gfx/gfx_drawtext.h"
#include "scaleform/src/kernel/sf_sysalloc.h"
#ifdef BETAVERSION
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_types2d.h"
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

template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedStringWCS const &, BSFixedStringWCS const &)>(void (&)(BSFixedStringWCS const &, BSFixedStringWCS const &), bool);
template BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>::BSTDefaultScatterTable();
template BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<BSScaleformAllocatorPaged, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSScaleformManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSScaleformManager>::BSTSingletonSDMOpStaticBuffer();
template Scaleform::Ptr<Scaleform::GFx::ASSupport>::Ptr(Scaleform::GFx::ASSupport &);
template Scaleform::Ptr<BSScaleformImageLoader>::Ptr();
template Scaleform::Ptr<BSScaleformTranslator>::Ptr(BSScaleformTranslator &);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::Ptr();
template Scaleform::Ptr<LoggingDisabler>::Ptr(LoggingDisabler &);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::Ptr(Scaleform::GFx::ZlibSupportBase &);
template Scaleform::RefCountBase<Scaleform::Log, 2>::RefCountBase();
template BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>::~BSTDefaultScatterTable();
template BSTEventSink<SFRendererInitializedEvent>::~BSTEventSink();
template BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFixedStringWCS, BSFixedStringWCS>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<BSScaleformAllocatorPaged, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSScaleformManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSScaleformManager>::~BSTSingletonSDMOpStaticBuffer();
template Scaleform::Ptr<BSScaleformImageLoader>::~Ptr();
template Scaleform::Ptr<BSScaleformTranslator>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::~Ptr();
template Scaleform::Ptr<LoggingDisabler>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Log, 2>::~RefCountBase();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 2>::operator new(unsigned __int64);
template Scaleform::Ptr<BSScaleformImageLoader> const & Scaleform::Ptr<BSScaleformImageLoader>::operator=(BSScaleformImageLoader &);
template Scaleform::Ptr<BSScaleformImageLoader> const & Scaleform::Ptr<BSScaleformImageLoader>::operator=(BSScaleformImageLoader *);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager> const & Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator=(Scaleform::GFx::DrawTextManager &);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager> const & Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator=(Scaleform::Ptr<Scaleform::GFx::DrawTextManager> const &);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager> const & Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator=(Scaleform::GFx::DrawTextManager *);
template Scaleform::Ptr<Scaleform::GFx::Movie> const & Scaleform::Ptr<Scaleform::GFx::Movie>::operator=(Scaleform::GFx::Movie &);
template Scaleform::Ptr<Scaleform::GFx::Movie> const & Scaleform::Ptr<Scaleform::GFx::Movie>::operator=(Scaleform::Ptr<Scaleform::GFx::Movie> const &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef> const & Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator=(Scaleform::GFx::MovieDef &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef> const & Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator=(Scaleform::Ptr<Scaleform::GFx::MovieDef> const &);
template struct EmitConversion<Scaleform::Ptr<BSScaleformImageLoader>, BSScaleformImageLoader *>;
template struct EmitConversion<Scaleform::Ptr<BSScaleformTranslator>, BSScaleformTranslator *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::DrawTextManager>, Scaleform::GFx::DrawTextManager *>;
template struct EmitConversion<Scaleform::Ptr<LoggingDisabler>, LoggingDisabler *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::MovieDef>, Scaleform::GFx::MovieDef *>;
template BSScaleformTranslator * Scaleform::Ptr<BSScaleformTranslator>::operator->() const;
template Scaleform::GFx::DrawTextManager * Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator->() const;
template Scaleform::GFx::FontLib * Scaleform::Ptr<Scaleform::GFx::FontLib>::operator->() const;
template Scaleform::GFx::FontMap * Scaleform::Ptr<Scaleform::GFx::FontMap>::operator->() const;
template Scaleform::GFx::MovieDef * Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator->() const;
template bool BSStreamParser<char>::BeginParse();
template BSScaleformAllocatorPaged * BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>::Destroy(BSScaleformAllocatorPaged *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> *);
template void BSStreamParser<char>::EndParse();
template struct Emit<Scaleform::Ptr<Scaleform::GFx::FontMap> (Scaleform::GFx::StateBag::*)() const, &Scaleform::GFx::StateBag::GetFontMap>;
template float Scaleform::Render::Matrix2x4<float>::GetXScale() const;
template float Scaleform::Render::Matrix2x4<float>::GetYScale() const;
template void BSTSingletonSDM<BSScaleformAllocatorPaged, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>>>::InitSDM();
template void BSTSingletonSDM<BSScaleformAllocatorPaged, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>>>::KillSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedStringWCS const &, BSFixedStringWCS const &);
template void * BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>::QBuffer();
template BSScaleformAllocatorPaged & BSTSingletonSDM<BSScaleformAllocatorPaged, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSScaleformAllocatorPaged & BSTSingletonSDMBase<BSTSDMTraits<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>>>::QInstance();
template BSScaleformAllocatorPaged *& BSTSingletonSDMBase<BSTSDMTraits<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer<BSScaleformAllocatorPaged>>>::QInstancePtr();
template BSFixedStringWCS const & BSTScatterTableDefaultKVStorage<BSFixedStringWCS, BSFixedStringWCS>::QKey() const;
template BSFixedStringWCS const & BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSFixedStringWCS const & BSTScatterTableDefaultKVStorage<BSFixedStringWCS, BSFixedStringWCS>::QValue() const;
template BSFixedStringWCS const & BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<SFRendererInitializedEvent>::RegisterSink(BSTEventSink<SFRendererInitializedEvent> *);
template void BSTEventSource<SFRendererInitializedEvent>::UnregisterSink(BSTEventSink<SFRendererInitializedEvent> *);
template float Scaleform::Render::Matrix2x4<float>::_sqrt(float);

#ifdef BETAVERSION
template Scaleform::Ptr<Scaleform::GFx::FontLib>::Ptr(Scaleform::GFx::FontLib &);
template Scaleform::Ptr<Scaleform::GFx::FontMap>::Ptr(Scaleform::GFx::FontMap &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr();
template Scaleform::Render::Rect<float>::Rect(float, float, float, float);
template Scaleform::Ptr<Scaleform::GFx::ASSupport>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontLib>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontMap>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::~Ptr();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 2>::operator delete(void *);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ASSupport>, Scaleform::GFx::ASSupport *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontLib>, Scaleform::GFx::FontLib *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontMap>, Scaleform::GFx::FontMap *>;
#endif
