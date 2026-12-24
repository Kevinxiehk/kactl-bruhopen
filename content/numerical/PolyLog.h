/**
 * Author: OpenAI Codex
 * Date: 2026-12-24
 * Source: Integrate the logarithmic derivative
 * Description: Returns $\log f \bmod x^n$. Requires $f(0)=1$.
 * Usage: polyLog({1, 3}, 2) // {0, 3}
 * Time: O(n \log n)
 * Status: stress-tested against a quadratic recurrence
 */
#pragma once

#include "PolyInv.h"

poly polyLog(const poly& f, int n) {
	if (!n) return {};
	assert(!f.empty() && f[0] == 1);
	poly d = f.modxk(n).deriv() * polyInv(f, n-1);
	return d.modxk(n-1).integ();
}
