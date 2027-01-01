#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/object/hksingleton.h"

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
    virtual int message(hkError::Message, int, const char *, const char *, int) = 0;
    virtual void setEnabled(int, hkBool) = 0;
    virtual hkBool isEnabled(int) = 0;
    virtual void setMinimumMessageLevel(hkError::Message msg);
    virtual hkError::Message getMinimumMessageLevel();
    virtual void enableAll() = 0;
    virtual void sectionBegin(int id, const char * sectionName);
    virtual void sectionEnd();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static int messageReport(int, const char *, const char *, int);
    static int messageWarning(int, const char *, const char *, int);
    static int messageAssert(int, const char *, const char *, int);
    static int messageError(int, const char *, const char *, int);
};

class hkDisableError {
public:
    hkDisableError(int);
    ~hkDisableError();
    int m_id;  // 0x0
    hkBool m_wasEnabled;  // 0x4
};

class hkErrStream : public hkOstream {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkErrStream(void *, int);
    virtual ~hkErrStream();
};

namespace hkCompileError {

template <int T>
struct COMPILE_ASSERTION_FAILURE {
};

template <int T>
struct REFLECTION_PARSER_VTABLE_DETECTION_FAILED {
};

}  // namespace hkCompileError
