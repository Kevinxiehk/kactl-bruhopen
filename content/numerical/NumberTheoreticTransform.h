/**
 * Author: chilli
 * Date: 2019-04-16
 * License: CC0
 * Source: based on KACTL's FFT
 * Description: conv(a,b) computes $c_k=\sum_i a_i b_{k-i}$ modulo
 *  $998244353$. Inputs must be in $[0,nttMod)$ and the result
 *  must have at most $2^{23}$ terms. For other moduli see FFTMod.
 *  ntt(a) computes $\hat a_k=\sum_j a_j g^{jk}$ for
 *  $g=\mathrm{root}^{(nttMod-1)/N}$ and $N$ a power of two.
 *  To invert, reverse indices $1,\ldots,N-1$, transform again
 *  and divide by $N$.
 * Usage: conv({1, 2}, {3, 4}) // {3, 10, 8}
 * Time: O(N \log N)
 * Status: stress-tested against direct transforms and convolution
 */
#pragma once

#include "../number-theory/ModPow.h"

const ll nttMod = 998244353, root = 62; // 119 * 2^23 + 1
// For p < 2^30 there is also e.g. 5 << 25, 7 << 26, 479 << 21
// and 483 << 21 (same root). The last two are > 10^9.
// 1945555039024054273LL = 27*2^56 + 1 (same root, p > 10^18).
// Use modmul and modpow from ModMulLL.h (80-bit long double).
typedef vector<ll> vl;
void ntt(vl &a) {
	int n = sz(a);
	assert(n && !(n & (n-1)) && (nttMod-1) % n == 0);
	int L = __builtin_ctzll(n);
	static vl rt(2, 1);
	for (static int k = 2, s = 2; k < n; k *= 2, s++) {
		rt.resize(n);
		ll z[] = {1, modpow(root, nttMod >> s, nttMod)};
		rep(i,k,2*k) rt[i] = rt[i / 2] * z[i & 1] % nttMod;
	}
	vi rev(n);
	rep(i,0,n) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
	rep(i,0,n) if (i < rev[i]) swap(a[i], a[rev[i]]);
	for (int k = 1; k < n; k *= 2)
		for (int i = 0; i < n; i += 2 * k) rep(j,0,k) {
			ll z = rt[j+k] * a[i+j+k] % nttMod, &ai = a[i+j];
			a[i+j+k] = ai - z + (z > ai ? nttMod : 0);
			ai += (ai + z >= nttMod ? z - nttMod : z);
		}
}
vl conv(const vl &a, const vl &b) {
	if (a.empty() || b.empty()) return {};
	int s = sz(a) + sz(b) - 1, n = 1;
	while (n < s) n *= 2;
	ll inv = modpow(n, nttMod-2, nttMod);
	vl L(a), R(b), out(n);
	L.resize(n), R.resize(n);
	ntt(L), ntt(R);
	rep(i,0,n)
		out[-i & (n-1)] = L[i] * R[i] % nttMod * inv % nttMod;
	ntt(out);
	out.resize(s);
	return out;
}
