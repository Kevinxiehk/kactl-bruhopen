/**
 * Author: OpenAI Codex
 * Date: 2026-12-24
 * Source: Newton iteration on $g^2=f$
 * Description: Returns one square root of $f$ modulo $x^n$,
 *  or an empty vector if none exists. Requires $n \ge 1$.
 * Usage: polySqrt({0, 0, 1}, 3) // {0, 1, 0}
 * Time: O(n \log n + \log^2 nttMod)
 * Status: stress-tested by squaring and checking nonsquares
 */
#pragma once

#include "PolyInv.h"
#include "../number-theory/ModSqrt.h"

poly polySqrt(const poly& f, int n) {
	int l = 0, end = min(n, sz(f));
	while (l < end && !f[l]) l++;
	if (l == end) return poly(n);
	if (l & 1) return {};
	ll c = ::sqrt(f[l], nttMod);
	if (c == -1) return {};
	poly a(f.begin()+l, f.begin()+end), g{c};
	for (int m = 1; m < n-l; m *= 2) {
		int k = min(2*m, n-l);
		poly q = (a.modxk(k) * polyInv(g, k)).modxk(k);
		g = (g + q) * ((nttMod+1)/2);
	}
	g.insert(g.begin(), l/2, 0);
	g.resize(n);
	return g;
}
