// The inline functions and templates of headers that the original's compiler wrote out for GFx_TextField.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/gfx/text/text_editorkit.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_range.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_styledtext.h"
#ifdef BETAVERSION
#include "scaleform/gfx/gfx_moviedef.h"
#endif

template Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::Ptr(Scaleform::Ptr<Scaleform::GFx::Text::EditorKit> &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr(Scaleform::Ptr<Scaleform::GFx::MovieDef> &);
template Scaleform::Ptr<Scaleform::Render::TreeNode>::Ptr(Scaleform::Ptr<Scaleform::Render::TreeText> &);
template bool Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef>(Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef const &) const;
template bool Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::String>(Scaleform::String const &) const;
template unsigned __int64 Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeHashF::operator()<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>>(Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor> const &) const;
template unsigned __int64 Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeHashF::operator()<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef>(Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef const &) const;
template unsigned __int64 Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF::operator()<Scaleform::String>(Scaleform::String const &) const;
template unsigned __int64 Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::CalcHash<Scaleform::String>(Scaleform::String const &);
template Scaleform::Render::TreeText::NodeData * Scaleform::Construct<Scaleform::Render::TreeText::NodeData>(void *);
template unsigned __int64 const Scaleform::Alg::PMax<unsigned __int64>(unsigned __int64, unsigned __int64);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayLH<Scaleform::Render::Point<float>, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::AutoPtr<Scaleform::GFx::TextField::CSSHolderBase>::AutoPtr(Scaleform::GFx::TextField::CSSHolderBase *);
template Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>::Ptr(Scaleform::Render::Text::ImageDesc *);
template Scaleform::Ptr<Scaleform::GFx::TextFieldDef>::Ptr(Scaleform::GFx::TextFieldDef *);
template Scaleform::Ptr<Scaleform::GFx::Text::CompositionString>::Ptr(Scaleform::GFx::Text::CompositionString *);
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::Ptr(Scaleform::GFx::Text::EditorKit *);
template Scaleform::Ptr<Scaleform::Render::Text::StyledText>::Ptr(Scaleform::Ptr<Scaleform::Render::Text::StyledText> const &);
template Scaleform::Ptr<Scaleform::Render::Text::StyledText>::Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeText>::Ptr(Scaleform::Render::TreeText &);
template Scaleform::Ptr<Scaleform::GFx::VirtualKeyboardInterface>::Ptr(Scaleform::GFx::VirtualKeyboardInterface &);
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>::RangeData(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const &);
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>::RangeData(__int64, unsigned __int64, Scaleform::GFx::TextField::CSSHolderBase::UrlZone const &);
template Scaleform::RefCountBase<Scaleform::Render::Filter, 2>::RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::Text::DocView::DocumentListener, 74>::RefCountBaseNTS();
template Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode(Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor> const &);
template Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode(Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef const &);
template Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Iterator(Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>> &);
template Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Iterator(Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator const &);
template Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Iterator();
template Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef::NodeRef(Scaleform::String const &, Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> const &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::AutoPtr<Scaleform::GFx::TextField::CSSHolderBase>::~AutoPtr();
template Scaleform::Ptr<Scaleform::GFx::Text::CompositionString>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeText>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::VirtualKeyboardInterface>::~Ptr();
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>::~RangeData();
template Scaleform::RefCountBase<Scaleform::Render::Filter, 2>::~RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::Text::DocView::DocumentListener, 74>::~RefCountBaseNTS();
template void * Scaleform::NewOverrideBase<323>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::operator new(unsigned __int64);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> const & Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>::operator=(Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> const &);
template Scaleform::Ptr<Scaleform::GFx::Clipboard> const & Scaleform::Ptr<Scaleform::GFx::Clipboard>::operator=(Scaleform::GFx::Clipboard *);
template Scaleform::Ptr<Scaleform::Render::Text::DocView> const & Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=(Scaleform::Render::Text::DocView &);
template Scaleform::Ptr<Scaleform::GFx::Text::EditorKit> const & Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::operator=(Scaleform::GFx::Text::EditorKit &);
template Scaleform::Ptr<Scaleform::GFx::Text::EditorKit> const & Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::operator=(Scaleform::Ptr<Scaleform::GFx::Text::EditorKit> const &);
template Scaleform::Ptr<Scaleform::Render::FilterSet> const & Scaleform::Ptr<Scaleform::Render::FilterSet>::operator=(Scaleform::Render::FilterSet &);
template Scaleform::Ptr<Scaleform::Render::FilterSet> const & Scaleform::Ptr<Scaleform::Render::FilterSet>::operator=(Scaleform::Render::FilterSet *);
template Scaleform::Ptr<Scaleform::Render::Text::StyledText> const & Scaleform::Ptr<Scaleform::Render::Text::StyledText>::operator=(Scaleform::Render::Text::StyledText &);
template Scaleform::Ptr<Scaleform::Render::Text::StyledText> const & Scaleform::Ptr<Scaleform::Render::Text::StyledText>::operator=(Scaleform::Ptr<Scaleform::Render::Text::StyledText> const &);
template Scaleform::Ptr<Scaleform::GFx::TextKeyMap> const & Scaleform::Ptr<Scaleform::GFx::TextKeyMap>::operator=(Scaleform::GFx::TextKeyMap *);
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> & Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>::operator=(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const &);
template void Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::operator=(Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef const &);
template bool Scaleform::Render::Point<float>::operator==(Scaleform::Render::Point<float> const &) const;
template bool Scaleform::Ptr<Scaleform::Render::Text::StyledText>::operator==(Scaleform::Ptr<Scaleform::Render::Text::StyledText> const &) const;
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::Text::StyledText::HTMLImageTagInfo & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> & Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::operator Scaleform::GFx::Text::EditorKit *() const;
template Scaleform::Ptr<Scaleform::Render::Text::StyledText>::operator Scaleform::Render::Text::StyledText *() const;
template Scaleform::Ptr<Scaleform::Render::TreeText>::operator Scaleform::Render::TreeText *() const;
template Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef::operator Scaleform::String const &() const;
template Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::operator+(__int64) const;
template Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Begin();
template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::CheckIntegrity();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::Point<float>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::Point<float>>::Construct(void *, Scaleform::Render::Point<float> const &);
template void Scaleform::ConstructorMov<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>>::Construct(void *, Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const &);
template void Scaleform::ConstructorMov<Scaleform::Render::Point<float>>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>>::CopyArrayBackward(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> *, Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>>::CopyArrayForward(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> *, Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const *, unsigned __int64);
template unsigned __int64 Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Count() const;
template void Scaleform::ConstructorMov<Scaleform::Render::Point<float>>::Destruct(Scaleform::Render::Point<float> *);
template void Scaleform::ConstructorMov<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>>::Destruct(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> *);
template void Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::DestructArray(Scaleform::Render::Text::StyledText::HTMLImageTagInfo *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Point<float>>::DestructArray(Scaleform::Render::Point<float> *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>>::DestructArray(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> *, unsigned __int64);
template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::ExpandRange(__int64, unsigned __int64);
template unsigned __int64 Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::FindNearestRangeIndex(__int64) const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::GFx::TextField::CSSHolderBase::UrlZone & Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>::GetData();
template unsigned __int64 Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::GetHash() const;
template unsigned __int64 Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>, Scaleform::String::NoCaseHashFunctor>::NodeRef::GetHash() const;
template Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::GetIteratorByNearestIndex(__int64);
template Scaleform::GFx::TextField::CSSHolderBase * Scaleform::AutoPtr<Scaleform::GFx::TextField::CSSHolderBase>::GetPtr() const;
template Scaleform::Render::Text::StyledText * Scaleform::Ptr<Scaleform::Render::Text::StyledText>::GetPtr() const;
template Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> * Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::GetPtr();
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::InsertAfter(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const &);
template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::InsertBefore(Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone> const &);
template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::InsertRange(__int64, unsigned __int64, Scaleform::GFx::TextField::CSSHolderBase::UrlZone const &);
template bool Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::IsFinished() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::Point<float>>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::Point<float> const &);
template void Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Point<float> const &);
template Scaleform::GFx::TextField::CSSHolderBase * Scaleform::AutoPtr<Scaleform::GFx::TextField::CSSHolderBase>::Release();
template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::Iterator::Remove();
template void Scaleform::ArrayDataBase<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::RangeDataArray<Scaleform::GFx::TextField::CSSHolderBase::UrlZone, Scaleform::Array<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>, 2, Scaleform::ArrayDefaultPolicy>>::SetRange(__int64, unsigned __int64, Scaleform::GFx::TextField::CSSHolderBase::UrlZone const &);
