#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkError;

class hkError : public hkReferencedObject, public hkSingleton<hkError> {
public:
    enum Message {
        MESSAGE_ALL,
        MESSAGE_REPORT = 0,
        MESSAGE_WARNING,
        MESSAGE_ASSERT,
        MESSAGE_ERROR,
        MESSAGE_NONE,
    };
    virtual int message(Message, int, const char *, const char *, int) = 0;
    virtual void setEnabled(int, hkBool) = 0;
    virtual hkBool isEnabled(int) = 0;
    virtual void setMinimumMessageLevel(Message msg) {}
    virtual Message getMinimumMessageLevel() { return MESSAGE_ALL; }
    virtual void enableAll() = 0;
    virtual void sectionBegin(int id, const char *sectionName) {}
    virtual void sectionEnd() {}
    HK_DECLARE_CLASS_ALLOCATOR(hkError);
    static int messageReport(int, const char *, const char *, int);
    static int messageWarning(int, const char *, const char *, int);
    static int messageAssert(int, const char *, const char *, int);
    static int messageError(int, const char *, const char *, int);
};

class hkDisableError {
public:
    hkDisableError(int);
    ~hkDisableError() { hkSingleton<hkError>::s_instance->setEnabled(m_id, m_wasEnabled); }
    int m_id;
    hkBool m_wasEnabled;
};

class hkErrStream : public hkOstream {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkErrStream);
    hkErrStream(void *, int);
    virtual ~hkErrStream();
};

namespace hkCompileError {

template <int N>
struct COMPILE_ASSERTION_FAILURE {
};

template <int N>
struct REFLECTION_PARSER_VTABLE_DETECTION_FAILED {
};

}  // namespace hkCompileError
