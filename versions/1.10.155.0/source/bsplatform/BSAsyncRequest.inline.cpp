// The inline functions and templates of headers that the original's compiler wrote out for BSAsyncRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <memory>
#include "bssystem/bsstorage.h"
#include "game/gameenums.h"

template std::default_delete<unsigned char[]> && std::forward<std::default_delete<unsigned char[]>>(std::default_delete<unsigned char[]> &);
template std::_Unique_ptr_base<unsigned char, std::default_delete<unsigned char[]>, 1>::_Unique_ptr_base(unsigned char *, std::default_delete<unsigned char[]>);
template std::_Unique_ptr_base<BSStorage, std::default_delete<BSStorage>, 1>::_Unique_ptr_base(BSStorage *);
template std::default_delete<BSStorage>::default_delete<BSStorage>();
template std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]>>::unique_ptr(std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]>> &&);
template std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]>>::unique_ptr(std::nullptr_t);
template std::unique_ptr<BSStorage, std::default_delete<BSStorage>>::unique_ptr(std::nullptr_t);
template std::function<void (BSPlatform::BNetResult, unsigned __int64)> & std::function<void (BSPlatform::BNetResult, unsigned __int64)>::operator=(std::function<void (BSPlatform::BNetResult, unsigned __int64)> &&);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, char const *)> & std::function<void (BSPlatform::BNetResult, unsigned __int64, char const *)>::operator=(std::function<void (BSPlatform::BNetResult, unsigned __int64, char const *)> &&);
