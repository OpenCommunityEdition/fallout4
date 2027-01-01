#pragma once

class hkBool;
class hkClass;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hkPointerMap;

class hkStructureLayout {
public:
    struct LayoutRules {
        hkBool operator==(const hkStructureLayout::LayoutRules &) const;
    private:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    public:
        unsigned char m_bytesInPointer;  // 0x0
        unsigned char m_littleEndian;  // 0x1
        unsigned char m_reusePaddingOptimization;  // 0x2
        unsigned char m_emptyBaseClassOptimization;  // 0x3
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStructureLayout(const hkStructureLayout::LayoutRules &);
    hkStructureLayout();
    void computeMemberOffsetsInplace(hkClass &, hkPointerMap<const hkClass *, int, hkContainerHeapAllocator> &, unsigned int) const;
    const hkStructureLayout::LayoutRules & getRules() const;
    static const hkStructureLayout::LayoutRules HostLayoutRules;
    static const hkStructureLayout::LayoutRules MsvcWin32LayoutRules;
    static const hkStructureLayout::LayoutRules MsvcXboxLayoutRules;
    static const hkStructureLayout::LayoutRules MsvcAmd64LayoutRules;
    static const hkStructureLayout::LayoutRules CwPs2LayoutRules;
    static const hkStructureLayout::LayoutRules CwNgcLayoutRules;
    static const hkStructureLayout::LayoutRules CwPspLayoutRules;
    static const hkStructureLayout::LayoutRules CwWiiLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc32Ps2LayoutRules;
    static const hkStructureLayout::LayoutRules Gcc151PspLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc295LinuxLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc33LinuxLayoutRules;
    static const hkStructureLayout::LayoutRules GccAmd64LinuxLayoutRules;
    static const hkStructureLayout::LayoutRules GccAndroidLayoutRules;
    static const hkStructureLayout::LayoutRules Sn31Ps2LayoutRules;
    static const hkStructureLayout::LayoutRules Sn10PspLayoutRules;
    static const hkStructureLayout::LayoutRules Sn393NgcLayoutRules;
    static const hkStructureLayout::LayoutRules SnPsVitaLayoutRules;
    static const hkStructureLayout::LayoutRules Xbox360LayoutRules;
    static const hkStructureLayout::LayoutRules GccPs3LayoutRules;
    static const hkStructureLayout::LayoutRules Gcc40MacPpcLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc40MacIntelLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc40iOSLayoutRules;
    static const hkStructureLayout::LayoutRules Rvct3dsLayoutRules;
    static const hkStructureLayout::LayoutRules GhsWiiULayoutRules;
    static const hkStructureLayout::LayoutRules Ps4LayoutRules;
    static const hkStructureLayout::LayoutRules XboxOneLayoutRules;
protected:
    hkStructureLayout::LayoutRules m_rules;  // 0x0
};
