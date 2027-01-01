// The inline functions and templates of headers that the original's compiler wrote out for BSScaleformManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) SysMemMapper; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Translator; } }
#ifdef BETAVERSION
namespace Scaleform { class __declspec(dllexport) RefCountNTSImpl; }
namespace Scaleform { namespace Render { class __declspec(dllexport) Color; } }
#endif

#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsscaleformimageloader.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "bsmenu/bsscaleformtranslator.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_fontlib.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_sysalloc.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/src/gfx/gfx_drawtext.h"
#ifdef BETAVERSION
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_types2d.h"
#endif

template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedStringWCS const &, BSFixedStringWCS const &)>(void (&)(BSFixedStringWCS const &, BSFixedStringWCS const &), bool);
template BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>::BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>();
template BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable>::BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>>>();
template BSTScatterTable<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>::BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSScaleformManager>::BSTSingletonSDMOpStaticBuffer<BSScaleformManager>();
template Scaleform::Ptr<Scaleform::GFx::ASSupport>::Ptr(Scaleform::GFx::ASSupport &);
template Scaleform::Ptr<BSScaleformImageLoader>::Ptr<BSScaleformImageLoader>();
template Scaleform::Ptr<BSScaleformTranslator>::Ptr(BSScaleformTranslator &);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::Ptr<Scaleform::GFx::DrawTextManager>();
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::Ptr(Scaleform::GFx::ZlibSupportBase &);
template Scaleform::RefCountBase<Scaleform::Log, 2>::RefCountBase<Scaleform::Log, 2>();
template BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>::~BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>();
template BSTEventSink<SFRendererInitializedEvent>::~BSTEventSink<SFRendererInitializedEvent>();
template BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable>::~BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>>>();
template BSTScatterTable<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>::~BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>();
template BSTScatterTableDefaultKVStorage<BSFixedStringWCS, BSFixedStringWCS>::~BSTScatterTableDefaultKVStorage<BSFixedStringWCS, BSFixedStringWCS>();
template BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSScaleformManager>::~BSTSingletonSDMOpStaticBuffer<BSScaleformManager>();
template Scaleform::Ptr<BSScaleformImageLoader>::~Ptr<BSScaleformImageLoader>();
template Scaleform::Ptr<BSScaleformTranslator>::~Ptr<BSScaleformTranslator>();
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::~Ptr<Scaleform::GFx::DrawTextManager>();
template Scaleform::RefCountBase<Scaleform::Log, 2>::~RefCountBase<Scaleform::Log, 2>();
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
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator Scaleform::GFx::DrawTextManager *() const;
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator Scaleform::GFx::MovieDef *() const;
template BSScaleformTranslator * Scaleform::Ptr<BSScaleformTranslator>::operator->() const;
template Scaleform::GFx::DrawTextManager * Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator->() const;
template Scaleform::GFx::FontLib * Scaleform::Ptr<Scaleform::GFx::FontLib>::operator->() const;
template Scaleform::GFx::FontMap * Scaleform::Ptr<Scaleform::GFx::FontMap>::operator->() const;
template Scaleform::GFx::MovieDef * Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator->() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage> *);
template float Scaleform::Render::Matrix2x4<float>::GetXScale() const;
template float Scaleform::Render::Matrix2x4<float>::GetYScale() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedStringWCS const &, BSFixedStringWCS const &);
template BSFixedStringWCS const & BSTScatterTableDefaultKVStorage<BSFixedStringWCS, BSFixedStringWCS>::QKey() const;
template BSFixedStringWCS const & BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSFixedStringWCS const & BSTScatterTableDefaultKVStorage<BSFixedStringWCS, BSFixedStringWCS>::QValue() const;
template BSFixedStringWCS const & BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<SFRendererInitializedEvent>::RegisterSink(BSTEventSink<SFRendererInitializedEvent> *);
template void BSTEventSource<SFRendererInitializedEvent>::UnregisterSink(BSTEventSink<SFRendererInitializedEvent> *);
template float Scaleform::Render::Matrix2x4<float>::_sqrt(float);

#ifdef BETAVERSION
template Scaleform::Ptr<Scaleform::GFx::FontLib>::Ptr(Scaleform::GFx::FontLib &);
template Scaleform::Ptr<Scaleform::GFx::FontMap>::Ptr(Scaleform::GFx::FontMap &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr<Scaleform::GFx::MovieDef>();
template Scaleform::Render::Rect<float>::Rect(float, float, float, float);
template Scaleform::Ptr<Scaleform::GFx::ASSupport>::~Ptr<Scaleform::GFx::ASSupport>();
template Scaleform::Ptr<Scaleform::GFx::FontLib>::~Ptr<Scaleform::GFx::FontLib>();
template Scaleform::Ptr<Scaleform::GFx::FontMap>::~Ptr<Scaleform::GFx::FontMap>();
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::~Ptr<Scaleform::GFx::MovieDef>();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 2>::operator delete(void *);
#endif
