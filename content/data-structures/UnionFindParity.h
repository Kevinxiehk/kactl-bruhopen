/**
 * Author: OpenAI Codex
 * Date: 2026-12-24
 * Source: folklore
 * Description: parity returns $c_a \oplus c_b$, or $-1$ if disconnected.
 * Usage: uf.join(a, b, w); // enforce c[a] ^ c[b] == w
 * Time: $O(\alpha(N))$ amortized
 * Status: stress-tested against graph traversal
 */
#pragma once

struct ParityUF {
	vi e, xr; // XOR to parent, to root after find
	ParityUF(int n) : e(n, -1), xr(n) {}
	int find(int x) {
		if (e[x] < 0) return x;
		int r = find(e[x]); xr[x] ^= xr[e[x]];
		return e[x] = r;
	}
	int size(int x) { return -e[find(x)]; }
	int parity(int a, int b) {
		return find(a) == find(b) ? xr[a] ^ xr[b] : -1;
	}
	bool join(int a, int b, int w = 1) {
		int x = find(a), y = find(b), d = xr[a] ^ xr[b] ^ w;
		if (x == y) return d == 0; // false on conflict
		if (e[x] > e[y]) swap(x, y);
		e[x] += e[y]; e[y] = x; xr[y] = d; return true;
	}
};
