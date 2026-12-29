#include "../utilities/template.h"
#include "../../content/geometry/HalfPlaneIntersection.h"
#include "../../content/geometry/PolygonArea.h"
#include "../../content/geometry/PolygonCut.h"

using L = pair<P, P>;
const double eps = 1e-7;

void check(vector<L> h) {
	auto poly = halfPlaneIntersection(h);
	auto sorted = h;
	stable_sort(all(sorted), hpLess<P>);
	assert(halfPlaneIntersection(sorted, 1e-9, true) == poly);
	// For integer endpoints in [-5,5], all finite corners
	// are strictly inside this box by Cramer's rule.
	const double B = 2048;
	vector<P> ref = {P(-B,-B), P(B,-B), P(B,B), P(-B,B)};
	for (auto [s, e] : h) ref = polygonCut(ref, e, s);
	double area = sz(ref) < 3 ? 0 : polygonArea2(ref);
	for (P p : ref)
		if (max(abs(p.x), abs(p.y)) > B-eps) area = 0;
	if (area < eps) {
		assert(poly.empty());
		return;
	}
	int n = sz(poly);
	assert(n >= 3 && abs(polygonArea2(poly) - area) < eps);
	rep(i,0,n) {
		P p = poly[i];
		assert(p.cross(poly[(i+1)%n], poly[(i+2)%n]) > 0);
		for (auto [s, e] : h) assert(s.cross(e, p) >= -eps);
	}
}

int main() {
	P a(0,0), b(4,0), c(4,4), d(0,4);
	vector<L> box = {{a,b}, {b,c}, {c,d}, {d,a}};
	check({});
	check({{a,b}, {c,d}});
	check({{a,b}, {b,c}, {c,d}});
	check(box);
	for (L l : vector<L>{{a,b}, {b,a}, {a,c}, {P(0,2),P(1,2)},
	                     {P(0,5),P(1,5)}, {P(1,-1),a}}) {
		auto h = box;
		h.push_back(l);
		check(h);
	}
	mt19937 rng(42);
	auto point = []() { return P(rand()%11-5, rand()%11-5); };
	rep(it,0,50000) {
		vector<L> h;
		if (it%2) h = box;
		int n = rand()%14;
		rep(i,0,n) {
			P s = point(), e = point();
			if (s == e) continue;
			if (it%3 == 0 && s.cross(e, a) < 0) swap(s, e);
			h.emplace_back(s, e);
		}
		shuffle(all(h), rng);
		check(h);
	}
	cout << "Tests passed!" << endl;
}
