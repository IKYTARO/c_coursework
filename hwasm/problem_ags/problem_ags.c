unsigned pow_mod(unsigned base, unsigned exp, unsigned mod) {
  if (exp == 0) {
    return 1;
  }
  unsigned result = 1;
  unsigned power  = base % mod;
  while (exp != 0) {
    if (exp & 1) {
      result = callee(result, power, mod);
    }
    power = callee(power, power, mod);
    exp >>= 1;
  }
  return result;
}