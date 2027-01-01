#pragma once

namespace HandleDetail { template <class T, class U> struct AsKeyStorage; }

namespace HandleDetail {

template <class T, class U>
struct AsKeyStorage {
    typedef T KeyArgType;
    typedef T KeyRetType;
    // TODO typedef const DEPENDENT & ValueArgType
    // TODO typedef const DEPENDENT & ValueRetType
    AsKeyStorage(const HandleDetail::AsKeyStorage<T, U> &);
    // TODO AsKeyStorage: void AsKeyStorage(T, const DEPENDENT &)
    T QKey() const;
    // TODO QValue: const DEPENDENT & QValue()
    // TODO SetValue: void SetValue(const DEPENDENT &)
    void Set(const HandleDetail::AsKeyStorage<T, U> & aRhs);
    // TODO Set: void Set(T, const DEPENDENT &)
protected:
    ~AsKeyStorage();
    // TODO Value: its type differs between instantiations, such as BSCurrent::Action *
private:
    T Key;
};

}  // namespace HandleDetail
