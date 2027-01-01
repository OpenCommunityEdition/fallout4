#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiNode;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
namespace NVFlex { class DebrisInstanceGroup; class DebrisInstanceManager; template <class T> struct SingletonSDMOpShared; }

namespace NVFlex {

template <class T>
struct SingletonSDMOpShared {
    // TODO SingletonSDMOpShared: DEPENDENT SingletonSDMOpShared(const NVFlex::SingletonSDMOpShared<T> &)
    // TODO SingletonSDMOpShared: DEPENDENT SingletonSDMOpShared()
    // TODO ~SingletonSDMOpShared: DEPENDENT ~SingletonSDMOpShared()
    static T * Create();
    // TODO Destroy: DEPENDENT Destroy(T *)
private:
    const NVFlex::SingletonSDMOpShared<T> & operator=(const NVFlex::SingletonSDMOpShared<T> &);
    static NiPointer<T> s_instance;
};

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
