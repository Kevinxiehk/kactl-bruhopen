#include "../utilities/template.h"
#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/MinkowskiSum.h"

using Poly = vector<P>;

void check(Poly a, Poly b) {
	Poly sums;
	for (P x : a) for (P y : b) sums.push_back(x + y);
	auto expected = convexHull(sums);
	assert(minkowskiSum(a, b) == expected);
	assert(minkowskiSum(b, a) == expected);
}

Poly gen() {
	Poly p(1 + rand()%16);
	for (P& x : p) x = P(rand()%13 - 6, rand()%13 - 6);
	p = convexHull(p);
	rotate(p.begin(), p.begin()+rand()%sz(p), p.end());
	return p;
}

int main() {
	Poly a = {P(0,0), P(2,0), P(2,2), P(0,2)};
	check({}, a);
	check({P(-2,3)}, a);
	check(a, a);
	check({P(0,2), P(0,0)}, {P(0,-1), P(0,1)});
	check({P(0,2), P(0,0)}, {P(1,0), P(-1,0)});
	rep(i,0,30000) check(gen(), gen());
	cout << "Tests passed!" << endl;
}
