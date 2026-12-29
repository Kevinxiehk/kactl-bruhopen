#include "../utilities/template.h"
#include "../../content/geometry/HalfPlaneIntersection.h"
#include "../../content/geometry/PolygonArea.h"
#include "../../content/geometry/PolygonCut.h"

namespace hull {
#include "../../content/geometry/ConvexHull.h"
}

using Poly = vector<P>;

vector<pair<P, P>> edges(Poly p) {
	rotate(p.begin(), min_element(all(p)), p.end());
	vector<pair<P, P>> h;
	rep(i,0,sz(p)) h.emplace_back(p[i], p[(i+1)%sz(p)]);
	assert(is_sorted(all(h), hpLess<P>));
	return h;
}

// Strict convex inputs. Each contained vertex or proper
// crossing is an extreme point of the intersection.
Poly brute(Poly a, Poly b) {
	set<P> pts;
	rep(t,0,2) {
		for (P p : a) {
			bool in = true;
			rep(i,0,sz(b))
				if (b[i].cross(b[(i+1)%sz(b)], p) < 0) in = false;
			if (in) pts.insert(p);
		}
		swap(a, b);
	}
	rep(i,0,sz(a)) rep(j,0,sz(b)) {
		P p = a[i], q = b[j];
		P u = a[(i+1)%sz(a)] - p, v = b[(j+1)%sz(b)] - q;
		double d = u.cross(v);
		if (!d) continue;
		double s = (q-p).cross(v)/d, t = (q-p).cross(u)/d;
		if (0 < s && s < 1 && 0 < t && t < 1)
			pts.insert(p + u*s);
	}
	return {all(pts)};
}

void check(Poly a, Poly b, Poly expected) {
	if (sz(expected) < 3) expected.clear();
	rep(t,0,2) {
		auto A = edges(a), B = edges(b);
		vector<pair<P, P>> h;
		merge(all(A), all(B), back_inserter(h), hpLess<P>);
		auto c = halfPlaneIntersection(h, 1e-9, true);
		assert(c == halfPlaneIntersection(h));
		assert(sz(c) == sz(expected));
		for (P p : expected) {
			bool found = false;
			for (P q : c) if ((p-q).dist() < 1e-8) found = true;
			assert(found);
		}
		int n = sz(c);
		if (n >= 3) rep(i,0,n)
			assert(c[i].cross(c[(i+1)%n], c[(i+2)%n]) > 0);
		Poly clip = a;
		rep(i,0,sz(b))
			clip = polygonCut(clip, b[i], i ? b[i-1] : b.back());
		auto area = [](Poly& p) {
			return sz(p) < 3 ? 0.0 : polygonArea2(p)/2;
		};
		assert(abs(area(c) - area(clip)) < 1e-8);
		swap(a, b);
	}
}

Poly gen(int grid) {
	for (;;) {
		vector<hull::P> pts(3 + rand()%16);
		for (auto& p : pts) p = hull::P(rand()%grid, rand()%grid);
		Poly a;
		for (auto p : hull::convexHull(pts)) a.emplace_back(p.x, p.y);
		if (sz(a) < 3) continue;
		rotate(a.begin(), a.begin()+rand()%sz(a), a.end());
		return a;
	}
}

int main() {
	Poly a = {P(0,0), P(4,0), P(4,4), P(0,4)};
	Poly b = {P(1,1), P(3,1), P(2,3)};
	check(a, a, a);
	check(a, b, b);
	check(a, {P(4,4), P(6,4), P(4,6)}, {});
	check(a, {P(4,1), P(6,2), P(4,3)}, {});
	check(a, {P(2,1), P(5,1), P(5,5), P(2,5)},
	         {P(2,1), P(4,1), P(4,4), P(2,4)});
	check(a, {P(5,1), P(6,2), P(5,3)}, {});
	check(a, {P(0,0), P(2,0), P(4,0), P(4,4), P(0,4)}, a);
	rep(it,0,30000) {
		int grid = 2 + rand()%30;
		Poly p = gen(grid), q = gen(grid);
		check(p, q, brute(p, q));
	}
	cout << "Tests passed!" << endl;
}
