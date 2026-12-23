/**
 * Author: snowysecret, adapted by OpenAI Codex
 * Date: 2025-11-27, revised 2026-12-24
 * Source: https://codeforces.com/blog/entry/105188
 * Description: Recover $N \ge 1$ bits. ask(S) sums the bits at
 *  zero-based indices in $S$. The query count $Q$ is the least
 *  power of two satisfying $1+Q\log_2(Q)/2 \ge N$.
 *  For $N=100,500,1000,5000,10000$, $Q=64,256,256,1024,2048$.
 * Usage: UnkBitSequence u; auto b = u.findBitSequence(n, ask);
 * Time: $O(NQ)$ time, $O(N)$ space.
 * Status: stress-tested, original tested on Codeforces 1705F
 */
#pragma once

struct UnkBitSequence {
	vi mask;
	vector<bool> ans;
	int qcnt = 0;

	// Two halves of h bits, then m-1 extra bits.
	// Row 0 selects everything, row 1 the left half.
	void build(int n, int q, int i) {
		if (q == 1) { mask[0] = 1; return; }
		int m = q/2, h = (n-m+1)/2;
		build(h, m, i/2);
		// For j>0, row 2j+1 flips the left half of row 2j.
		rep(j,0,h) {
			mask[h+j] = mask[j] ^ (i == 1);
			if (i > 1) mask[j] ^= i & 1;
		}
		rep(j,1,m) mask[2*h+j-1] = !i || i == 2*j+1;
	}

	void decode(int l, int n, const vi& s) {
		int m = sz(s)/2, h = (n-m+1)/2;
		if (!m) { ans[l] = s[0]; return; }
		vi a(m), b(m);
		a[0] = s[1]; b[0] = s[0] - s[1];
		rep(i,1,m) {
			// Pair sum minus left total = 2*b[i] + extra bit.
			int x = s[2*i] + s[2*i+1] - a[0];
			b[i] = x/2; a[i] = s[2*i] - b[i];
			ans[l+2*h+i-1] = x & 1;
			b[0] -= x & 1;
		}
		decode(l, h, a);
		decode(l+h, h, b);
	}

	template<class F>
	vector<bool> findBitSequence(int n, F ask) {
		int len = 1;
		if (!n) { qcnt = 0; return {}; }
		qcnt = 1;
		while (len < n) {
			len = 2*len + qcnt - 1;
			qcnt *= 2;
		}
		mask.resize(len); ans.resize(len);
		vi s(qcnt), ids; ids.reserve(n);
		rep(i,0,qcnt) {
			build(len, qcnt, i);
			ids.clear();
			rep(j,0,n) if (mask[j]) ids.push_back(j);
			s[i] = ask(ids);
		}
		decode(0, len, s);
		ans.resize(n);
		return ans;
	}
};
