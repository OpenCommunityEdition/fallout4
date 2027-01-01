#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <functional>
#include <type_traits>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <math.h>
#include <stdint.h>

// @f4 0x1427738b0
// BSScript::Internal::CodeTasklet::HandleCall   bsscriptinternalcodetasklet.cpp:1631
namespace f4m_1427738c0 {
// BSScript::Internal::CodeTasklet::HandleCall: records the call instruction's bit position in the top frame, asks
// the VM to start the call, then either sets the callee up from the stack or, if the call already finished,
// rewinds the reader to the call and completes it. No exception frame in the game: builds without /EHsc.

class BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* pPtr;
};

// src: PC_PDB_2019 (class BSBitReader, 16 bytes)
class BSBitReader
{
public:
    BSBitReader(unsigned __int64* apPtr, unsigned __int64 auiBitOffset) : pPtr(apPtr), uiBitOffset(auiBitOffset) {}
    unsigned int GetBitPosition(const void* apStart) const
    {
        return (unsigned int)((const char*)pPtr - (const char*)apStart) * 8 + (unsigned int)uiBitOffset;
    }
    void SetBitPosition(const void* apStart, unsigned int auiBit)
    {
        *this = BSBitReader((unsigned __int64*)apStart + (auiBit >> 6), auiBit & 0x3f);
    }

    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

namespace BSScript
{
    class Stack;
    class ErrorLogger;

    // Field names guessed except uiIP's offset (the frame's instruction pointer, in bits).
    class StackFrame
    {
    public:
        Stack* pParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        unsigned int uiIP;
    };

    namespace Internal
    {
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
        };

        class VirtualMachine
        {
        public:
            enum FunctionCallStatus
            {
                kFunctionCallReady = 0,
                kFunctionCallComplete,
                kFunctionCallWaiting
            };

            FunctionCallStatus AttemptFunctionCall(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& aspQuery, bool abFlag);
        };

        // src: PC_PDB_2019 (class BSScript::Internal::CodeTasklet, 80 bytes)
        class CodeTasklet : public IFuncCallQuery
        {
        public:
            enum ResumeReason
            {
                kNone = 0
            };

            bool HandleCall(BSBitReader& akArgStream);

        private:
            void CompleteFunctionCall(BSBitReader& akArgStream);
            void SetupFromStack(BSBitReader& akArgStream);

            Stack* pStack;
            VirtualMachine& rkVM;
            ErrorLogger& rkErrorLogger;
            ResumeReason eResumeReason;
            StackFrame* pTopFrame;
            unsigned int uiFrameMemoryPage;
            unsigned char ubJumpBitCount;
            unsigned char ubLocalVarBitCount;
            unsigned char ubMemberVarBitCount;
            unsigned int uiInstructionDataBitCount;
            const void* pInstructionDataStart;
        };

        // src: PC_PDB_2019 0x1427738c0
        bool CodeTasklet::HandleCall(BSBitReader& akArgStream)
        {
            unsigned int uiCallIP = akArgStream.GetBitPosition(pInstructionDataStart) - 6;
            pTopFrame->uiIP = uiCallIP;
            // Q14: the status is widened into a 64-bit local and switched on as 32 bits again. The widening makes the
            // copy out of eax a real zero-extension (mov ebx,eax) instead of a plain register copy, which leaves eax
            // free at the release of the temporary smart pointer: VC2012 then releases with or eax,-1 / lock xadd /
            // dec eax and loads the vtable into rax, as the game does (with a plain copy it emits lock dec and r8).
            unsigned __int64 uiStatus = static_cast<unsigned int>(rkVM.AttemptFunctionCall(pStack, BSTSmartPointer<IFuncCallQuery>(this), true));
            switch (static_cast<unsigned int>(uiStatus))
            {
            case VirtualMachine::kFunctionCallReady:
                SetupFromStack(akArgStream);
                break;
            case VirtualMachine::kFunctionCallComplete:
                akArgStream.SetBitPosition(pInstructionDataStart, uiCallIP);
                CompleteFunctionCall(akArgStream);
                break;
            case VirtualMachine::kFunctionCallWaiting:
                return false;
            }
            return true;
        }
    }
}
}   // namespace f4m_1427738c0
