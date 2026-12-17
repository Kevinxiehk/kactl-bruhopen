/**
 * Author: OpenAI Codex
 * Date: 2026-12-18
 * Source: Newton divided differences
 * Description: Given $y[i]=P(i)$ for $i=0,\dots,n-1$, returns
 *  $a$ such that $P(x)=\sum_{i=0}^{n-1} a[i]x^i$ modulo the prime
 *  $mod$. Requires $1 \le n \le mod$ and $0 \le y[i] < mod$.
 * Usage: coefficients({3, 6, 13}) // {3, 1, 2}
 * Time: O(n^2)
 * Status: stress-tested against direct polynomial evaluation
 */
#pragma once

#include "../number-theory/ModPow.h"

vector<ll> coefficients(vector<ll> y) {
	int n = sz(y);
	vector<ll> inv(n, 1);
	rep(k,2,n) inv[k] = mod - mod / k * inv[mod % k] % mod;

	// Divided differences at consecutive integers
	rep(k,1,n)
		for (int i = n-1; i >= k; --i)
			y[i] = (y[i] - y[i-1] + mod) * inv[k] % mod;

	// Expand the Newton form via Q <- y[k] + (x-k)Q
	for (int k = n-2; k >= 0; --k)
		rep(j,k,n-1)
			y[j] = (y[j] + (mod - k) * y[j+1]) % mod;
	return y;
}
