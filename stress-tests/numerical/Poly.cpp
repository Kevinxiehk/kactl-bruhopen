#include "../utilities/template.h"
#include <bits/extc++.h> // Also declares __gnu_cxx::copy_n.
#include "../../content/numerical/PolyPow.h"
#include "../../content/numerical/PolySqrt.h"

const ll P = 998244353;
poly mul(const poly& a, const poly& b, int n) {
	poly c(n);
	rep(i,0,min(n,sz(a))) rep(j,0,min(n-i,sz(b)))
		c[i+j] = (c[i+j] + a[i]*b[j]) % P;
	return c;
}

int main() {
	poly p{1, 2};
	p = p;
	assert(p == poly({1, 2}));
	ostringstream out;
	out << p;
	assert(out.str() == "1 + 2x^1");
	(p *= 2) += 1;
	assert(p == poly({3, 4}));
	p -= 2;
	assert(p * -1 == poly({P-1, P-4}));
	p += p;
	p *= p;
	assert(p == poly({4, 32, 64}));
	assert(p.modxk(2) == poly({4, 32}));
	assert(p.modxk(0).empty());
	assert(poly{1}.modxk(3) == poly({1, 0, 0}));
	assert(polyInv({1}, 4) == poly({1, 0, 0, 0}));
	assert(polyExp({}, 3) == poly({1, 0, 0}));
	assert(polyLog({1}, 3) == poly(3));
	assert(polyPow({}, 0, 3) == poly({1, 0, 0}));
	assert(polyPow({0, 2, 1}, 2, 5) == poly({0, 0, 4, 4, 1}));
	assert(polyPow({0, 1}, LLONG_MAX, 2) == poly(2));
	assert(polyPow({1, 1}, LLONG_MAX, 2) == poly({1, LLONG_MAX%P}));
	assert(polyPow({1}, 0, 0).empty());
	assert(polyInv({1}, 0).empty() && polyLog({1}, 0).empty());
	assert(polyExp({}, 0).empty());
	assert(polySqrt({0, 1}, 4).empty());
	assert(polySqrt({3}, 4).empty());
	assert(polySqrt({0, 0, 3}, 4).empty());
	assert(polySqrt({0, 0, 3}, 2) == poly(2));
	assert(polySqrt({}, 4) == poly(4));
	assert(polySqrt({0, 0, 1}, 3) == poly({0, 1, 0}));

	// Check partial doubling steps with short and long inputs.
	mt19937 boundary(123);
	for (int m = 2; m <= 1024; m *= 2) rep(n,m-1,m+2) {
		for (int len : vi{1, m/2, n, n+13}) {
			poly f(len), one(n);
			for (ll& x : f) x = boundary()%P;
			f[0] = P-1;
			one[0] = 1;
			poly g = polyInv(f, n);
			assert(sz(g) == n && mul(f, g, n) == one);
		}
	}

	mt19937 rng(42);
	rep(it,0,1000) {
		int n = 1 + (int)(rng()%64);
		poly a(n), b(n), one(n), log(n), exp(n);
		for (ll& x : a) x = rng()%P;
		for (ll& x : b) x = rng()%P;
		one[0] = exp[0] = 1;
		assert(a*b == mul(a, b, 2*n-1));
		assert(a.integ().deriv() == a);
		if (!a[0]) a[0] = 1;
		poly inv = polyInv(a, n);
		assert(sz(inv) == n && mul(a, inv, n) == one);

		// log(a)' * a = a' and exp(b)' = exp(b) * b'.
		a[0] = 1; b[0] = 0;
		rep(i,1,n) {
			ll x = i*a[i] % P, y = 0;
			rep(j,1,i+1) {
				x = (x + P - j*log[j]%P * a[i-j]%P) % P;
				y = (y + j*b[j]%P * exp[i-j]) % P;
			}
			ll d = modpow(i, P-2, P);
			log[i] = x*d % P;
			exp[i] = y*d % P;
		}
		assert(polyLog(a, n) == log);
		assert(polyExp(b, n) == exp);

		int k = (int)(rng()%6);
		a[0] = rng()%P;
		if (it%2) fill_n(a.begin(), rng()%n, 0);
		poly pow = one;
		rep(i,0,k) pow = mul(pow, a, n);
		assert(polyPow(a, k, n) == pow);
		poly sq = mul(a, a, n), r = polySqrt(sq, n);
		assert(sz(r) == n && mul(r, r, n) == sq);
	}
	cout << "Tests passed!" << endl;
}
