/**
 * Author: OpenAI Codex
 * Date: 2026-12-24
 * Source: folklore
 * Description: join enforces $c_a \oplus c_b=w$, returning false
 *  only on conflict (rejected). parity gives 0 if equal, 1 if
 *  opposite, $-1$ if disconnected.
 * Usage: ParityUF uf(3); uf.join(0, 1); uf.join(1, 2);
 *  uf.parity(0, 2); // 0, so uf.join(0, 2) fails
 * Time: $O(\alpha(N))$ amortized
 * Status: stress-tested against graph traversal
 */
#pragma once

#include "UnionFind.h"

struct ParityUF {
	UF uf; // 2*x and 2*x+1 represent opposite colors
	ParityUF(int n) : uf(2*n) {}
	int size(int x) { return uf.size(2*x); }
	int parity(int a, int b) {
		if (uf.sameSet(2*a, 2*b)) return 0;
		return uf.sameSet(2*a, 2*b+1) ? 1 : -1;
	}
	bool join(int a, int b, int w = 1) {
		a *= 2; b = 2*b + w;
		if (uf.sameSet(a, b^1)) return false;
		uf.join(a, b);
		uf.join(a^1, b^1);
		return true;
	}
};
