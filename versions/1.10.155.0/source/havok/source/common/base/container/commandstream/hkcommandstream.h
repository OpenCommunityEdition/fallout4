#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkCommand;
class hkOstream;
class hkSecondaryCommandDispatcher;

class hkCommand {
public:
    enum PrimaryType {
        TYPE_DEBUG_DISPLAY,
        TYPE_PHYSICS_API,
        TYPE_PHYSICS_INTERNAL,
        TYPE_PHYSICS_EVENTS,
        TYPE_DESTRUCTION_API,
        TYPE_DESTRUCTION_INTERNAL,
        TYPE_DESTRUCTION_EVENTS,
        TYPE_MAX,
    };
    hkCommand(hkCommand::PrimaryType type, unsigned short subType, int sizeInBytes);
    int getSizeInBytes() const;
    unsigned short m_sizePaddedTo16;  // 0x0
    unsigned char m_filterBits;  // 0x2
    hkEnum<hkCommand::PrimaryType, unsigned char> m_primaryType;  // 0x3
    unsigned short m_secondaryType;  // 0x4
};

class hkSecondaryCommandDispatcher : public hkReferencedObject {
public:
    virtual void exec(const hkCommand &) = 0;
    virtual void print(const hkCommand &, hkOstream &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkSecondaryCommandDispatcher();
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBlockStreamCommandWriter();
    virtual void exec(const hkCommand &);
    void append(const hkCommand &);
    void * allocBuffer(int size);
    hkBlockStream<hkCommand>::Writer m_writer;  // 0x10
};

class hkPrimaryCommandDispatcher {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPrimaryCommandDispatcher();
    ~hkPrimaryCommandDispatcher();
    void registerDispatcher(hkCommand::PrimaryType, hkSecondaryCommandDispatcher *);
    void exec(const hkCommand &);
    void print(const hkCommand &, hkOstream &);
    hkRefPtr<hkSecondaryCommandDispatcher> m_commandDispatcher[7];  // 0x0
};
