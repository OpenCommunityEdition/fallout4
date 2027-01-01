#pragma once

namespace Scaleform { class CounterStat; class MemoryHeap; class MemoryStat; class Stat; class StatBag; class StatInfo; class TimerStat; struct StatDesc; }

namespace Scaleform {

enum StatBasicValues {
    StatGroup_Default,
    StatGroup_Core = 16,
    Stat_Mem = 1,
    Stat_Default_Mem,
    StatHeap_Start = 16,
    Stat_MaxId = 0x1000,
    Stat_EntryCount = 512,
    HeapId_Default = 1,
};

class Stat {
public:
    enum StatType {
        Stat_LogicalGroup,
        Stat_Memory,
        Stat_Timer,
        Stat_Counter,
        Stat_TypeCount,
    };
    struct StatValue {
        enum ValueType {
            VT_None,
            VT_Int,
            VT_Int64,
            VT_Float,
        };
        StatValue(const Scaleform::Stat::StatValue &);
        StatValue();
        Scaleform::Stat::StatValue & operator=(const Scaleform::Stat::StatValue &);
        void SetInt(const char *, unsigned __int64);
        void SetInt64(const char *, unsigned __int64);
        void SetFloat(const char *, float);
        Scaleform::Stat::StatValue::ValueType Type;  // 0x0
        const char * pName;  // 0x8
        union {
            unsigned __int64 IValue;  // 0x10
            unsigned __int64 I64Value;  // 0x10
            float FValue;  // 0x10
        };
    };
};

class MemoryStat : public Scaleform::Stat {
public:
    MemoryStat();
    void Init();
    void Increment(unsigned __int64, unsigned __int64);
    Scaleform::MemoryStat & operator+=(Scaleform::MemoryStat &);
    Scaleform::MemoryStat & operator-=(Scaleform::MemoryStat &);
    Scaleform::Stat::StatType GetStatType() const;
    unsigned int GetStatCount() const;
    void GetStat(Scaleform::Stat::StatValue *, unsigned int) const;
    void Add(Scaleform::MemoryStat *);
    void SetMax(Scaleform::MemoryStat *);
    void SetMin(Scaleform::MemoryStat *);
    void Reset();
    unsigned __int64 GetAllocated() const;
    unsigned __int64 GetUsed() const;
    unsigned __int64 GetAllocCount() const;
};

class TimerStat : public Scaleform::Stat {
public:
    class ScopeTimer {
    public:
        ScopeTimer(Scaleform::TimerStat *);
    };
    TimerStat();
    void Init();
    Scaleform::TimerStat & operator+=(Scaleform::TimerStat &);
    Scaleform::Stat::StatType GetStatType() const;
    unsigned int GetStatCount() const;
    void GetStat(Scaleform::Stat::StatValue *, unsigned int) const;
    void Add(Scaleform::TimerStat *);
    void SetMax(Scaleform::TimerStat *);
    void SetMin(Scaleform::TimerStat *);
    void AddTicks(unsigned __int64);
    void Reset();
    unsigned __int64 GetTicks() const;
};

class CounterStat : public Scaleform::Stat {
public:
    CounterStat(unsigned __int64) {}
    CounterStat();
    void Init();
    Scaleform::CounterStat & operator+=(Scaleform::CounterStat &);
    Scaleform::Stat::StatType GetStatType() const;
    unsigned int GetStatCount() const;
    void GetStat(Scaleform::Stat::StatValue *, unsigned int) const;
    void Add(Scaleform::CounterStat *);
    void SetMin(Scaleform::CounterStat *);
    void SetMax(Scaleform::CounterStat *);
    void Reset();
    void AddCount(unsigned __int64);
    unsigned __int64 GetCount() const;
};

struct StatDesc {
    class Iterator {
    public:
        Iterator(const Scaleform::StatDesc::Iterator &);
        Iterator(const Scaleform::StatDesc *);
        Scaleform::StatDesc::Iterator & operator=(const Scaleform::StatDesc::Iterator &);
        const Scaleform::StatDesc * operator*() const;
        const Scaleform::StatDesc * operator->() const;
        bool operator++();
        unsigned int GetId() const;
        bool operator==(const Scaleform::StatDesc::Iterator &) const;
        bool operator!=(const Scaleform::StatDesc::Iterator &) const;
        bool IsEnd() const;
    private:
        const Scaleform::StatDesc * pDesc;  // 0x0
    };
    static void InitChildTree();
    static const Scaleform::StatDesc * GetDesc(unsigned int);
    StatDesc(Scaleform::Stat::StatType, unsigned char, unsigned int, const char *, unsigned int) {}
    bool IsAutoSumGroup() const;
    const char * GetName() const;
    Scaleform::StatDesc::Iterator GetChildIterator() const;
    static Scaleform::StatDesc::Iterator GetGroupIterator(unsigned int);
    unsigned int GetId() const;
};

class StatInfo : public Scaleform::Stat {
public:
    class StatInterface {
    public:
        virtual ~StatInterface();
        virtual Scaleform::Stat::StatType GetType(Scaleform::Stat *) = 0;
        virtual unsigned int GetStatCount(Scaleform::Stat *) = 0;
        virtual void GetStat(Scaleform::Stat *, Scaleform::Stat::StatValue *, unsigned int) = 0;
        virtual unsigned __int64 GetStatDataSize() const = 0;
        virtual void Init(Scaleform::Stat *) = 0;
        virtual void Add(Scaleform::Stat *, Scaleform::Stat *) = 0;
        virtual void SetMin(Scaleform::Stat *, Scaleform::Stat *) = 0;
        virtual void SetMax(Scaleform::Stat *, Scaleform::Stat *) = 0;
        virtual void Reset(Scaleform::Stat *) = 0;
    };
    StatInfo(const Scaleform::StatInfo &);
    StatInfo(unsigned int, Scaleform::StatInfo::StatInterface *, Scaleform::Stat *);
    StatInfo();
    bool IsNull() const;
    Scaleform::Stat::StatType GetType() const;
    unsigned int GetStatCount() const;
    void GetStat(Scaleform::Stat::StatValue *, unsigned int);
    void Add(Scaleform::StatInfo &);
    void SetMin(Scaleform::StatInfo &);
    void SetMax(Scaleform::StatInfo &);
    void Reset();
    const char * GetName() const;
    bool IsMemory() const;
    bool IsTimer() const;
    bool IsCounter() const;
    Scaleform::MemoryStat * ToMemoryStat() const;
    Scaleform::TimerStat * ToTimerStat() const;
    Scaleform::CounterStat * ToCounterStat() const;
private:
    unsigned int StatId;  // 0x0
    Scaleform::StatInfo::StatInterface * pInterface;  // 0x8
    Scaleform::Stat * pData;  // 0x10
};

class StatBag {
public:
    struct Iterator {
        Iterator(const Scaleform::StatBag::Iterator &);
        Iterator(Scaleform::StatBag *, unsigned int, unsigned int);
        const Scaleform::StatInfo & operator*() const;
        const Scaleform::StatInfo * operator->() const;
        bool operator++();
        unsigned int GetId() const;
        bool operator==(const Scaleform::StatBag::Iterator &) const;
        bool operator!=(const Scaleform::StatBag::Iterator &) const;
        bool IsEnd() const;
        Scaleform::StatInfo Result;  // 0x0
    };
    StatBag(const Scaleform::StatBag &);
    StatBag(Scaleform::MemoryHeap *, unsigned int);
    ~StatBag();
    void Clear();
    void Reset();
    bool Add(unsigned int, Scaleform::Stat *);
    Scaleform::StatBag & operator+=(const Scaleform::StatBag &);
    Scaleform::StatBag & operator=(const Scaleform::StatBag &);
    void UpdateGroups();
    bool GetStat(Scaleform::StatInfo *, unsigned int) const;
    bool AddStat(unsigned int, const Scaleform::Stat &) { return false; }
    void SetMin(const Scaleform::StatBag &);
    bool SetMin(unsigned int, Scaleform::Stat *);
    void SetMax(const Scaleform::StatBag &);
    bool SetMax(unsigned int, Scaleform::Stat *);
    Scaleform::StatBag::Iterator GetIterator(unsigned int);
};

}  // namespace Scaleform
