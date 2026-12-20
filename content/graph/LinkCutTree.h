/**
 * Author: Simon Lindholm, upgraded by Codex
 * Date: 2016-07-25 (upgraded 2026-12-21)
 * Source: https://github.com/ngthanhtrung23/ACM_Notebook_new/blob/master/DataStructure/LinkCutTree.h
 * Description: Dynamic forest on $[0,N)$. Link different components and
 *  cut existing edges. componentSize(u) counts vertices in $u$'s tree.
 *  subtreeSize(root, u) counts $u$ and its descendants when rooted at
 *  root, which must be in the same tree as $u$.
 * Usage: LinkCut t(3); t.link(0, 1); t.link(1, 2);
 *  t.componentSize(1); // 3
 *  t.subtreeSize(0, 1); // 2
 *  t.subtreeSize(1, 1); // 3
 * Time: All operations take amortized O(\log N).
 * Status: Stress-tested against a naive forest
 */
#pragma once

struct Node { // Splay tree. Root's pp contains tree's parent.
	Node *p = 0, *pp = 0, *c[2] = {};
	int vir = 0; // total size of virtual child subtrees
	int sum = 1; // splay subtree including virtual branches
	bool flip = 0;
	void fix() {
		sum = 1 + vir;
		for (Node* x : c) if (x) {
			x->p = this;
			sum += x->sum;
		}
	}
	void pushFlip() {
		if (!flip) return;
		flip = 0; swap(c[0], c[1]);
		if (c[0]) c[0]->flip ^= 1;
		if (c[1]) c[1]->flip ^= 1;
	}
	int up() { return p ? p->c[1] == this : -1; }
	void rot(int i, int b) {
		int h = i ^ b;
		Node *x = c[i], *y = b == 2 ? x : x->c[h], *z = b ? y : x;
		if ((y->p = p)) p->c[up()] = y;
		c[i] = z->c[i ^ 1];
		if (b < 2) {
			x->c[h] = y->c[h ^ 1];
			y->c[h ^ 1] = x;
		}
		z->c[i ^ 1] = this;
		fix(); x->fix(); y->fix();
		if (p) p->fix();
		swap(pp, y->pp);
	}
	void splay() { /// Splay this up to the root. Always finishes without flip set.
		for (pushFlip(); p; ) {
			if (p->p) p->p->pushFlip();
			p->pushFlip(); pushFlip();
			int c1 = up(), c2 = p->up();
			if (c2 == -1) p->rot(c1, 2);
			else p->p->rot(c2, c1 != c2);
		}
	}
	Node* first() { /// Return the min element of the subtree rooted at this, splayed to the top.
		pushFlip();
		return c[0] ? c[0]->first() : (splay(), this);
	}
};

struct LinkCut {
	vector<Node> node;
	LinkCut(int N) : node(N) {}

	void link(int u, int v) { // add an edge (u, v)
		assert(!connected(u, v));
		Node *x = &node[u], *y = &node[v];
		makeRoot(x); access(y);
		x->pp = y;
		y->vir += x->sum;
		y->fix();
	}
	void cut(int u, int v) { // remove an edge (u, v)
		Node *x = &node[u], *y = &node[v];
		makeRoot(y); access(x);
		assert(x->c[0] == y && !y->c[0] && !y->c[1]);
		x->c[0] = y->p = 0;
		x->fix();
	}
	bool connected(int u, int v) { // are u, v in the same tree?
		Node* nu = access(&node[u])->first();
		return nu == access(&node[v])->first();
	}
	int componentSize(int u) {
		return access(&node[u])->sum;
	}
	int subtreeSize(int root, int u) {
		makeRoot(&node[root]);
		// After access, all children of u are virtual.
		return 1 + access(&node[u])->vir;
	}
	void makeRoot(Node* u) {
		access(u)->flip ^= 1;
	}
	Node* access(Node* u) { // expose root-to-u path, splay u
		Node* last = 0;
		for (Node* x = u; x; x = x->pp) {
			x->splay();
			// Old right subtree becomes virtual, last preferred.
			if (Node* r = x->c[1]) {
				x->vir += r->sum;
				r->p = 0; r->pp = x;
			}
			if (last) {
				x->vir -= last->sum;
				last->pp = 0;
			}
			x->c[1] = last;
			x->fix();
			last = x;
		}
		u->splay();
		return u;
	}
};
