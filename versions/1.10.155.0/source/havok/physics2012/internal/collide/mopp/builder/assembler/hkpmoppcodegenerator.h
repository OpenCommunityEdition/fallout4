#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkpMoppCode;
struct hkContainerHeapAllocator;

class hkpMoppCodeGenerator : public hkReferencedObject {
public:
    struct JumpCommandInfo {
        int m_position;
        int m_chunkId;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppCodeGenerator);
    hkpMoppCodeGenerator(int);
    virtual ~hkpMoppCodeGenerator();
    void addCode(int);
    void addParam24(int);
    void addParam32(int);
    void addCommand4(int, int);
    void addCommand5(int, int);
    void addCommand8(int, int);
    void addCommand16(int, int);
    void addCommand24(int, int);
    void addCommand32(int, unsigned int);
    void pad(int);
    void undo(int);
    int getPos() const { return m_pos; }
    int getSize() const { return m_size; }
    hkpMoppCode *compileCode();
    void validateJumpCommands() const;
protected:
    void resize();
    int m_size;
    int m_pos;
public:
    unsigned char *m_code;
    hkArray<JumpCommandInfo, hkContainerHeapAllocator> m_jumpCommands;
};
