#pragma once
#include <functional>

template <class T> class BSTThreadScrapFunction;

template <class T>
class BSTThreadScrapFunction {
    BSTThreadScrapFunction(const BSTThreadScrapFunction<T> &);
public:
    BSTThreadScrapFunction(BSTThreadScrapFunction<T> &&);
    ~BSTThreadScrapFunction();
private:
    BSTThreadScrapFunction<T> & operator=(const BSTThreadScrapFunction<T> &);
public:
    BSTThreadScrapFunction<T> & operator=(BSTThreadScrapFunction<T> &&);
    std::function<T> Functor;
};
