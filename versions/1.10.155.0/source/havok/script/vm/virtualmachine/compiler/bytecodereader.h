#pragma once
#include "havok/script/vm/virtualmachine/kernel/method.h"

namespace hkbInternal { struct HksCompilerSettings; struct lua_State; }
namespace hkbInternal { namespace hks { class BytecodeReader; class InternString; class LookaheadReader; struct HashTable; }}

namespace hkbInternal {

namespace hks {

class BytecodeReader {
    friend class GarbageCollector;
    friend class StructProto;
public:
    class Reader {
        friend class BytecodeReader;
        friend class StructProto;
    public:
        enum StreamState {
            STREAM_OK,
            STREAM_END,
        };
    protected:
        Reader(hkbInternal::lua_State *, const char * (*)(hkbInternal::lua_State *, void *, unsigned __int64 *), void *, const char *, unsigned __int64);
        ~Reader();
        template <int READ>
        int readBytes(char *, unsigned __int64);
        int readVars(char *, unsigned __int64, unsigned __int64);
        int readInt(int &);
        int readUint64(unsigned __int64 &);
        int readSize(unsigned __int64 &);
        int readNumber(float &);
        int readString(hkbInternal::hks::InternString *&);
        int readByte(unsigned char &);
        void * getNextReadPos();
        void readAlignmentBytes();
        void getMore();
        void signalError(const char *);
    private:
        void operator=(const hkbInternal::hks::BytecodeReader::Reader &);
    protected:
        hkbInternal::hks::BytecodeReader * m_owner;  // 0x0
        hkbInternal::lua_State * const m_state;  // 0x8
        const char * (*const m_reader)(hkbInternal::lua_State *, void *, unsigned __int64 *);  // 0x10
        void * const m_readerData;  // 0x18
        unsigned __int64 m_bytesRemaining;  // 0x20
        const char * m_bufferPos;  // 0x28
        hkbInternal::hks::BytecodeReader::Reader::StreamState m_streamState;  // 0x30
        int m_endianSwap;  // 0x34
        unsigned int m_sizeTSize;  // 0x38
        char * m_stringbuffer;  // 0x40
        unsigned __int64 m_stringbuffersize;  // 0x48
        unsigned __int64 m_offset;  // 0x50
    };
    BytecodeReader(hkbInternal::lua_State *, const char * (*)(hkbInternal::lua_State *, void *, unsigned __int64 *), void *, const char *, unsigned __int64, const hkbInternal::HksCompilerSettings *);
    ~BytecodeReader();
    int readBytecode(const char *);
    hkbInternal::hks::Method * getReadMethod();
protected:
    int readFunction(hkbInternal::hks::Method *, hkbInternal::hks::InternString *);
    void signalError(const char *);
    int readConstants(hkbInternal::hks::Method *);
    int readDebug(hkbInternal::hks::Method::DebugInfo **, hkbInternal::hks::InternString *);
    int updateStructBytecodes(hkbInternal::hks::Method *);
    int convertLoadedProtoIdToNewId(hkbInternal::hks::HashTable *, unsigned int, unsigned short &);
private:
    void operator=(hkbInternal::hks::BytecodeReader &);
protected:
    hkbInternal::lua_State * const m_state;  // 0x0
    hkbInternal::hks::BytecodeReader * m_next;  // 0x8
    hkbInternal::hks::BytecodeReader::Reader m_reader;  // 0x10
    unsigned int m_ccallDepth;  // 0x68
    const char * m_chunkName;  // 0x70
    hkbInternal::hks::Method * m_method;  // 0x78
    const hkbInternal::HksCompilerSettings * m_compilerSettings;  // 0x80
    char m_formatVersion;  // 0x88
    int m_prototypesDataPlace;  // 0x8c
};

class LookaheadReader {
public:
    LookaheadReader(hkbInternal::lua_State *, const char * (*)(hkbInternal::lua_State *, void *, unsigned __int64 *), void *);
    static const char * reader(hkbInternal::lua_State *, void *, unsigned __int64 *);
    int hasNextByte() const;
    char peekNextByte() const;
    const char * getLastReadData() const { return m_lastReadData; }
    unsigned __int64 getLastReadSize() const { return m_lastReadSize; }
private:
    void operator=(const hkbInternal::hks::LookaheadReader &);
protected:
    hkbInternal::lua_State * const m_state;  // 0x0
    const char * (*const m_reader)(hkbInternal::lua_State *, void *, unsigned __int64 *);  // 0x8
    void * const m_userData;  // 0x10
    int m_read;  // 0x18
    const char * m_lastReadData;  // 0x20
    unsigned __int64 m_lastReadSize;  // 0x28
};

}  // namespace hks

}  // namespace hkbInternal
