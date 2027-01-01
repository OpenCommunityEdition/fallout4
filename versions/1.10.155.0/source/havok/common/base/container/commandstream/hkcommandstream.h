#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hkOstream;

// The head of everything that is put into a command stream. Commands begin at multiples of 16 bytes.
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
    hkCommand(PrimaryType type, unsigned short subType, int sizeInBytes);
    int getSizeInBytes() const { return m_sizePaddedTo16; }
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<PrimaryType, unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};

class hkSecondaryCommandDispatcher : public hkReferencedObject {
public:
    virtual void exec(const hkCommand &) = 0;
    virtual void print(const hkCommand &command, hkOstream &stream) const {}
    HK_DECLARE_CLASS_ALLOCATOR(hkSecondaryCommandDispatcher);
    virtual ~hkSecondaryCommandDispatcher() {}
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkBlockStreamCommandWriter);
    hkBlockStreamCommandWriter();
    virtual void exec(const hkCommand &);
    void append(const hkCommand &);
    void *allocBuffer(int size);
    hkBlockStream<hkCommand>::Writer m_writer;
};

class hkPrimaryCommandDispatcher {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPrimaryCommandDispatcher);
    hkPrimaryCommandDispatcher();
    ~hkPrimaryCommandDispatcher();
    void registerDispatcher(hkCommand::PrimaryType, hkSecondaryCommandDispatcher *);
    void exec(const hkCommand &);
    void print(const hkCommand &, hkOstream &);
    hkRefPtr<hkSecondaryCommandDispatcher> m_commandDispatcher[7];
};

#include "havok/common/base/container/commandstream/hkcommandstream.inl"
