#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkClass;
struct hkContainerHeapAllocator;
template <class KEY, class VAL, class Allocator> class hkPointerMap;

class hkStructureLayout {
public:
    struct LayoutRules {
        hkBool operator==(const LayoutRules &other) const {
            return m_bytesInPointer == other.m_bytesInPointer && m_littleEndian == other.m_littleEndian &&
                   m_reusePaddingOptimization == other.m_reusePaddingOptimization && m_emptyBaseClassOptimization == other.m_emptyBaseClassOptimization;
        }

    private:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LayoutRules);
    public:
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStructureLayout);
    hkStructureLayout(const LayoutRules &);
    hkStructureLayout();
    void computeMemberOffsetsInplace(hkClass &, hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> &, unsigned int) const;
    const LayoutRules &getRules() const { return m_rules; }
    static const LayoutRules HostLayoutRules;
    static const LayoutRules MsvcWin32LayoutRules;
    static const LayoutRules MsvcXboxLayoutRules;
    static const LayoutRules MsvcAmd64LayoutRules;
    static const LayoutRules CwPs2LayoutRules;
    static const LayoutRules CwNgcLayoutRules;
    static const LayoutRules CwPspLayoutRules;
    static const LayoutRules CwWiiLayoutRules;
    static const LayoutRules Gcc32Ps2LayoutRules;
    static const LayoutRules Gcc151PspLayoutRules;
    static const LayoutRules Gcc295LinuxLayoutRules;
    static const LayoutRules Gcc33LinuxLayoutRules;
    static const LayoutRules GccAmd64LinuxLayoutRules;
    static const LayoutRules GccAndroidLayoutRules;
    static const LayoutRules Sn31Ps2LayoutRules;
    static const LayoutRules Sn10PspLayoutRules;
    static const LayoutRules Sn393NgcLayoutRules;
    static const LayoutRules SnPsVitaLayoutRules;
    static const LayoutRules Xbox360LayoutRules;
    static const LayoutRules GccPs3LayoutRules;
    static const LayoutRules Gcc40MacPpcLayoutRules;
    static const LayoutRules Gcc40MacIntelLayoutRules;
    static const LayoutRules Gcc40iOSLayoutRules;
    static const LayoutRules Rvct3dsLayoutRules;
    static const LayoutRules GhsWiiULayoutRules;
    static const LayoutRules Ps4LayoutRules;
    static const LayoutRules XboxOneLayoutRules;
protected:
    LayoutRules m_rules;
};
