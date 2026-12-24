/**
 * Author: OpenAI Codex
 * Date: 2026-12-24
 * Source: Newton iteration on $\log g=f$
 * Description: Returns $\exp f \bmod x^n$. Requires $f(0)=0$.
 * Usage: polyExp({0, 2}, 3) // {1, 2, 2}
 * Time: O(n \log n)
 * Status: stress-tested against a quadratic recurrence
 */
#pragma once

#include "PolyLog.h"

poly polyExp(const poly& f, int n) {
	if (!n) return {};
	assert(f.empty() || !f[0]);
	poly g{1};
	for (int m = 1; m < n; m *= 2) {
		int k = min(2*m, n);
		g = (g * (f.modxk(k) - polyLog(g, k) + 1)).modxk(k);
	}
	return g;
}
