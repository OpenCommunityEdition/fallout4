// The inline functions and templates of headers that the original's compiler wrote out for BSUIMessageData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSUIScaleformData;

#include <memory>
#include <xmemory0>
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(BSUIScaleformData *, std::default_delete<BSUIScaleformData>);
template std::default_delete<UIMessage>::default_delete(std::default_delete<BSUIScaleformData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>> &&, void **);
template void UIMessageQueue::AddMessage<BSUIScaleformData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>> &);
template std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>> UIMessageDataFactory::CreateT<BSUIScaleformData>();
template BSUIScaleformData * std::addressof<BSUIScaleformData>(BSUIScaleformData &);
template std::default_delete<BSUIScaleformData> && std::forward<std::default_delete<BSUIScaleformData>>(std::default_delete<BSUIScaleformData> &);
template std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>> && std::move<std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>> &>(std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>> &);
template std::_Unique_ptr_base<BSUIScaleformData, std::default_delete<BSUIScaleformData>, 1>::_Unique_ptr_base(BSUIScaleformData *);
template std::default_delete<BSUIScaleformData>::default_delete();
template std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>::unique_ptr(BSUIScaleformData *);
template std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>::~unique_ptr();
template BSUIScaleformData * std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>::operator->() const;
template BSUIScaleformData & std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>::operator*() const;
template void std::default_delete<BSUIScaleformData>::operator()(BSUIScaleformData *) const;
template void std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>::_Delete();
template std::default_delete<BSUIScaleformData> & std::_Unique_ptr_base<BSUIScaleformData, std::default_delete<BSUIScaleformData>, 1>::get_deleter();
template BSUIScaleformData * std::pointer_traits<BSUIScaleformData *>::pointer_to(BSUIScaleformData &);
template BSUIScaleformData * std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>::release();

#ifdef BETAVERSION
template BSUIScaleformData & mustDerefHelper::mustDerefT<std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>>(std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>> const &, char const *);
template BSUIScaleformData & mustDerefHelper::mustDerefT<BSUIScaleformData>(BSUIScaleformData *, char const *);
template BSUIScaleformData * std::unique_ptr<BSUIScaleformData, std::default_delete<BSUIScaleformData>>::get() const;
#endif
