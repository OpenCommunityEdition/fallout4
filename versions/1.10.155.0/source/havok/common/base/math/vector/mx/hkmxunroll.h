#pragma once

namespace hkCompileError {

template <int N>
struct MX_UNROLL_NOT_IMPLEMENTED_FOR_THIS_VECTOR_LENGTH {
};

}  // namespace hkCompileError

// Does the operations OPERATION .. M - 1 of an action.
template <int OPERATION, int M, int N>
struct hkMxUnroller {
    template <class ACTION>
    static __forceinline void step(ACTION &action) {
        action.template step<OPERATION>();
        hkMxUnroller<OPERATION + 1, M, N>::step(action);
    }
};

template <int M, int N>
struct hkMxUnroller<M, M, N> {
    template <class ACTION>
    static __forceinline void step(ACTION &) {}
};

// The function NAME<N> does STATEMENT for i = 0 .. N - 1.
#define HK_MX_UNROLL(NAME, PARAMETERS, ARGUMENTS, STATEMENT) \
    template <int N>                                         \
    __forceinline void NAME PARAMETERS {                     \
        NAME<N - 1> ARGUMENTS;                               \
        const int i = N - 1;                                 \
        STATEMENT;                                           \
    }                                                        \
    template <>                                              \
    __forceinline void NAME<1> PARAMETERS {                  \
        const int i = 0;                                     \
        STATEMENT;                                           \
    }

// The same for the function apply of a class that has one more argument M.
#define HK_MX_UNROLL_CLASS(NAME, TYPE, PARAMETERS, ARGUMENTS, STATEMENT) \
    template <int N, TYPE M>                                             \
    struct NAME {                                                        \
        static __forceinline void apply PARAMETERS {                     \
            NAME<N - 1, M>::apply ARGUMENTS;                             \
            const int i = N - 1;                                         \
            STATEMENT;                                                   \
        }                                                                \
    };                                                                   \
    template <TYPE M>                                                    \
    struct NAME<1, M> {                                                  \
        static __forceinline void apply PARAMETERS {                     \
            const int i = 0;                                             \
            STATEMENT;                                                   \
        }                                                                \
    };

// Here the end is N = 0.
#define HK_MX_UNROLL_CLASS_0(NAME, PARAMETERS, ARGUMENTS, STATEMENT, PARAMETERS_0) \
    template <int N, int M>                                                        \
    struct NAME {                                                                  \
        static __forceinline void apply PARAMETERS {                               \
            NAME<N - 1, M>::apply ARGUMENTS;                                       \
            const int i = N - 1;                                                   \
            STATEMENT;                                                             \
        }                                                                          \
    };                                                                             \
    template <int M>                                                               \
    struct NAME<0, M> {                                                            \
        static __forceinline void apply PARAMETERS_0 {}                            \
    };
