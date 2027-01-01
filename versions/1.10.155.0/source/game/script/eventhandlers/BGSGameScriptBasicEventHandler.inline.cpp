// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptBasicEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <typeinfo>
#include <xrefwrap>
#include <xtr1common>
#include <xutility>
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptvariable.h"
#include "game/misc/radiomanager.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/eventhandlers/bgsgamescriptbasiceventhandler.h"

template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Func_impl(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &, BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_base(GameScript::SingleSimpleArgument<bool> &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_obj(GameScript::SingleSimpleArgument<bool> &);
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Func_impl(GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Func_impl(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &&, BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction(GameScript::SingleSimpleArgument<bool> &&);
template std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_base(GameScript::SingleSimpleArgument<bool> &&);
template std::function<bool (BSScrapArray<BSScript::Variable> &)>::function(std::allocator_arg_t, BSTThreadScrapSTLAllocator<void> const &, GameScript::SingleSimpleArgument<bool>);
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::BSTThreadScrapSTLAllocator(BSTThreadScrapSTLAllocator<void> const &);
template std::function<bool (BSScrapArray<BSScript::Variable> &)> BSCore::CreateThreadScrapFunction<bool (BSScrapArray<BSScript::Variable> &), GameScript::SingleSimpleArgument<bool>>(GameScript::SingleSimpleArgument<bool> &&);
template bool std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_ApplyX<bool, BSScrapArray<BSScript::Variable> &>(BSScrapArray<BSScript::Variable> &);
template void std::_Func_class<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>, GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>>(GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>);
template void std::_Func_class<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset_alloc<GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>>(GameScript::SingleSimpleArgument<bool> &, BSTThreadScrapSTLAllocator<void>);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> & std::forward<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &>(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template GameScript::SingleSimpleArgument<bool> & std::forward<GameScript::SingleSimpleArgument<bool> &>(GameScript::SingleSimpleArgument<bool> &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> && std::forward<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>>(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template GameScript::SingleSimpleArgument<bool> && std::forward<GameScript::SingleSimpleArgument<bool>>(GameScript::SingleSimpleArgument<bool> &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> && std::move<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &>(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template BSTSingletonSDM<GameScript::BasicEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::BSTThreadScrapSTLAllocator(BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::BSTThreadScrapSTLAllocator();
template GameScript::SingleSimpleArgument<bool>::SingleSimpleArgument(GameScript::SingleSimpleArgument<bool> const &);
template GameScript::SingleSimpleArgument<bool>::SingleSimpleArgument(bool, BSScript::IVirtualMachine &);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_obj(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &&);
template std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>::_Callable_obj(std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0> &);
template BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>::~BSTEventSink();
template BSTSingletonSDM<GameScript::BasicEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::~BSTThreadScrapSTLAllocator();
template std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_impl();
template bool GameScript::SingleSimpleArgument<bool>::operator()(BSScrapArray<BSScript::Variable> &) const;
template std::_Func_base<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> * std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Copy(void *);
template void std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Delete_this(bool);
template bool std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Do_call(BSScrapArray<BSScript::Variable> &);
template GameScript::SingleSimpleArgument<bool> & std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Get();
template GameScript::SingleSimpleArgument<bool> const & std::_Callable_base<GameScript::SingleSimpleArgument<bool>, 0>::_Get() const;
template void const * std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Get() const;
template std::_Func_base<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> * std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Move(void *);
template type_info const & std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Target_type() const;
template void BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::deallocate(std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *, unsigned __int64);
template void BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::destroy(std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
