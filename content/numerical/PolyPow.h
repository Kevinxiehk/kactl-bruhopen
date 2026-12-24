/**
 * Author: OpenAI Codex
 * Date: 2026-12-24
 * Source: Factor out the leading monomial, then use exp and log
 * Description: Returns $f^k \bmod x^n$ for $k \ge 0$, with $0^0=1$.
 * Usage: polyPow({0, 2, 1}, 2, 5) // {0, 0, 4, 4, 1}
 * Time: O(n \log n + \log(k+1))
 * Status: stress-tested against repeated multiplication
 */
#pragma once

#include "PolyExp.h"

poly polyPow(const poly& f, ll k, int n) {
	assert(k >= 0);
	if (!k) return poly{1}.modxk(n);
	int l = 0;
	while (l < min(n, sz(f)) && !f[l]) l++;
	if (l == sz(f) || (__int128)l*k >= n) return poly(n);
	int d = (int)(l*k), m = n-d;
	poly a(f.begin()+l, f.begin()+min(sz(f), l+m));
	a *= modpow(f[l], nttMod-2, nttMod);
	poly g = polyExp(polyLog(a, m)*k, m);
	g *= modpow(f[l], k, nttMod);
	g.insert(g.begin(), d, 0);
	return g;
}
