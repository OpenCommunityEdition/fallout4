#pragma once

namespace hkbInternal { struct HksObject; struct lua_State; }

namespace hkbInternal {

namespace hks {

class IProfiler {
public:
    virtual ~IProfiler();
    virtual void destroy(hkbInternal::lua_State *) = 0;
    virtual void profile(hkbInternal::lua_State *, const hkbInternal::HksObject *, hkbInternal::HksObject *, unsigned int) = 0;
    virtual void dump(hkbInternal::lua_State *, void (*)(hkbInternal::lua_State *, const char *, ...)) = 0;
    virtual unsigned __int64 opcodeFrequency() const = 0;
    IProfiler(const char *);
protected:
    const char * m_opcodeName;  // 0x8
};

class FrequencyProfiler : public hkbInternal::hks::IProfiler {
public:
    FrequencyProfiler(const char *);
    virtual void profile(hkbInternal::lua_State *, const hkbInternal::HksObject *, hkbInternal::HksObject *, unsigned int);
    virtual void dump(hkbInternal::lua_State *, void (*)(hkbInternal::lua_State *, const char *, ...));
    virtual unsigned __int64 opcodeFrequency() const;
    virtual void destroy(hkbInternal::lua_State *);
private:
    unsigned __int64 m_freq;  // 0x10
};

class GettableProfiler : public hkbInternal::hks::IProfiler {
public:
    class NodeC {
    public:
        NodeC();
        void inc(unsigned int);
        unsigned __int64 count() const;
        unsigned __int64 m_freq[14];  // 0x0
    };
    class NodeB {
    public:
        NodeB();
        void destroy(hkbInternal::lua_State *);
        void inc(hkbInternal::lua_State *, unsigned int, bool, unsigned int);
        unsigned __int64 count() const;
        hkbInternal::hks::GettableProfiler::NodeC * m_children[14];  // 0x0
        unsigned __int64 m_mtFreq[14];  // 0x70
    };
    GettableProfiler(const char *);
    virtual void profile(hkbInternal::lua_State *, const hkbInternal::HksObject *, hkbInternal::HksObject *, unsigned int);
    virtual void dump(hkbInternal::lua_State *, void (*)(hkbInternal::lua_State *, const char *, ...));
    virtual unsigned __int64 opcodeFrequency() const;
    virtual void destroy(hkbInternal::lua_State *);
private:
    hkbInternal::hks::GettableProfiler::NodeB m_operandTypeFreq;  // 0x10
};

}  // namespace hks

}  // namespace hkbInternal
