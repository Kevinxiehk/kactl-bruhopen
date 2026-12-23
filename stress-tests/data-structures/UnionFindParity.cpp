#include "../utilities/template.h"
#include "../../content/data-structures/UnionFindParity.h"

int main() {
	ParityUF uf(3);
	assert(uf.parity(0, 1) == -1);
	assert(uf.join(0, 1));
	assert(uf.join(1, 2));
	assert(uf.parity(0, 2) == 0);
	assert(!uf.join(0, 2));
	assert(uf.join(0, 2, 0));

	mt19937 rng(42);
	rep(n,1,41) rep(it,0,100) {
		ParityUF dsu(n);
		vector<vector<pii>> adj(n);
		uniform_int_distribution<int> vertex(0, n-1);
		rep(step,0,5*n) {
			int a = vertex(rng), b = vertex(rng), w = rng() & 1;
			vi color(n, -1), q = {a};
			color[a] = 0;
			rep(i,0,sz(q)) {
				int u = q[i];
				for (auto [v, bit] : adj[u]) if (color[v] < 0) {
					color[v] = color[u] ^ bit;
					q.push_back(v);
				}
			}
			assert(dsu.size(a) == sz(q));
			rep(v,0,n) assert(dsu.parity(a, v) == color[v]);
			bool ok = color[b] < 0 || color[b] == w;
			assert(dsu.join(a, b, w) == ok);
			if (color[b] < 0) {
				adj[a].emplace_back(b, w);
				adj[b].emplace_back(a, w);
			}
			assert(dsu.parity(b, a) == (ok ? w : color[b]));
		}
	}
	cout << "Tests passed!" << endl;
}
