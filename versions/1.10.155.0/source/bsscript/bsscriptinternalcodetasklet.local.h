#pragma once

template <class T> class BSTThreadScrapFunction;

namespace BSScript {
class Variable;
}

namespace BSScript {

namespace Internal {

namespace {

class ScopedVariableLock {
    ScopedVariableLock(const ScopedVariableLock &);
public:
    ScopedVariableLock(Variable *, const BSTThreadScrapFunction<void __cdecl(Variable &)> &,
                       const BSTThreadScrapFunction<void __cdecl(Variable &)> &);
    ~ScopedVariableLock();
private:
    ScopedVariableLock &operator=(const ScopedVariableLock &);
    Variable *pVariable;
    const BSTThreadScrapFunction<void __cdecl(Variable &)> &LockFunc;
    const BSTThreadScrapFunction<void __cdecl(Variable &)> &UnlockFunc;
};

}  // namespace

}  // namespace Internal

}  // namespace BSScript
