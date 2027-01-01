#pragma once

#include "scaleform/kernel/sf_refcount.h"
namespace Scaleform { class RefCountImpl; }
namespace Scaleform { namespace Render { class State; class StateBag; class StateData; }}

namespace Scaleform {

namespace Render {

enum StateType {
    State_None,
    State_BlendMode,
    State_Scale9,
    State_Filter,
    State_MaskNode,
    State_ViewMatrix3D,
    State_ProjectionMatrix3D,
    State_UserData,
    State_OrigScale9Parent,
    State_Internal_MaskOwner,
    State_OrigNodeBounds,
    State_Type_Count,
};

class StateData {
public:
    class Interface {
    public:
        enum RefBehaviour {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly,
        };
        virtual ~Interface() { }
        virtual void AddRef(void *, Scaleform::Render::StateData::Interface::RefBehaviour) = 0;
        virtual void Release(void *, Scaleform::Render::StateData::Interface::RefBehaviour) = 0;
    private:
        Scaleform::Render::StateData::Interface * getThis() { return this; }
    public:
        Interface(Scaleform::Render::StateType);
        Scaleform::Render::StateType GetType() const { return Type; }
        static Scaleform::Render::StateData::Interface * FromStateType(Scaleform::Render::StateType);
    private:
        Scaleform::Render::StateType Type;  // 0x8
    };
    class Interface_Value : public Scaleform::Render::StateData::Interface {
    public:
        Interface_Value(StateType stateType) : Interface(stateType) { }
        virtual void AddRef(void *, RefBehaviour) { }
        virtual void Release(void *, RefBehaviour) { }
    };
    class Interface_RefCountImpl : public Scaleform::Render::StateData::Interface {
    public:
        Interface_RefCountImpl(StateType stateType) : Interface(stateType) { }
        virtual void AddRef(void *pdata, RefBehaviour) { ((RefCountImpl *)pdata)->AddRef(); }
        virtual void Release(void *pdata, RefBehaviour rb) {
            if (rb != Ref_ReleaseTreeNodeOnly)
                ((RefCountImpl *)pdata)->Release();
        }
    };
    struct ArrayData {
        void AddRef();
        void Release(unsigned __int64);
        Scaleform::Render::State * GetStates();
        volatile int RefCount;  // 0x0
    };
    friend class State;
    friend class StateBag;

private:
    ~StateData() { }
public:
    static void InitDefaultStates_ForceLink();

        // A bag holds nothing, one state, or an array of states. Bit 0 of pInterface is set for a single state; otherwise ArraySize is the
        // size of the array times 2.
protected:
    StateData(const Scaleform::Render::StateData &);
    StateData(Scaleform::Render::StateData::Interface *apInterface, void *apBuffer) : pInterface(apInterface), pData(apBuffer) {}
    Interface *getInterface() const { return (Interface *)((UPInt)pInterface & ~(UPInt)1); }
    Scaleform::Render::StateData::Interface * getInterface_Unsafe() const { return pInterface; }
    void initSingleItem(Interface *pi, void *pdata) {
        pInterface = (Interface *)((UPInt)pi | 1);
        pData = pdata;
    }
    void initArrayItem(Scaleform::Render::StateData::Interface *apInterface, void *apBuffer) {
        pInterface = apInterface;
        pData = apBuffer;
    }
    void initArray(Scaleform::Render::StateData::ArrayData *apArrayData, unsigned __int64 aiValue) {
        pData = apArrayData;
        pInterface = reinterpret_cast<Scaleform::Render::StateData::Interface *>(aiValue * 2);
    }
    bool isEmpty() const { return !pInterface; }
    bool isSingleItem() const { return (ArraySize & 1) != 0; }
    UPInt getArraySize() const { return ArraySize >> 1; }
    void addRefBag_NotEmpty() const;
    void destroyBag_NotEmpty();
    void assignBag(const Scaleform::Render::StateData &);
    union {
        Scaleform::Render::StateData::Interface * pInterface;  // 0x0
        unsigned __int64 ArraySize;  // 0x0
    };
    union {
        void * pData;  // 0x8
        unsigned __int64 DataValue;  // 0x8
        Scaleform::Render::StateData::ArrayData * pArray;  // 0x8
    };
};

class State : public Scaleform::Render::StateData {
public:
    enum NoAddRefType {
        NoAddRef,
    };
    Interface *GetInterface() const { return getInterface(); }
    void * GetData() const { return pData; }
    StateType GetType() const {
        Interface *pi = getInterface();
        return pi ? pi->GetType() : State_None;
    }
    State(const Scaleform::Render::State &);
    State(Interface *pi, void *pdata) : StateData(pi, pdata) {
        if (pi)
            pi->AddRef(pdata, Interface::Ref_All);
    }
    State(Interface *pi, void *pdata, NoAddRefType) : StateData(pi, pdata) { }
    ~State() {
        if (pInterface)
            pInterface->Release(pData, Interface::Ref_All);
    }
};

class StateBag : private Scaleform::Render::StateData {
public:
    StateBag(const Scaleform::Render::StateBag &);
    StateBag() : Scaleform::Render::StateData(0, 0) {}
    ~StateBag() {
        if (!isEmpty())
            destroyBag_NotEmpty();
    }
    void operator=(const StateBag &src) {
        if (ArraySize | src.ArraySize)
            assignBag(src);
    }
    const State *GetState(StateType state) const;
    template <class S>
    const S *GetState() const { return (const S *)GetState(S::GetType_Static()); }

    void SetStateVoid(Scaleform::Render::StateData::Interface *, void *);
    void SetState(const State &state) { SetStateVoid(state.GetInterface(), state.GetData()); }
    void SetState(Scaleform::Render::StateData::Interface *apInterface, Scaleform::RefCountImpl *apRefCountImpl) {
        SetStateVoid(apInterface, apRefCountImpl);
    }
    bool RemoveState(Scaleform::Render::StateType);
    bool IsEmpty() const { return !pInterface; }
    UPInt GetSize() const { return isSingleItem() ? 1 : getArraySize(); }
    const Scaleform::Render::State & GetAt(unsigned __int64) const;
    const Scaleform::Render::State & operator[](unsigned __int64) const;
    void ReleaseNodes() const;
protected:
    Scaleform::Render::StateData::ArrayData * allocData(Scaleform::Render::State *, unsigned __int64, unsigned __int64);
    Scaleform::Render::StateData::ArrayData * allocData2(Scaleform::Render::State *, unsigned __int64, Scaleform::Render::State *, unsigned __int64);
    static void copyArrayAddRef(Scaleform::Render::State *, Scaleform::Render::State *, unsigned __int64);
    const State *toState() const { return (const State *)this; }
    State *toState() { return (State *)this; }
};

}  // namespace Render

}  // namespace Scaleform
