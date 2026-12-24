/**
 * Author: OpenAI Codex
 * Date: 2026-12-24
 * Source: Newton iteration
 * Description: Returns $1/f \bmod x^n$. Requires $f(0) \ne 0$.
 * Usage: polyInv({1, nttMod-1}, 4) // {1, 1, 1, 1}
 * Time: O(n \log n)
 * Status: stress-tested against naive multiplication
 */
#pragma once

#include "Poly.h"

poly polyInv(const poly& f, int n) {
	if (!n) return {};
	assert(!f.empty() && f[0]);
	poly g{modpow(f[0], nttMod-2, nttMod)};
	for (int m = 1; m < n; m *= 2) {
		int k = min(2*m, n);
		g = (g * (poly{2} - f.modxk(k)*g)).modxk(k);
	}
	return g;
}
