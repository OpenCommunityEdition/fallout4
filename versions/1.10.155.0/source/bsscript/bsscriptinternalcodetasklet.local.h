#pragma once

template <class T> class BSTThreadScrapFunction;
namespace BSScript { class Variable; }

namespace BSScript {

namespace Internal {

namespace `anonymous-namespace' {

class ScopedVariableLock {
    ScopedVariableLock(const BSScript::Internal::`anonymous-namespace'::ScopedVariableLock &);
public:
    ScopedVariableLock(BSScript::Variable *, const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> &, const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> &);
    ~ScopedVariableLock();
private:
    BSScript::Internal::`anonymous-namespace'::ScopedVariableLock & operator=(const BSScript::Internal::`anonymous-namespace'::ScopedVariableLock &);
    BSScript::Variable * pVariable;  // 0x0
    const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> & LockFunc;  // 0x8
    const BSTThreadScrapFunction<void __cdecl(BSScript::Variable &)> & UnlockFunc;  // 0x10
};

}  // namespace `anonymous-namespace'

}  // namespace Internal

}  // namespace BSScript
