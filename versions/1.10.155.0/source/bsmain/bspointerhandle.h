#pragma once

template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

template <int T, int U>
class BSUntypedPointerHandle {
public:
    enum HandleBitfieldConstants {
        H_ARRAY_BITS = 21,
        H_AGE_BITS = 5,
        H_AGE_OFFSET = 21,
        H_ARRAY_MASK = 0x1fffff,
        H_AGE_MASK = 0x3e00000,
    };
    // TODO BSUntypedPointerHandle: DEPENDENT BSUntypedPointerHandle(DEPENDENT)
    // TODO BSUntypedPointerHandle: DEPENDENT BSUntypedPointerHandle()
    // TODO operator==: DEPENDENT operator==(const BSUntypedPointerHandle<T, U> &)
    // TODO operator==: DEPENDENT operator==(DEPENDENT)
    // TODO operator!=: DEPENDENT operator!=(const BSUntypedPointerHandle<T, U> &)
    // TODO operator!=: DEPENDENT operator!=(DEPENDENT)
    // TODO operator <type>: DEPENDENT operator <type>()
    // TODO SetViaFormIDAndConvertLater: DEPENDENT SetViaFormIDAndConvertLater(DEPENDENT)
    // TODO QAge: DEPENDENT QAge()
    // TODO QIndex: DEPENDENT QIndex()
    // TODO IsBitwiseNull: DEPENDENT IsBitwiseNull()
    // TODO SetBitwiseNull: DEPENDENT SetBitwiseNull()
    // TODO Set: DEPENDENT Set(DEPENDENT, DEPENDENT)
    static const BSUntypedPointerHandle<T, U> hNull;
    // TODO iBits: its type differs between instantiations, such as unsigned int
};

template <class T, class U>
class BSPointerHandle : public BSUntypedPointerHandle<21, 5> {
public:
    typedef T ObjectT;
    typedef BSUntypedPointerHandle<21, 5> GenericHandleT;
    BSPointerHandle(const BSUntypedPointerHandle<21, 5> & ahThat);
    BSPointerHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & ahThat);
    BSPointerHandle(unsigned int ahThat);
    BSPointerHandle();
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & operator=(const BSUntypedPointerHandle<21, 5> & ahThat);
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & operator=(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & ahThat);
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & operator=(unsigned int ahThat);
};
