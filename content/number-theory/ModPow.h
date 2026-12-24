/**
 * Author: Noam527
 * Date: 2019-04-24
 * License: CC0
 * Source: folklore
 * Description: Returns $b^e \bmod m$ for $e \ge 0$, $1 \le m < 2^{31}$.
 * Usage: modpow(2, 10, 7) // 2
 * Time: O(\log(e+1))
 * Status: stress-tested with NTT and modular square roots
 */
#pragma once

const ll mod = 1000000007; // faster if const

ll modpow(ll b, ll e, ll m = mod) {
	b = (b % m + m) % m;
	ll ans = 1 % m;
	for (; e; b = b * b % m, e /= 2)
		if (e & 1) ans = ans * b % m;
	return ans;
}
