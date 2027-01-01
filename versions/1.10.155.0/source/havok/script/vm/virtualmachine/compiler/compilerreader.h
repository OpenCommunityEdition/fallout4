#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class CompilerReader; }}

namespace hkbInternal {

namespace hks {

class CompilerReader {
public:
    enum StreamState {
        STREAM_OK,
        STREAM_END,
    };
    CompilerReader(hkbInternal::lua_State *, const char * (*)(hkbInternal::lua_State *, void *, unsigned __int64 *), void *);
    ~CompilerReader();
    char getNext();
    void skipNext();
    char peekNext() const;
    int hasMore() const;
    char peekLast() const;
protected:
    void advance();
private:
    void operator=(const hkbInternal::hks::CompilerReader &);
protected:
    hkbInternal::lua_State * const m_state;  // 0x0
    const char * (*const m_reader)(hkbInternal::lua_State *, void *, unsigned __int64 *);  // 0x8
    void * const m_userData;  // 0x10
    unsigned __int64 m_bytesRemaining;  // 0x18
    const char * m_bufferPos;  // 0x20
    hkbInternal::hks::CompilerReader::StreamState m_streamState;  // 0x28
    char m_currentByte;  // 0x2c
    char m_lastByte;  // 0x2d
};

}  // namespace hks

}  // namespace hkbInternal
