// The inline functions and templates of headers that the original's compiler wrote out for BSRandom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <random>
#include <xtr1common>
#include <xutility>

template unsigned int std::uniform_int<unsigned int>::operator()<std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>(std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253> &) const;
template float std::uniform_real<float>::operator()<std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>(std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253> &) const;
template unsigned int std::uniform_int<unsigned int>::_Eval<std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>(std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253> &, unsigned int, unsigned int) const;
template float std::uniform_real<float>::_Eval<std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>(std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253> &, std::uniform_real<float>::param_type const &) const;
template float std::_Nrand<std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>, unsigned int, float>(std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253> &, unsigned int, float);
template std::_Rng_from_urng<unsigned int, std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>::_Rng_from_urng(std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253> &);
template std::mersenne_twister<unsigned int, 32, 624, 397, 31, 2567483615, 11, 7, 2636928640, 15, 4022730752, 18>::mersenne_twister(unsigned long, unsigned int, unsigned int);
template std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>::mersenne_twister_engine(unsigned int);
template std::uniform_int<unsigned int>::uniform_int(unsigned int, unsigned int);
template std::uniform_int_distribution<unsigned int>::uniform_int_distribution(unsigned int, unsigned int);
template std::uniform_real<float>::uniform_real(float, float);
template std::uniform_real_distribution<float>::uniform_real_distribution(float, float);
template std::uniform_int<unsigned int>::param_type::param_type(unsigned int, unsigned int);
template std::uniform_real<float>::param_type::param_type(float, float);
template unsigned int std::_Rng_from_urng<unsigned int, std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>::operator()(unsigned int);
template unsigned int std::mersenne_twister<unsigned int, 32, 624, 397, 31, 2567483615, 11, 7, 2636928640, 15, 4022730752, 18>::operator()();
template unsigned int std::uniform_int<unsigned int>::_Adjust(unsigned int);
template unsigned int std::uniform_int<unsigned int>::_Adjust(unsigned int, std::integral_constant<bool, 0>);
template unsigned int std::_Rng_from_urng<unsigned int, std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>::_Get_all_bits();
template unsigned int std::_Rng_from_urng<unsigned int, std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>>::_Get_bits();
template void std::uniform_int<unsigned int>::param_type::_Init(unsigned int, unsigned int);
template void std::uniform_real<float>::param_type::_Init(float, float);
template void std::mersenne_twister<unsigned int, 32, 624, 397, 31, 2567483615, 11, 7, 2636928640, 15, 4022730752, 18>::_Refill_lower();
template void std::mersenne_twister<unsigned int, 32, 624, 397, 31, 2567483615, 11, 7, 2636928640, 15, 4022730752, 18>::_Refill_upper();
template unsigned int std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>::max();
template unsigned int std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>::min();
template void std::mersenne_twister<unsigned int, 32, 624, 397, 31, 2567483615, 11, 7, 2636928640, 15, 4022730752, 18>::seed(unsigned long, unsigned int);
template void std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>::seed(unsigned long);
