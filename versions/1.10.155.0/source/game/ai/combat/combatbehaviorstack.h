#pragma once
#include <type_traits>
#include "bscore/bscoretypes.h"

class CombatBehaviorContextBase;

namespace CombatBehaviorStackUtilities {

// Everything on a stack starts at a multiple of four bytes.
inline unsigned int AlignSize(unsigned int auiSize) {
    return (auiSize + 3) & ~3;
}

template <class T>
struct IsContext {
    static const bool bValue = std::is_base_of<CombatBehaviorContextBase, T>::value && !std::is_same<CombatBehaviorContextBase, T>::value;
};

// The members of its blackboard follow a context.
template <class T>
typename std::enable_if<IsContext<T>::bValue, unsigned int>::type GetObjectSize() {
    unsigned int uiSize = AlignSize(sizeof(T));
    return uiSize + T::GetObjectExtraSize();
}

template <class T>
typename std::enable_if<!IsContext<T>::bValue && !std::is_void<T>::value, unsigned int>::type GetObjectSize() {
    return AlignSize(sizeof(T));
}

template <class T>
typename std::enable_if<std::is_void<T>::value, unsigned int>::type GetObjectSize() {
    return 0;
}

}  // namespace CombatBehaviorStackUtilities

// The memory of the behaviors that a thread is in, from the root of the tree to the current node.
class CombatBehaviorStack {
public:
    // An object by its position, because the buffer moves when it grows.
    class ObjectPtr {
    public:
        ObjectPtr() : pStack(0), uiPosition(0) {}
        ObjectPtr(const CombatBehaviorStack *apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        template <class T> T *GetObjectA() const { return pStack ? pStack->GetObjectA<T>(uiPosition) : 0; }
        const CombatBehaviorStack *QStack() const { return pStack; }
        unsigned int QPosition() const { return uiPosition; }

    protected:
        const CombatBehaviorStack *pStack;
        unsigned int uiPosition;
    };

    CombatBehaviorStack();
    ~CombatBehaviorStack();

    ObjectPtr AllocateObject(unsigned int auiSize);
    void DeallocateObject(unsigned int auiSize);
    void CheckBuffer(unsigned int auiSize);

    // Puts an object on the stack.
    template <class T> ObjectPtr Allocate();
    template <class T, class U> ObjectPtr Allocate(const U &arData1);
    template <class T, class U, class V> ObjectPtr Allocate(const U &arData1, const V &arData2);
    template <class T, class U, class V, class W> ObjectPtr Allocate(const U &arData1, const V &arData2, const W &arData3);
    // Takes the last one off.
    template <class T> void Deallocate();
    template <class T> void StoreData(const T &arData);
    template <class T> void RetrieveData(T &arData);
    void Clear();

    template <class T> T *GetObjectA(unsigned int auiPosition) const;
    unsigned int QSize() const { return uiSize; }
    unsigned int QBufferSize() const { return uiBufferSize; }
    unsigned int QObjectPosition(const void *apObject) const {
        return static_cast<unsigned int>(static_cast<const unsigned char *>(apObject) - pBuffer);
    }

    template <class T> static unsigned int GetObjectSize() { return CombatBehaviorStackUtilities::GetObjectSize<T>(); }

protected:
    unsigned char *pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

#include "game/ai/combat/combatbehaviorstack.inl"
