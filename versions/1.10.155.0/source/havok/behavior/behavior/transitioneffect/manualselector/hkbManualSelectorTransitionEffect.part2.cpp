#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141eeec90
// hkbManualSelectorTransitionEffect::selectCurrentTransitionEffect   hkbmanualselectortransitioneffect.cpp:240
namespace f4m_141eeeca0 {
class hkbCharacter;
class hkbBehaviorGraph;

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0100
    hkStringPtr();
    // src: PC_PDB_2019 0x1414b01c0
    ~hkStringPtr();

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }

    T* m_data;              // src: Havok
    int m_size;             // src: Havok
    int m_capacityAndFlags; // src: Havok
};

// src: Havok (class name)
class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    hkbBehaviorGraph* m_behaviorGraph;  // src: Havok

    // src: reasoned name
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }
};

// src: Havok (class name)
class hkbContext {
public:
    // src: reasoned name
    hkbBehaviorGraph* getRootBehavior() const
    {
        if (m_rootBehavior != 0) {
            return m_rootBehavior;
        }
        return m_character->getBehavior();
    }

    hkbCharacter* m_character;        // src: Havok
    hkbBehaviorGraph* m_rootBehavior; // src: Havok
};

// src: Havok (class name)
class hkbNode {
public:
    virtual ~hkbNode();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void vfunc30();
    virtual void vfunc38();
    virtual void vfunc40();
    virtual void vfunc48();
    virtual void vfunc50();
    virtual void vfunc58();
    virtual void vfunc60();
    // src: PC_PDB_2019 0x1418bb680
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    virtual void vfunc70();
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    short m_id;  // src: Havok
};

// src: Havok (class name)
class hkbTransitionEffect : public hkbNode {
public:
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
};

// src: Havok (class name)
class hkbCustomIdSelector {
public:
    // src: PC_PDB_2019 0x141eeee80
    template <class T>
    static T computeId(hkbCustomIdSelector* selector, const hkbContext& context, const hkbNode& node, int fallbackId, T defaultId, int maxId);
};

// src: Havok (class name)
class hkbBehaviorGraph {
public:
    // src: PC_PDB_2019 0x14173dfa0
    unsigned short getUniqueIdForTransitionEffect();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint32_t unk1a8;
    bool m_isActive;  // src: reasoned name
    uint8_t unk1ad;
    bool m_isLinked;  // src: reasoned name
};

// src: Havok (class name)
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
protected:
    void selectCurrentTransitionEffect(const hkbContext& context);

public:
    hkArray<hkbTransitionEffect*> m_transitionEffects;  // src: Havok
    unsigned char m_selectedIndex;                      // src: Havok
    hkbCustomIdSelector* m_indexSelector;               // src: Havok
    unsigned char m_currentTransitionEffectIndex;       // src: reasoned name
    hkbTransitionEffect* m_currentTransitionEffect;     // src: reasoned name
};

// src: PC_PDB_2019 0x141eeeca0
void hkbManualSelectorTransitionEffect::selectCurrentTransitionEffect(const hkbContext& context)
{
    hkStringPtr errorString;
    if (!context.getRootBehavior()->m_isLinked || isValid(0, errorString)) {
        if (m_currentTransitionEffect == 0) {
            m_currentTransitionEffectIndex = hkbCustomIdSelector::computeId<unsigned char>(m_indexSelector, context, *this, -1, m_selectedIndex, m_transitionEffects.getSize() - 1);
            m_currentTransitionEffect = static_cast<hkbTransitionEffect*>(m_transitionEffects[m_currentTransitionEffectIndex]->cloneNode(*context.getRootBehavior()));
            m_currentTransitionEffect->m_id = context.getRootBehavior()->getUniqueIdForTransitionEffect();
        }
    }
}
}   // namespace f4m_141eeeca0

// @f4 0x141eeed90
// hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect   hkbmanualselectortransitioneffect.cpp:62
namespace f4m_141eeeda0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

struct NulledPointer
{
    void* m_ptr;
    NulledPointer() : m_ptr(nullptr) {}
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
    unsigned char m_padding88_90[0x90 - 0x88];
    NulledPointer m_field90;
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    hkbTransitionEffect(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding98_A8[0xa8 - 0x98];
};

class hkbStateMachine;
class hkbBehaviorGraph;

class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
    hkbManualSelectorTransitionEffect(hkFinishLoadedObjectFlag flag);

    hkArray<hkbTransitionEffect*> m_transitionEffects;
    unsigned char m_selectedIndex;
    unsigned char m_paddingB9_C0[0xc0 - 0xb9];
    void* m_indexSelector;
    unsigned char m_currentTransitionEffectIndex;
    unsigned char m_paddingC9_D0[0xd0 - 0xc9];
    hkbTransitionEffect* m_currentTransitionEffect;
    const hkbStateMachine* m_parentStateMachine;
    const hkbBehaviorGraph* m_referenceBehavior;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

inline hkbTransitionEffect::hkbTransitionEffect(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
}

// src: PC_PDB_2019 0x141eeeda0
hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect(hkFinishLoadedObjectFlag flag)
    : hkbTransitionEffect(flag)
{
    m_currentTransitionEffect = nullptr;
    m_parentStateMachine = nullptr;
    m_referenceBehavior = nullptr;
    if (flag.m_finishing)
    {
        m_flagsByte = 0x32;
    }
}
}   // namespace f4m_141eeeda0
