#include "../utilities/template.h"

#include "../../content/number-theory/ModSqrt.h"

int main() {
	rep(p,2,10000) {
		bool prime = true;
		rep(i,2,p) if (p % i == 0) prime = false;
		if (!prime) continue;
		vector<bool> square(p);
		rep(i,0,p) square[i*i % p] = true;
		rep(a,0,p) {
			ll x = sqrt(a, p);
			if (!square[a]) { assert(x == -1); continue; }
			assert(0 <= x && x < p);
			assert(x * x % p == a);
		}
	}
	cout<<"Tests passed!"<<endl;
}
