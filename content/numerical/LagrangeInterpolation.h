/**
 * Author: Unknown
 * Date: 2026-12-09
 * Source: Team-provided implementation
 * Description: Given $y[i]=P(i)$ for $i=0,\dots,n-1$, evaluates the
 *  unique polynomial of degree less than $n$ at $x$ modulo the prime
 *  $mod$. Requires $1 \le n \le mod$ and $0 \le y[i] < mod$.
 * Usage: interpolate({0, 1, 4}, 5) // 25
 * Time: O(n + \log mod)
 * Status: stress-tested against direct polynomial evaluation
 */
#pragma once

#include "../number-theory/ModPow.h"

ll interpolate(const vector<ll>& y, ll x) {
	int n = sz(y);
	x = (x % mod + mod) % mod;
	if (x < n) return y[x];

	vector<ll> pre(n + 1, 1), suf(n + 1, 1), invfac(n);
	rep(i,0,n) pre[i + 1] = pre[i] * (x - i) % mod;
	for (int i = n - 1; i >= 0; --i)
		suf[i] = suf[i + 1] * (x - i) % mod;

	ll fac = 1;
	rep(i,1,n) fac = fac * i % mod;
	invfac[n - 1] = modpow(fac, mod - 2);
	for (int i = n - 1; i > 0; --i)
		invfac[i - 1] = invfac[i] * i % mod;

	ll ans = 0;
	rep(i,0,n) {
		ll term = y[i] * pre[i] % mod * suf[i + 1] % mod;
		term = term * invfac[i] % mod * invfac[n - 1 - i] % mod;
		if ((n - 1 - i) & 1) term = mod - term;
		ans = (ans + term) % mod;
	}
	return ans;
}
