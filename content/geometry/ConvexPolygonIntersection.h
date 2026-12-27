/**
 * Author: Codex
 * Date: 2026-12-28
 * License: CC0
 * Source: Monotone chain sweep, hull scan from ConvexHull.h
 * Description: Intersects two convex polygons in CCW order.
 *  Use floating-point coordinates. Do not repeat the first
 *  vertex at the end. Returns the CCW hull without redundant
 *  collinear vertices, or 0, 1 or 2 points for an empty
 *  intersection, a point or a segment.
 *  Near-collinear inputs are sensitive to rounding.
 * Usage: auto c = convexIntersection(a, b);
 * Time: O(n + m)
 * Memory: O(n + m)
 * Status: stress-tested
 */
#pragma once

#include "SegmentIntersection.h"

template<class P>
vector<P> convexIntersection(vector<P> a, vector<P> b) {
	using V = vector<P>;
	if (a.empty() || b.empty()) return {};
	auto split = [](V& p) { // Lower and upper, left to right
		rotate(p.begin(), min_element(all(p)), p.end());
		p.push_back(p[0]);
		auto m = max_element(all(p));
		V lo(p.begin(), m+1), hi(m, p.end());
		reverse(all(hi));
		return array<V, 2>{std::move(lo), std::move(hi)};
	};
	auto A = split(a), B = split(b);
	V pts;
	auto add = [&](V& v) { // Merge a sorted run
		if (v.empty()) return;
		V r(sz(pts) + sz(v));
		merge(all(pts), all(v), r.begin());
		pts.swap(r);
	};
	rep(t,0,2) {
		for (auto& c : A) {
			vi ok(sz(c), 1); // Inside both chains of B
			rep(k,0,2) {
				auto& d = B[k];
				int j = 0;
				rep(i,0,sz(c)) {
					P p = c[i];
					while (j+1 < sz(d) && d[j+1] < p) ++j;
					if (p < d[0] || j+1 == sz(d) ||
					    (k ? -1 : 1)*d[j].cross(d[j+1], p) < 0)
						ok[i] = 0;
				}
				if (t) continue; // Crossings only once
				V r;
				int i = 1;
				j = 1;
				while (i < sz(c) && j < sz(d)) {
					for (P p : segInter(c[i-1], c[i], d[j-1], d[j]))
						r.push_back(p);
					if (c[i] < d[j]) ++i;
					else ++j;
				}
				add(r);
			}
			V r;
			rep(i,0,sz(c)) if (ok[i]) r.push_back(c[i]);
			add(r);
		}
		swap(A, B);
	}
	pts.erase(unique(all(pts)), pts.end());
	if (sz(pts) < 3) return pts;
	V h;
	rep(t,0,2) {
		int s = sz(h);
		for (P p : pts) {
			while (sz(h) >= s+2 &&
			       h[sz(h)-2].cross(h.back(), p) <= 0)
				h.pop_back();
			h.push_back(p);
		}
		h.pop_back();
		reverse(all(pts));
	}
	return h;
}
