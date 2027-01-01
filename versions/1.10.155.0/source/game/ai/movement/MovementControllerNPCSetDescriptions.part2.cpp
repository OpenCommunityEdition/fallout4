#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f31830
// ActiveSetForMotionDrivenFlightActorDescription::ActiveSetForMotionDrivenFlightActorDescription   movementcontrollernpcsetdescriptions.cpp:213
namespace f4m_140f31840 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c62ea8[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown140f31840Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 4>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f31840StringArray {
public:
    Unknown140f31840StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f31840StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f31840Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[4];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(bool abValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(bool abValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f31840StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f31840DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f31840DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f31840DescriptionArray {
public:
    Unknown140f31840DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f31840DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f31840DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f31840DescriptionArray<8> Arbiters;
    Unknown140f31840DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenFlightActorDescription;

extern ActiveSetForMotionDrivenFlightActorDescription* DAT_145ac6138;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentStorePlannerOutput {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementAgentPathFollowerFlight {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentAngleGain {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentDirectionPassThrough {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor in motion-driven flight.  src: PC_PDB_2019 ActiveSetForMotionDrivenFlightActorDescription
class ActiveSetForMotionDrivenFlightActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription> {
public:
    ActiveSetForMotionDrivenFlightActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6138 = static_cast<ActiveSetForMotionDrivenFlightActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f31840
ActiveSetForMotionDrivenFlightActorDescription::ActiveSetForMotionDrivenFlightActorDescription()
{
    Unknown140f31840StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentStorePlannerOutput::QClassAgentType());
    handlerAgentOrder.Add(MovementAgentPathFollowerFlight::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentAngleGain::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentDirectionPassThrough::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentAngleGain::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectionPassThrough::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementAgentPathFollowerFlight::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentStorePlannerOutput::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f31840

// @f4 0x140f32a90
// ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription::ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription   movementcontrollernpcsetdescriptions.cpp:338
namespace f4m_140f32aa0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c6ca70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown140f32aa0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f32aa0StringArray {
public:
    Unknown140f32aa0StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f32aa0StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f32aa0Functor functor;
        functor.vtable = DAT_142c6ca70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f32aa0StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f32aa0DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f32aa0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f32aa0DescriptionArray {
public:
    Unknown140f32aa0DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f32aa0DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f32aa0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f32aa0DescriptionArray<8> Arbiters;
    Unknown140f32aa0DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription;

extern ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription* DAT_145ac6158;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementTweenerAgentTargetPosAndVel {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of a graph-driven, animation-driven actor with player controls.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription
class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::BSTSingletonExplicit()
{
    DAT_145ac6158 = static_cast<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription*>(this);
}

// src: PC_PDB_2019 0x140f32aa0
ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription::ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription()
{
    Unknown140f32aa0StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 2u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementTweenerAgentTargetPosAndVel::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementStateTweener::QClassAgentType(), PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementStateTweener::QClassAgentType(), EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f32aa0

// @f4 0x140f32e60
// ActiveSetForNodeFollowingActorDescription::ActiveSetForNodeFollowingActorDescription   movementcontrollernpcsetdescriptions.cpp:365
namespace f4m_140f32e70 {
// src: PC_PDB_2019 0x140f32e70

void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray()
    {
        this->uiAllocSize = 0;
        this->uiUsingInternalBuffer = 1;
        BSTArrayBase_ctor(this);
    }
    ~BSTSmallArray()
    {
        if (this->uiUsingInternalBuffer || this->Data.pHeap) {
            T* pItems = data();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* data() const { return this->uiUsingInternalBuffer ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
    const T& operator[](uint32_t auiIndex) const { return data()[auiIndex]; }
};

template <uint32_t BufferSize>
struct MovementSmallArrayPart {
    MovementSmallArrayPart()
    {
        uiAllocSize = 0x80000000;
        BSTArrayBase_ctor(&array);
    }

    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
    BSTArrayBase array;
};

class BSPathingStreamWrite {
public:
    virtual bool WriteString(const BSFixedString& arValue) = 0;
    virtual bool WriteFloat(float afValue) = 0;
    virtual bool WriteSlot2() = 0;
    virtual bool WriteSlot3() = 0;
    virtual bool WriteUInt32(uint32_t auiValue) = 0;

    template <class T>
    bool Write(const T& arValue);
};

namespace BSPathingStream {
template <class T>
struct Trait;

template <class T, uint32_t N>
struct Trait<BSTSmallArray<T, N> > {
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmallArray<T, N>& arArray)
    {
        uint32_t uiCount = arArray.size;
        arStream.WriteUInt32(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i)
            arStream.WriteString(arArray[i]);
        return true;
    }
};
}

template <class T>
bool BSPathingStreamWrite::Write(const T& arValue)
{
    return BSPathingStream::Trait<T>::Write(*this, arValue);
}

class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiSize) : pBuffer(apBuffer), pCurrent(apBuffer), uiSize(auiSize) {}

    virtual bool WriteString(const BSFixedString& arValue);
    virtual bool WriteFloat(float afValue);
    virtual bool WriteSlot2();
    virtual bool WriteSlot3();
    virtual bool WriteUInt32(uint32_t auiValue);

    char* pBuffer;
    char* pCurrent;
    uint32_t uiSize;
};

class MovementPathManagerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementPlannerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementHandlerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementPostUpdateArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementTweenerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementTweenerAgentNodeFollower { public: static const BSFixedString& QClassAgentType(); };

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arType, const BSFixedString& arName, const char (&arInitData)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arType, const BSFixedString& arName, const char (&arInitData)[N]);

    MovementSmallArrayPart<0x100> Arbiters;
    MovementSmallArrayPart<0x400> Agents;
};

class ActiveSetForNodeFollowingActorDescription;
extern ActiveSetForNodeFollowingActorDescription* DAT_145ac6160;

template <class T>
class BSTSingletonExplicit {
public:
    BSTSingletonExplicit() { DAT_145ac6160 = static_cast<T*>(this); }
};

class ActiveSetForNodeFollowingActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription> {
public:
    ActiveSetForNodeFollowingActorDescription();

    char HandlerInitBuffer[256];
};

ActiveSetForNodeFollowingActorDescription::ActiveSetForNodeFollowingActorDescription()
{
    BSTSmallArray<BSFixedString, 1> handlerAgentOrder;
    BSPathingStreamSimpleBufferWrite(HandlerInitBuffer, sizeof(HandlerInitBuffer)).Write(handlerAgentOrder);
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementTweenerAgentNodeFollower::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f32e70

// @f4 0x140f33080
// ActiveSetForDirectControlActorDescription::ActiveSetForDirectControlActorDescription   movementcontrollernpcsetdescriptions.cpp:382
namespace f4m_140f33090 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140f33090Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 1>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f33090StringArray {
public:
    Unknown140f33090StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f33090StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f33090Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    void* pData;
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f33090StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}
// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f33090DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f33090DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f33090DescriptionArray {
public:
    Unknown140f33090DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f33090DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f33090DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f33090DescriptionArray<8> Arbiters;
    Unknown140f33090DescriptionArray<32> Agents;
};

class ActiveSetForDirectControlActorDescription;

extern ActiveSetForDirectControlActorDescription* DAT_145ac6168;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor under direct control.  src: PC_PDB_2019 ActiveSetForDirectControlActorDescription
class ActiveSetForDirectControlActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForDirectControlActorDescription> {
public:
    ActiveSetForDirectControlActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6168 = static_cast<ActiveSetForDirectControlActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33090
ActiveSetForDirectControlActorDescription::ActiveSetForDirectControlActorDescription()
{
    Unknown140f33090StringArray handlers;
    handlers.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlers);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f33090

// @f4 0x140f33740
// ActiveSetForMotionDrivenControlsActorDescription::ActiveSetForMotionDrivenControlsActorDescription   movementcontrollernpcsetdescriptions.cpp:427
namespace f4m_140f33750 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140f33750Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f33750StringArray {
public:
    Unknown140f33750StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f33750StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f33750Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f33750StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f33750DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f33750DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f33750DescriptionArray {
public:
    Unknown140f33750DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f33750DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f33750DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f33750DescriptionArray<8> Arbiters;
    Unknown140f33750DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenControlsActorDescription;

extern ActiveSetForMotionDrivenControlsActorDescription* DAT_145ac6178;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor driven by motion and the player's controls.
// src: PC_PDB_2019 ActiveSetForMotionDrivenControlsActorDescription
class ActiveSetForMotionDrivenControlsActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription> {
public:
    ActiveSetForMotionDrivenControlsActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6178 = static_cast<ActiveSetForMotionDrivenControlsActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33750
ActiveSetForMotionDrivenControlsActorDescription::ActiveSetForMotionDrivenControlsActorDescription()
{
    Unknown140f33750StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 0u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f33750

// @f4 0x140f33a50
// ActiveSetForMotionDrivenControlsWithTweenerActorDescription::ActiveSetForMotionDrivenControlsWithTweenerActorDescription   movementcontrollernpcsetdescriptions.cpp:449
namespace f4m_140f33a60 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140f33a60Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f33a60StringArray {
public:
    Unknown140f33a60StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f33a60StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f33a60Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f33a60StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f33a60DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f33a60DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f33a60DescriptionArray {
public:
    Unknown140f33a60DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f33a60DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f33a60DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f33a60DescriptionArray<8> Arbiters;
    Unknown140f33a60DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenControlsWithTweenerActorDescription;

extern ActiveSetForMotionDrivenControlsWithTweenerActorDescription* DAT_145ac6180;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementTweenerAgentFixedDelta {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor driven by motion and the player's controls, with a fixed-step tweener.
// src: PC_PDB_2019 ActiveSetForMotionDrivenControlsWithTweenerActorDescription
class ActiveSetForMotionDrivenControlsWithTweenerActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription> {
public:
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6180 = static_cast<ActiveSetForMotionDrivenControlsWithTweenerActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33a60
ActiveSetForMotionDrivenControlsWithTweenerActorDescription::ActiveSetForMotionDrivenControlsWithTweenerActorDescription()
{
    Unknown140f33a60StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 0u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementTweenerAgentFixedDelta::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f33a60

// @f4 0x140f349e0
// ActiveSetForAnimationDrivenAllowControlsRotationActorDescription::ActiveSetForAnimationDrivenAllowControlsRotationActorDescription   movementcontrollernpcsetdescriptions.cpp:552
namespace f4m_140f349f0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c6ca70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown140f349f0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f349f0StringArray {
public:
    Unknown140f349f0StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f349f0StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f349f0Functor functor;
        functor.vtable = DAT_142c6ca70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f349f0StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f349f0DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f349f0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f349f0DescriptionArray {
public:
    Unknown140f349f0DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f349f0DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f349f0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f349f0DescriptionArray<8> Arbiters;
    Unknown140f349f0DescriptionArray<32> Agents;
};

class ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

extern ActiveSetForAnimationDrivenAllowControlsRotationActorDescription* DAT_145ac6198;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an animation-driven actor whose rotation follows the player's controls.
// src: PC_PDB_2019 ActiveSetForAnimationDrivenAllowControlsRotationActorDescription
class ActiveSetForAnimationDrivenAllowControlsRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6198 = static_cast<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f349f0
ActiveSetForAnimationDrivenAllowControlsRotationActorDescription::ActiveSetForAnimationDrivenAllowControlsRotationActorDescription()
{
    Unknown140f349f0StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 1u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementStateTweener::QClassAgentType(), PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f349f0

// @f4 0x140f34d90
// ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription   movementcontrollernpcsetdescriptions.cpp:577
namespace f4m_140f34da0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c6ca70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown140f34da0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f34da0StringArray {
public:
    Unknown140f34da0StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f34da0StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f34da0Functor functor;
        functor.vtable = DAT_142c6ca70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f34da0StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f34da0DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f34da0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f34da0DescriptionArray {
public:
    Unknown140f34da0DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f34da0DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f34da0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f34da0DescriptionArray<8> Arbiters;
    Unknown140f34da0DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription;

extern ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription* DAT_145ac61a0;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of a graph-driven, animation-driven actor whose rotation follows the player's controls.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription
class ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac61a0 = static_cast<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f34da0
ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription()
{
    Unknown140f34da0StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 1u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementStateTweener::QClassAgentType(), PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f34da0

// @f4 0x140f35140
// ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription   movementcontrollernpcsetdescriptions.cpp:602
namespace f4m_140f35150 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140f35150Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f35150StringArray {
public:
    Unknown140f35150StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f35150StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f35150Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f35150StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f35150DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f35150DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f35150DescriptionArray {
public:
    Unknown140f35150DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f35150DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f35150DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f35150DescriptionArray<8> Arbiters;
    Unknown140f35150DescriptionArray<32> Agents;
};

class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription;

extern ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription* DAT_145ac61a8;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an animation-driven actor that allows direct control of its rotation.
// src: PC_PDB_2019 ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription
class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac61a8 = static_cast<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f35150
ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription()
{
    Unknown140f35150StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementStateTweener::QClassAgentType(), EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f35150

// @f4 0x140f35450
// ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription   movementcontrollernpcsetdescriptions.cpp:622
namespace f4m_140f35460 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140f35460Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f35460StringArray {
public:
    Unknown140f35460StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f35460StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f35460Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[2];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f35460StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f35460DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f35460DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f35460DescriptionArray {
public:
    Unknown140f35460DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f35460DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f35460DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f35460DescriptionArray<8> Arbiters;
    Unknown140f35460DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription;

extern ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription* DAT_145ac61b0;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of a graph-driven, animation-driven actor that allows direct control of its rotation.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription
class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac61b0 = static_cast<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f35460
ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription()
{
    Unknown140f35460StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementStateTweener::QClassAgentType(), EmptyInitBuffer);
    AddAgent(MovementStateTweener::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
}
}   // namespace f4m_140f35460

// @f4 0x140f358e0
// ActiveSetForStaticPathDescription::ActiveSetForStaticPathDescription   movementcontrollernpcsetdescriptions.cpp:662
namespace f4m_140f358f0 {

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c6ca70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown140f358f0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f358f0StringArray {
public:
    Unknown140f358f0StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown140f358f0StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f358f0Functor functor;
        functor.vtable = DAT_142c6ca70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(bool abValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(bool abValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f358f0StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one value to a pathing stream.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
template <class T>
inline bool WriteValue(BSPathingStreamWrite& arStream, T aValue)
{
    return arStream.DoWrite(aValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f358f0DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f358f0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f358f0DescriptionArray {
public:
    Unknown140f358f0DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    Unknown140f358f0DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f358f0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f358f0DescriptionArray<8> Arbiters;
    Unknown140f358f0DescriptionArray<32> Agents;
};

class ActiveSetForStaticPathDescription;

extern ActiveSetForStaticPathDescription* DAT_145ac61c8;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementAgentPathFollowerStandard {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentStairsHelper {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentStandard {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[4];

// The movement controller set of an actor following a static path.  src: PC_PDB_2019 ActiveSetForStaticPathDescription
class ActiveSetForStaticPathDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForStaticPathDescription> {
public:
    ActiveSetForStaticPathDescription();

    char HandlerInitBuffer[256];
    char PathFollowerInitBuffer[8];
    char MovementHandlerStandardBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForStaticPathDescription>::BSTSingletonExplicit()
{
    DAT_145ac61c8 = static_cast<ActiveSetForStaticPathDescription*>(this);
}

// src: PC_PDB_2019 0x140f358f0
ActiveSetForStaticPathDescription::ActiveSetForStaticPathDescription()
{
    Unknown140f358f0StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementAgentPathFollowerStandard::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentStairsHelper::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentStandard::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PathFollowerInitBuffer, sizeof(PathFollowerInitBuffer));
        WriteValue(stream, 0u);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(MovementHandlerStandardBuffer, sizeof(MovementHandlerStandardBuffer));
        WriteValue(stream, true);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementAgentPathFollowerStandard::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, PathFollowerInitBuffer);
    AddAgent(MovementHandlerAgentStairsHelper::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    AddAgent(MovementHandlerAgentStandard::QClassAgentType(), MovementManager_CurrentMovementStateInterfaceName, MovementHandlerStandardBuffer);
}
}   // namespace f4m_140f358f0

// @f4 0x140f35dc0
// MovementControllerActiveSetDescription::AddAgent<4>   movementcontrollerdescription.h:123
namespace f4m_140f35dd0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c58b88[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown140f35dd0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown140f35dd0Description {
    Unknown140f35dd0Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown140f35dd0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 32-entry (1024-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown140f35dd0Array {
public:
    Unknown140f35dd0Description* GetData()
    {
        Unknown140f35dd0Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f35dd0Description*>(local);
        } else {
            pData = static_cast<Unknown140f35dd0Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown140f35dd0Description& item)
    {
        Unknown140f35dd0Functor functor;
        functor.vtable = DAT_142c58b88;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f35dd0Description));
        functor.vtable = DAT_142c496c8;
        new (GetData() + index) Unknown140f35dd0Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown140f35dd0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an agent with a 4-byte init buffer.  src: PC_PDB_2019 0x140f35dd0 (AddAgent<4>)
    void MovementControllerActiveSetDescription_AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown140f35dd0Array<8> Arbiters;
    Unknown140f35dd0Array<32> Agents;
};

void MovementControllerActiveSetDescription::MovementControllerActiveSetDescription_AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Agents.Add(Unknown140f35dd0Description(arIdentifier, arMovementState, apInitBuffer, 4));
}
}   // namespace f4m_140f35dd0

// @f4 0x140f35eb0
// MovementControllerActiveSetDescription::AddAgent<8>   movementcontrollerdescription.h:123
namespace f4m_140f35ec0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c58b88[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown140f35ec0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown140f35ec0Description {
    Unknown140f35ec0Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown140f35ec0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 32-entry (1024-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown140f35ec0Array {
public:
    Unknown140f35ec0Description* GetData()
    {
        Unknown140f35ec0Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f35ec0Description*>(local);
        } else {
            pData = static_cast<Unknown140f35ec0Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown140f35ec0Description& item)
    {
        Unknown140f35ec0Functor functor;
        functor.vtable = DAT_142c58b88;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f35ec0Description));
        functor.vtable = DAT_142c496c8;
        new (GetData() + index) Unknown140f35ec0Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown140f35ec0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an agent with an 8-byte init buffer.  src: PC_PDB_2019 0x140f35ec0 (AddAgent<8>)
    void MovementControllerActiveSetDescription_AddAgent_2(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown140f35ec0Array<8> Arbiters;
    Unknown140f35ec0Array<32> Agents;
};

void MovementControllerActiveSetDescription::MovementControllerActiveSetDescription_AddAgent_2(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Agents.Add(Unknown140f35ec0Description(arIdentifier, arMovementState, apInitBuffer, 8));
}
}   // namespace f4m_140f35ec0

// @f4 0x140f35fa0
// MovementControllerActiveSetDescription::AddArbiter<4>   movementcontrollerdescription.h:113
namespace f4m_140f35fb0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d47ad8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >, its vtable set by hand.
struct Unknown140f35fb0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown140f35fb0Description {
    Unknown140f35fb0Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown140f35fb0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 8-entry (256-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown140f35fb0Array {
public:
    Unknown140f35fb0Description* GetData()
    {
        Unknown140f35fb0Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f35fb0Description*>(local);
        } else {
            pData = static_cast<Unknown140f35fb0Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown140f35fb0Description& item)
    {
        Unknown140f35fb0Functor functor;
        functor.vtable = DAT_142d47ad8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f35fb0Description));
        functor.vtable = DAT_142c496c8;
        new (GetData() + index) Unknown140f35fb0Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown140f35fb0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an arbiter with a 4-byte init buffer.  src: PC_PDB_2019 0x140f35fb0 (AddArbiter<4>)
    void MovementControllerActiveSetDescription_AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown140f35fb0Array<8> Arbiters;
    Unknown140f35fb0Array<32> Agents;
};

void MovementControllerActiveSetDescription::MovementControllerActiveSetDescription_AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Arbiters.Add(Unknown140f35fb0Description(arIdentifier, arMovementState, apInitBuffer, 4));
}
}   // namespace f4m_140f35fb0

// @f4 0x140f36090
// MovementControllerActiveSetDescription::AddArbiter<256>   movementcontrollerdescription.h:113
namespace f4m_140f360a0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d47ad8[];
extern const void* DAT_142c496c8[];

// A pooled string.  src: f4decomp_symbols.json (BSFixedString copy constructor and destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* pString;
};

// The allocator of a BSTSmallArray with room for 256 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator<256>)
struct Unknown140f360a0Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[32];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>, its vtable set by hand.
struct Unknown140f360a0Functor {
    const void* const* vtable;
    Unknown140f360a0Allocator* allocator;
};

// A BSTSmallArray of items with room for 256 bytes in place.  src: PC_PDB_2019 MovementControllerActiveSetDescription
template <class T>
class Unknown140f360a0SmallArray {
public:
    T* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<T*>(items);
    }

    void Add(const T& item)
    {
        Unknown140f360a0Functor functor;
        functor.vtable = DAT_142d47ad8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(T));
        functor.vtable = DAT_142c496c8;
        new (Data() + index) T(item);
    }

    Unknown140f360a0Allocator allocator;
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
    class Description {
    public:
        Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize) :
            Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
        {
        }

        BSFixedString Identifier;
        BSFixedString MovementState;
        const char* pInitBuffer;
        uint32_t uiInitBufferSize;
    };

    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N])
    {
        Arbiters.Add(Description(arIdentifier, arMovementState, apInitBuffer, N));
    }

    Unknown140f360a0SmallArray<Description> Arbiters;
};

// src: PC_PDB_2019 0x140f360a0
template void MovementControllerActiveSetDescription::AddArbiter<256>(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[256]);
}   // namespace f4m_140f360a0

// @f4 0x140f36f70
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::Add   bstarray.inl:602
namespace f4m_140f36f80 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d47ad8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >, its vtable set by hand.
struct Unknown140f36f80Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller description: two names and two values.  src: PC_PDB_2019 0x140f36f80
struct Unknown140f36f80Description {
    Unknown140f36f80Description(Unknown140f36f80Description&& other)
        : first(other.first), second(other.second), value(other.value), extra(other.extra)
    {
    }

    BSFixedString first;
    BSFixedString second;
    uint64_t value;
    uint32_t extra;
};

// A BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >.
// src: PC_PDB_2019 0x140f36f80
class Unknown140f36f80Array {
public:
    Unknown140f36f80Description* GetData()
    {
        Unknown140f36f80Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f36f80Description*>(&local);
        } else {
            pData = static_cast<Unknown140f36f80Description*>(heap);
        }
        return pData;
    }

    // Adds amValue at the end; returns its index.  src: PC_PDB_2019 0x140f36f80
    uint32_t BSTArray_Add(Unknown140f36f80Description&& amValue);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[256];
    };
    BSTArrayBase base;
};

uint32_t Unknown140f36f80Array::BSTArray_Add(Unknown140f36f80Description&& amValue)
{
    Unknown140f36f80Functor functor;
    functor.vtable = DAT_142d47ad8;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f36f80Description));
    functor.vtable = DAT_142c496c8;
    new (GetData() + index) Unknown140f36f80Description(static_cast<Unknown140f36f80Description&&>(amValue));
    return index;
}
}   // namespace f4m_140f36f80

// @f4 0x140f37020
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >::Add   bstarray.inl:602
namespace f4m_140f37030 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c58b88[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown140f37030Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller description: two names and two values.  src: PC_PDB_2019 0x140f37030
struct Unknown140f37030Description {
    Unknown140f37030Description(Unknown140f37030Description&& other)
        : first(other.first), second(other.second), value(other.value), extra(other.extra)
    {
    }

    BSFixedString first;
    BSFixedString second;
    uint64_t value;
    uint32_t extra;
};

// A BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >.
// src: PC_PDB_2019 0x140f37030
class Unknown140f37030Array {
public:
    Unknown140f37030Description* GetData()
    {
        Unknown140f37030Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f37030Description*>(&local);
        } else {
            pData = static_cast<Unknown140f37030Description*>(heap);
        }
        return pData;
    }

    // Adds amValue at the end; returns its index.  src: PC_PDB_2019 0x140f37030
    uint32_t BSTArray_Add_2(Unknown140f37030Description&& amValue);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[1024];
    };
    BSTArrayBase base;
};

uint32_t Unknown140f37030Array::BSTArray_Add_2(Unknown140f37030Description&& amValue)
{
    Unknown140f37030Functor functor;
    functor.vtable = DAT_142c58b88;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f37030Description));
    functor.vtable = DAT_142c496c8;
    new (GetData() + index) Unknown140f37030Description(static_cast<Unknown140f37030Description&&>(amValue));
    return index;
}
}   // namespace f4m_140f37030

// @f4 0x140f370d0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >::Add   bstarray.inl:584
namespace f4m_140f370e0 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<16 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140f370e0
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16 >>::Add(const BSFixedString& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c52e70;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(value);
    }
    return index;
}
}   // namespace f4m_140f370e0

// @f4 0x140f37310
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::Add   bstarray.inl:584
namespace f4m_140f37320 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d00198[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<64 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140f37320
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64 >>::Add(const BSFixedString& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142d00198;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(value);
    }
    return index;
}
}   // namespace f4m_140f37320
