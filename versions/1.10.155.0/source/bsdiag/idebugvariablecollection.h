#pragma once
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class IDebugVariableCollection;
class IDebugVariableCollectionManager;

class IDebugVariableCollection {
public:
    virtual ~IDebugVariableCollection() {}
    virtual void SetName(const BSFixedString &) = 0;
    virtual const BSFixedString &QName() const = 0;
    virtual void Expand() = 0;
    virtual void Collapse() = 0;
    virtual bool IsExpanded() const = 0;
    virtual unsigned int AddVariable(const BSFixedString &, const BSFixedString &) = 0;
    virtual void RemoveVariable(const BSFixedString &) = 0;
    virtual void MoveVariable(const BSFixedString &, unsigned int) = 0;
    virtual void MoveVariable(unsigned int, unsigned int) = 0;
    virtual void SetEnable(const BSFixedString &, bool) = 0;
    virtual void Notify(unsigned int) = 0;
    virtual void StartGroup() = 0;
    virtual void EndGroup() = 0;

    template <class T>
    bool UpdateVariable(const BSFixedString &arName, const T &arValue) const {
        return DoUpdateVariable(arName, &arValue, sizeof(T));
    }

private:
    virtual bool DoUpdateVariable(const BSFixedString &, const void *, unsigned int) const = 0;
    virtual void DoIncRef() = 0;
    virtual unsigned int DoDecRef() = 0;
protected:
    IDebugVariableCollection() {}
public:
    void IncRef() { DoIncRef(); }
    unsigned int DecRef() { return DoDecRef(); }
};

class IDebugVariableCollectionManager : public BSTSingletonExplicit<IDebugVariableCollectionManager> {
public:
    virtual ~IDebugVariableCollectionManager() {}
    virtual bool AddCollection(BSTSmartPointer<IDebugVariableCollection> &) = 0;
    virtual void RemoveCollection(const BSTSmartPointer<IDebugVariableCollection> &) = 0;
};
