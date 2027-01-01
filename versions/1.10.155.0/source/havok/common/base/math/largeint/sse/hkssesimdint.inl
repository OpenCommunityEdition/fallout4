#pragma once

template <>
inline void hkSimdInt<256>::setFromInt32(int i) {
    m_low.setFromInt32(i);
    m_high.m_quad = _mm_shuffle_epi32(m_low.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
}

// The words are added in two vectors, then the carries run through them.
template <>
inline void hkSimdInt<256>::setUnsignedAdd(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    const __m128i even = _mm_add_epi64(_mm_srli_epi64(_mm_slli_epi64(b.m_quad, 32), 32), _mm_srli_epi64(_mm_slli_epi64(a.m_quad, 32), 32));
    const __m128i odd = _mm_add_epi64(_mm_srli_epi64(b.m_quad, 32), _mm_srli_epi64(a.m_quad, 32));
    const __m128i word1 = _mm_add_epi64(_mm_srli_epi64(even, 32), odd);
    const __m128i word2 = _mm_add_epi64(_mm_srli_epi64(word1, 32), _mm_srli_si128(even, 8));
    const __m128i word3 = _mm_add_epi64(_mm_srli_epi64(word2, 32), _mm_srli_si128(odd, 8));
    const __m128i low = _mm_unpacklo_epi32(even, word1);
    const __m128i high = _mm_unpacklo_epi32(word2, word3);
    m_low.m_quad = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(low), _mm_castsi128_ps(high), _MM_SHUFFLE(1, 0, 1, 0)));
    m_high.m_quad = _mm_srli_si128(high, 12);
}

template <>
inline void hkSimdInt<256>::setUnsignedMul(const hkSimdInt<256> &a, int b) {
    const __m128i factor = _mm_set1_epi32(b);
    const __m128i even = _mm_mul_epu32(factor, a.m_low.m_quad);
    const __m128i odd = _mm_mul_epu32(_mm_srli_si128(a.m_low.m_quad, 4), factor);
    const __m128i evenHigh = _mm_mul_epu32(factor, a.m_high.m_quad);
    const __m128i oddHigh = _mm_mul_epu32(_mm_srli_si128(a.m_high.m_quad, 4), factor);

    // Each word is the sum of a lower half, the higher half before it and the carry.
    hkSimdInt<256> low;
    low.m_low.m_quad = _mm_unpacklo_epi64(_mm_unpacklo_epi32(even, odd), _mm_unpackhi_epi32(even, odd));
    low.m_high.m_quad = _mm_unpacklo_epi64(_mm_unpacklo_epi32(evenHigh, oddHigh), _mm_unpackhi_epi32(evenHigh, oddHigh));
    hkSimdInt<256> high;
    const __m128i even32 = _mm_srli_epi64(even, 32);
    const __m128i odd32 = _mm_srli_epi64(odd, 32);
    const __m128i evenHigh32 = _mm_srli_epi64(evenHigh, 32);
    const __m128i oddHigh32 = _mm_srli_epi64(oddHigh, 32);
    const __m128i words = _mm_unpacklo_epi64(_mm_unpacklo_epi32(even32, odd32), _mm_unpackhi_epi32(even32, odd32));
    const __m128i wordsHigh = _mm_unpacklo_epi64(_mm_unpacklo_epi32(evenHigh32, oddHigh32), _mm_unpackhi_epi32(evenHigh32, oddHigh32));
    high.m_low.m_quad = _mm_slli_si128(words, 4);
    high.m_high.m_quad = _mm_or_si128(_mm_slli_si128(wordsHigh, 4), _mm_srli_si128(words, 12));
    setAdd(low, high);
}
