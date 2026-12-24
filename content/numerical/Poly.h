/**
 * Author: cp-algorithms, ChatGPT and Copilot, rewritten by OpenAI Codex
 * Date: 2026-01-29, revised 2026-12-24
 * Source: Team FPS template
 * Description: Polynomials modulo $998244353$, constant term first.
 *  Store coefficients in $[0,nttMod)$. modxk(n) truncates or pads
 *  to $n$ terms. For the series routines use $0 \le n \le 2^{22}$.
 * Usage: poly f{1, 2}; f *= 3; // 3 + 6x
 * Time: O(n \log n) for multiplication, O(n) otherwise
 * Status: stress-tested against naive arithmetic
 */
#pragma once

#include "NumberTheoreticTransform.h"

struct poly : vl {
	using vl::vl;
	poly(vl a) : vl(move(a)) {}
	poly modxk(int n) const {
		poly a(n);
		std::copy_n(begin(), min(n, sz(*this)), a.begin());
		return a;
	}
	poly add(const poly& b, ll sign) const {
		poly a = modxk(max(sz(*this), sz(b)));
		rep(i,0,sz(b))
			a[i] = (a[i] + sign*b[i] + nttMod) % nttMod;
		return a;
	}
	poly operator+(const poly& b) const { return add(b, 1); }
	poly operator-(const poly& b) const { return add(b, -1); }
	poly operator*(const poly& b) const { return conv(*this,b); }
	poly operator+(ll c) const {
		return *this + poly{(c % nttMod + nttMod) % nttMod};
	}
	poly operator-(ll c) const { return *this + (-(c%nttMod)); }
	poly operator*(ll c) const {
		c = (c % nttMod + nttMod) % nttMod;
		poly a = *this;
		for (ll& x : a) x = x * c % nttMod;
		return a;
	}
	template<class T>
	poly& operator+=(const T& b) { return *this = *this + b; }
	template<class T>
	poly& operator-=(const T& b) { return *this = *this - b; }
	template<class T>
	poly& operator*=(const T& b) { return *this = *this * b; }
	poly deriv() const {
		poly a(sz(*this) ? sz(*this)-1 : 0);
		rep(i,1,sz(*this)) a[i-1] = i * (*this)[i] % nttMod;
		return a;
	}
	poly integ() const {
		poly a(sz(*this)+1);
		vl inv(sz(a), 1);
		rep(i,2,sz(a))
			inv[i] = nttMod - nttMod/i * inv[nttMod%i] % nttMod;
		rep(i,1,sz(a)) a[i] = (*this)[i-1] * inv[i] % nttMod;
		return a;
	}
	friend ostream& operator<<(ostream& os, const poly& f) {
		if (f.empty()) return os << 0;
		os << f[0];
		rep(i,1,sz(f)) os << " + " << f[i] << "x^" << i;
		return os;
	}
};
