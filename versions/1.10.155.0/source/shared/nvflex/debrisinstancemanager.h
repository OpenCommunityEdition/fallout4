#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiNode;
template <class T, class U> struct BSTDefaultScatterTable;
namespace NVFlex { class DebrisInstanceGroup; class DebrisInstanceManager; template <class T> struct SingletonSDMOpShared; }

namespace NVFlex {

// Creates a singleton that others may keep alive by its reference count.
template <class T>
struct SingletonSDMOpShared {
    SingletonSDMOpShared() {}
    ~SingletonSDMOpShared() {}

    static T *Create() {
        s_instance = new T;
        return s_instance;
    }

    static void Destroy(T *p) {
        if (s_instance == p)
            s_instance = 0;
    }
private:
    SingletonSDMOpShared(const SingletonSDMOpShared<T> &);
    const SingletonSDMOpShared<T> &operator=(const SingletonSDMOpShared<T> &);
    static NiPointer<T> s_instance;
};

template <class T>
NiPointer<T> SingletonSDMOpShared<T>::s_instance;

class DebrisInstanceManager : public BSTSingletonSDM<NVFlex::DebrisInstanceManager, NVFlex::SingletonSDMOpShared>, public NiRefObject {
public:
    typedef BSTHashMap<unsigned __int64, NiPointer<NVFlex::DebrisInstanceGroup>, BSTDefaultScatterTable> InstanceGroupMap;
private:
    DebrisInstanceManager(const NVFlex::DebrisInstanceManager &);
public:
    DebrisInstanceManager();
    virtual ~DebrisInstanceManager();
    void Reset();
    void AddDebrisInstance(NiAVObject * node);
    void RemoveDebrisInstance(NiAVObject * obj);
private:
    NVFlex::DebrisInstanceManager & operator=(const NVFlex::DebrisInstanceManager &);
    NiPointer<NiNode> m_debrisNode;  // 0x18
    BSTHashMap<unsigned __int64, NiPointer<NVFlex::DebrisInstanceGroup>, BSTDefaultScatterTable> m_instanceGroups;  // 0x20
};

}  // namespace NVFlex
