/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source:
 * Description:\\
\begin{minipage}{75mm}
 Returns a vector with the vertices of a polygon with everything to the left of the line going from s to e cut away.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-6mm}
\includegraphics[width=\textwidth]{content/geometry/PolygonCut}
\vspace{-6mm}
\end{minipage}
 * Usage:
 *  p = polygonCut(p, P(0,0), P(1,0));
 *  // Intersect convex CCW polygons. Result in a.
 *  // Point or edge contact may be lost.
 *  if (sz(a) < sz(b)) swap(a, b);
 *  rep(i,0,sz(b))
 *    a = polygonCut(a, b[i], i ? b[i-1] : b.back());
 * Time: O(n) per cut, O(nm) to intersect two convex polygons
 *  with $n$ and $m$ vertices.
 * Status: tested but not extensively
 */
#pragma once

#include "Point.h"

typedef Point<double> P;
vector<P> polygonCut(const vector<P>& poly, P s, P e) {
	vector<P> res;
	rep(i,0,sz(poly)) {
		P cur = poly[i], prev = i ? poly[i-1] : poly.back();
		auto a = s.cross(e, cur), b = s.cross(e, prev);
		if ((a < 0) != (b < 0))
			res.push_back(cur + (prev - cur) * (a / (a - b)));
		if (a < 0)
			res.push_back(cur);
	}
	return res;
}
