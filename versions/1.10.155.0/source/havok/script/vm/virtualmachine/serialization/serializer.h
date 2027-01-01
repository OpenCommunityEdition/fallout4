#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class UpValue; struct HksClosure; }}

namespace hkbInternal {

namespace hks {

class Serializer {
public:
    struct Header {
        unsigned char m_tag[4];  // 0x0
        unsigned int m_version;  // 0x4
    };
private:
    void read(void *, const unsigned __int64);
    int readInt();
    unsigned __int64 readKsSize();
    static const char * readCharacter(hkbInternal::lua_State *, void *, unsigned __int64 *);
    const char * nextCharacter();
    void renewReadBuffer();
    void write(const void *, unsigned __int64);
    void unpersistNext();
    void unpersistNil();
    void unpersistBoolean();
    void unpersistLightUserData();
    void unpersistNumber();
    void unpersistString();
    void unpersistTable();
    void unpersistMethod();
    void unpersistFunction();
    void unpersistUserdata();
    void unpersistThread();
    void unpersistReference();
    hkbInternal::hks::UpValue * unpersistUpValue(hkbInternal::hks::HksClosure *, int, hkbInternal::lua_State *);
    void persistTop();
    void persistNil();
    void persistBoolean();
    void persistLightUserData();
    void persistNumber();
    void persistString();
    void persistTable();
    void persistMethod();
    void persistFunction();
    void persistUserdata();
    void persistThread();
    void persistUpValue(hkbInternal::hks::UpValue *);
    void persistReference(unsigned __int64);
    unsigned __int64 getReference() const;
    void createPersistReference();
    void createUnpersistReference();
public:
    Serializer(hkbInternal::lua_State *apLua_State, const char *(*apValue)(hkbInternal::lua_State *, void *, unsigned __int64 *), void *apBuffer) :
        m_state(apLua_State),
        m_reader(apValue),
        m_writer(0),
        m_readerData(apBuffer),
        m_writerData(0),
        m_reference(0),
        m_buffer(0),
        m_bufferSize(0),
        m_bufferPos(0) {
    }
    Serializer(hkbInternal::lua_State *apLua_State, int (*apValue)(hkbInternal::lua_State *, const void *, unsigned __int64, void *), void *apBuffer) :
        m_state(apLua_State),
        m_reader(0),
        m_writer(apValue),
        m_readerData(0),
        m_writerData(apBuffer),
        m_reference(0),
        m_buffer(0),
        m_bufferSize(0),
        m_bufferPos(0) {
    }
    void persist();
    void unpersist();
private:
    hkbInternal::lua_State * m_state;  // 0x0
    const char * (*m_reader)(hkbInternal::lua_State *, void *, unsigned __int64 *);  // 0x8
    int (*m_writer)(hkbInternal::lua_State *, const void *, unsigned __int64, void *);  // 0x10
    void * m_readerData;  // 0x18
    void * m_writerData;  // 0x20
    unsigned __int64 m_reference;  // 0x28
    const char * m_buffer;  // 0x30
    unsigned __int64 m_bufferSize;  // 0x38
    unsigned __int64 m_bufferPos;  // 0x40
};

}  // namespace hks

}  // namespace hkbInternal
