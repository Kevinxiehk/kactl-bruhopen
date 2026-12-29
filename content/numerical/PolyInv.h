/**
 * Author: OpenAI Codex
 * Date: 2026-12-24, optimized 2026-12-30
 * Source: Newton iteration with cyclic convolution
 * Description: Returns $1/f \bmod x^n$. Requires $f(0) \ne 0$.
 * Usage: polyInv({1, nttMod-1}, 4) // {1, 1, 1, 1}
 * Time: O(n \log n)
 * Memory: O(n)
 * Status: stress-tested against naive multiplication
 */
#pragma once

#include "Poly.h"

poly polyInv(const poly& f, int n) {
	if (!n) return {};
	assert(!f.empty() && f[0]);
	poly g(n);
	g[0] = modpow(f[0], nttMod-2, nttMod);
	for (int m = 1; m < n; m *= 2) {
		int k = 2*m;
		poly a = f.modxk(k), b = g.modxk(k);
		ntt(b);
		rep(t,0,2) {
			if (t) fill_n(a.begin(), m, 0);
			ntt(a);
			rep(i,0,k) a[i] = a[i]*b[i] % nttMod;
			reverse(a.begin()+1, a.end());
			ntt(a);
		}
		ll scale = nttMod - modpow(k, nttMod-3, nttMod); // -1/k^2
		rep(i,m,min(k,n)) g[i] = a[i]*scale % nttMod;
	}
	return g;
}
