/**
 * Author: Codex
 * Date: 2026-12-29
 * License: CC0
 * Source: Angle sort and deque
 * Description: Each pair $(s,e)$ keeps the left side of the
 *  directed line from $s$ to $e$, with $s \ne e$. Returns the
 *  CCW polygon, or an empty vector for empty, unbounded or
 *  zero-area intersections. Add four CCW box edges to clip
 *  unbounded regions. Use floating-point coordinates.
 *  Adjust eps (distance tolerance) for thin regions.
 *  For two convex CCW polygons, rotate each to its
 *  lexicographically smallest vertex. Form directed edge
 *  lists A and B including the closing edges, then merge
 *  as below. Point and segment contacts return empty.
 * Usage:
 *  vector<pair<P, P>> h;
 *  merge(all(A), all(B), back_inserter(h), hpLess<P>);
 *  auto poly = halfPlaneIntersection(h, 1e-9, true);
 * Time: O(n \log n), or O(n) if sorted by hpLess.
 * Memory: O(n)
 * Status: stress-tested
 */
#pragma once

#include "lineIntersection.h"

template<class P>
bool hpLess(pair<P, P> a, pair<P, P> b) {
	P x = a.second - a.first, y = b.second - b.first;
	if ((x < P()) != (y < P())) return y < P();
	return x.cross(y) > 0;
}

template<class P>
vector<P> halfPlaneIntersection(vector<pair<P, P>> h,
		double eps = 1e-9, bool sorted = false) {
	using L = pair<P, P>;
	auto dir = [](L a) { return a.second - a.first; };
	auto meet = [](L a, L b) {
		return lineInter(a.first, a.second,
		                 b.first, b.second).second;
	};
	auto out = [&](L l, L a, L b) {
		P d = dir(l);
		return d.cross(meet(a, b) - l.first) <= eps*d.dist();
	};
	if (!sorted) sort(all(h), hpLess<P>);
	deque<L> q;
	rep(i,0,sz(h)) {
		L l = h[i];
		while (i+1 < sz(h) && !hpLess(l, h[i+1])) {
			L b = h[++i]; // Keep the tightest parallel line
			if (dir(l).cross(b.first - l.first) > 0) l = b;
		}
		while (sz(q) > 1 && out(l, q[sz(q)-2], q.back()))
			q.pop_back();
		while (sz(q) > 1 && out(l, q[0], q[1])) q.pop_front();
		if (sz(q) && dir(q.back()).cross(dir(l)) <= 0)
			return {}; // Gap of at least 180 degrees
		q.push_back(l);
	}
	while (sz(q) > 2 && out(q[0], q[sz(q)-2], q.back()))
		q.pop_back();
	while (sz(q) > 2 && out(q.back(), q[0], q[1]))
		q.pop_front();
	if (sz(q) < 3 || dir(q.back()).cross(dir(q[0])) <= 0)
		return {};
	vector<P> res;
	rep(i,0,sz(q)) res.push_back(meet(q[i], q[(i+1)%sz(q)]));
	return res;
}
