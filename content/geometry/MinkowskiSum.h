/**
 * Author: Codex
 * Date: 2026-12-29
 * License: CC0
 * Source: Merge edge vectors in polar order
 * Description: Returns the CCW convex hull of all $a_i+b_j$.
 *  Inputs are CCW convex hulls without repeated or redundant
 *  collinear vertices. Points and segments are allowed.
 *  Watch for overflow in sums and cross products.
 * Usage: auto c = minkowskiSum(a, b);
 * Time: O(n + m)
 * Memory: O(n + m)
 * Status: stress-tested
 */
#pragma once

#include "Point.h"

template<class P>
vector<P> minkowskiSum(vector<P> a, vector<P> b) {
	int n = sz(a), m = sz(b), i = 0, j = 0;
	if (!n || !m) return {};
	for (auto p : {&a, &b}) {
		auto it = min_element(p->begin(), p->end());
		rotate(p->begin(), it, p->end());
		p->push_back(p->front());
	}
	vector<P> res;
	while (i < n || j < m) {
		res.push_back(a[i] + b[j]);
		if (i == n) ++j;
		else if (j == m) ++i;
		else {
			auto c = (a[i+1]-a[i]).cross(b[j+1]-b[j]);
			i += c >= 0;
			j += c <= 0;
		}
	}
	return res;
}
