#pragma once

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
        virtual ~Interface();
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
        Interface_Value(Scaleform::Render::StateType);
        virtual void AddRef(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
        virtual void Release(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
    };
    class Interface_RefCountImpl : public Scaleform::Render::StateData::Interface {
    public:
        Interface_RefCountImpl(Scaleform::Render::StateType);
        virtual void AddRef(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
        virtual void Release(void *, Scaleform::Render::StateData::Interface::RefBehaviour);
    };
    struct ArrayData {
        void AddRef();
        void Release(unsigned __int64);
        Scaleform::Render::State * GetStates();
        volatile int RefCount;  // 0x0
    };
private:
    ~StateData() {}
public:
    static void InitDefaultStates_ForceLink();
protected:
    StateData(const Scaleform::Render::StateData &);
    StateData(Scaleform::Render::StateData::Interface *apInterface, void *apBuffer) : pInterface(apInterface), pData(apBuffer) {}
    Scaleform::Render::StateData::Interface * getInterface() const;
    Scaleform::Render::StateData::Interface * getInterface_Unsafe() const { return pInterface; }
    void initSingleItem(Scaleform::Render::StateData::Interface *, void *);
    void initArrayItem(Scaleform::Render::StateData::Interface *apInterface, void *apBuffer) {
        pInterface = apInterface;
        pData = apBuffer;
    }
    void initArray(Scaleform::Render::StateData::ArrayData *apArrayData, unsigned __int64 aiValue) {
        pData = apArrayData;
        pInterface = reinterpret_cast<Scaleform::Render::StateData::Interface *>(aiValue * 2);
    }
    bool isEmpty() const { return !pInterface; }
    bool isSingleItem() const;
    unsigned __int64 getArraySize() const;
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
    Scaleform::Render::StateData::Interface * GetInterface() const;
    void * GetData() const { return pData; }
    Scaleform::Render::StateType GetType() const;
    State(const Scaleform::Render::State &);
    State(Scaleform::Render::StateData::Interface *, void *);
    State(Scaleform::Render::StateData::Interface *, void *, Scaleform::Render::State::NoAddRefType);
    ~State();
};

class StateBag : private Scaleform::Render::StateData {
public:
    StateBag(const Scaleform::Render::StateBag &);
    StateBag() : Scaleform::Render::StateData(0, 0) {}
    ~StateBag();
    void operator=(const Scaleform::Render::StateBag &);
    const Scaleform::Render::State * GetState(Scaleform::Render::StateType) const;
    void SetStateVoid(Scaleform::Render::StateData::Interface *, void *);
    void SetState(const Scaleform::Render::State &);
    void SetState(Scaleform::Render::StateData::Interface *apInterface, Scaleform::RefCountImpl *apRefCountImpl) {
        SetStateVoid(apInterface, apRefCountImpl);
    }
    bool RemoveState(Scaleform::Render::StateType);
    bool IsEmpty() const { return !pInterface; }
    unsigned __int64 GetSize() const;
    const Scaleform::Render::State & GetAt(unsigned __int64) const;
    const Scaleform::Render::State & operator[](unsigned __int64) const;
    void ReleaseNodes() const;
protected:
    Scaleform::Render::StateData::ArrayData * allocData(Scaleform::Render::State *, unsigned __int64, unsigned __int64);
    Scaleform::Render::StateData::ArrayData * allocData2(Scaleform::Render::State *, unsigned __int64, Scaleform::Render::State *, unsigned __int64);
    static void copyArrayAddRef(Scaleform::Render::State *, Scaleform::Render::State *, unsigned __int64);
    const Scaleform::Render::State * toState() const;
    Scaleform::Render::State * toState();
};

}  // namespace Render

}  // namespace Scaleform
