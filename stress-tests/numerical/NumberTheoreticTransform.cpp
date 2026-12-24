#include "../utilities/template.h"

#include "../../content/numerical/NumberTheoreticTransform.h"

vl simpleConv(vl a, vl b) {
	int s = sz(a) + sz(b) - 1;
	if (a.empty() || b.empty()) return {};
	vl c(s);
	rep(i,0,sz(a)) rep(j,0,sz(b))
		c[i+j] = (c[i+j] + (ll)a[i] * b[j]) % nttMod;
	for(auto &x: c) if (x < 0) x += nttMod;
	return c;
}

int ra() {
	static unsigned X;
	X *= 123671231;
	X += 1238713;
	X ^= 1237618;
	return (X >> 1);
}

int main() {
	assert(modpow(2, 30) == 73741817);
	assert(modpow(2, 30, nttMod) == 75497471);
	for (int n = 1; n <= 1024; n *= 2) {
		vl a(n, nttMod-1), b(n+1, 2);
		assert(conv(a, b) == simpleConv(a, b));
	}
	vl a, b;
	rep(it,0,6000) {
		a.resize(ra() % 10);
		b.resize(ra() % 10);
		for(auto &x: a) x = (ra() % 100 - 50+nttMod)%nttMod;
		for(auto &x: b) x = (ra() % 100 - 50+nttMod)%nttMod;
		assert(simpleConv(a, b) == conv(a, b));
		a.resize(16);
		vl a2 = a;
		ntt(a2);
		rep(k,0,sz(a2)) {
			ll sum = 0;
			rep(x,0,sz(a2)) {
				ll w = modpow(root, k*x*(nttMod-1)/sz(a), nttMod);
				sum = (sum + a[x]*w) % nttMod;
			}
			assert(sum == a2[k]);
		}
	}
	cout << "Tests passed!" << endl;
}
