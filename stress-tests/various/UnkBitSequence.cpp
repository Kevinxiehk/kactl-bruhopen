#include "../utilities/template.h"
#include "../../content/various/UnkBitSequence.h"

int main() {
	UnkBitSequence u;
	auto test = [&](const vector<bool>& bits, int expected) {
		int calls = 0;
		auto ans = u.findBitSequence(sz(bits), [&](const vi& ids) {
			calls++;
			assert(!ids.empty());
			int sum = 0, prev = -1;
			for (int i : ids) {
				assert(prev < i && i < sz(bits));
				sum += bits[i];
				prev = i;
			}
			return sum;
		});
		assert(ans == bits);
		assert(calls == expected && u.qcnt == calls);
	};

	const vi small = {0, 1, 2, 4, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8, 16};
	rep(n,0,sz(small)) rep(mask,0,1<<n) {
		vector<bool> bits(n);
		rep(i,0,n) bits[i] = (mask >> i) & 1;
		test(bits, small[n]);
	}

	mt19937 rng(42);
	auto randomBits = [&](int n) {
		vector<bool> bits(n);
		rep(i,0,n) bits[i] = rng() & 1;
		return bits;
	};
	rep(k,4,11) {
		int q = 1 << k, cap = 1 + k*q/2;
		test(vector<bool>(cap, true), q);
		test(randomBits(cap-1), q);
		test(randomBits(cap+1), 2*q);
	}
	for (auto [n, q] : vector<pii>{{100, 64}, {500, 256}, {1000, 256},
			{5000, 1024}, {10000, 2048}})
		test(randomBits(n), q);
	cout << "Tests passed!" << endl;
}
