//****************************************************************************//
//    Copyright (C) 2026 Jean Fromentin <jean.fromentin@univ-littoral.fr>     //
//                       Pierre Catoire <catoire_research@proton.me>          //
//                                                                            //
//  This file is part of FTridend <https://github.com/jfromentin/FTridend>    //
//                                                                            //
//  FTridend is free software: you can redistribute it and/or modify it       //
//  under ethe terms of the GNU General Public License as published by the    //
//  Free Software Foundation, either version 3 of the License, or             //
//  (at your option) any later version.                                       //
//                                                                            //
//  FTridend is distributed in the hope that it will be useful, but WITHOUT   //
//  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or     //
//  FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License      //
//  for more details.                                                         //
//                                                                            //
//  You should have received a copy of the GNU General Public License along   //
//  with FTridend. If not, see <https://www.gnu.org/licenses/>.               //
//****************************************************************************//

#include "schroeder_tree.hpp"

SchroederForest SchroederTree::get_forest(int l, int al, int ar) const {
  int rh = -1;
  BSet rc[max_height + 1];
  BSet A = BSet::range(al, ar);
  for (int j = l; j <= h; ++j) {
    BSet X = A.intersection_with(c[j]).shift(1 - al);
    if (rh == -1 or X != rc[rh]) {
      rc[++ rh] = X;
    }
  }
  return SchroederForest(ar - al + 1, rh, rc);
}

Array<SchroederForest> SchroederTree::left_comb_decomposition() const {
  Array<SchroederForest> res(get_left_comb_decomposition_size());
  int k = 0;
  BSet A = c[h];
  for (int l = 1; l<= h; ++ l) {
    BSet X = A.intersection_with(c[l]);
    if (not X.is_empty()) {
      int al = X.min() + 1;
      int ar = A.max();
      res[k ++] = get_forest(l, al, ar);
      A = BSet::range(al - 2);      
    }
  }
  return res;
}

Array<SchroederForest> SchroederTree::right_comb_decomposition() const {
  Array<SchroederForest> res(get_right_comb_decomposition_size());
  int k = 0;
  BSet A = c[h];
  for (int l = 1; l<= h; ++ l) {
    BSet X = A.intersection_with(c[l]);
    if (not X.is_empty()) {
      int al = A.min();
      int ar = X.max() - 1;
      res[k ++] = get_forest(l, al, ar);
      A = BSet::range(ar + 2, n);      
    }
  }
  return res;
}

int SchroederTree::get_left_comb_decomposition_size() const {
  int res = 0;
  BSet A = c[h];
  for (int l = 1; l<= h; ++ l) {
    BSet X = A.intersection_with(c[l]);
    if (not X.is_empty()) {
      ++ res;
      int al = X.min() + 1;
      A = BSet::range(al - 2);      
    }
  }
  return res;
}

int SchroederTree::get_right_comb_decomposition_size() const {
  int res = 0;
  BSet A = c[h];
  for (int l = 1; l<= h; ++ l) {
    BSet X = A.intersection_with(c[l]);
    if (not X.is_empty()) {
      ++ res;
      int ar = X.max() - 1;
      A = BSet::range(ar + 2, n);      
    }
  }
  return res;
}

SchroederTree SchroederTree::atomic_product(const SchroederTree& t, const SchroederTree& s, const QuasiShuffle& sigma) {
  SchroederTree res; // The resut
  int nt = t.n; // Number of angles of t
  int ng = sigma.max_value(); // Graft number
  int ht = 0; // Current height in t
  int hs = 0; // Current height in s
  int h = 0; // Current height of the result
  
  // We loop on each letter of the graft word of sigma
  for (int g = 0; g <= ng; ++ g) {
    switch(sigma.graft_at(g)){
    case GLeft: // Left graft
      ++ ht;
      ++ h;
      res.c[h] = t.c[ht].union_with(s.c[hs].shift(nt));
      break;
    case GBoth: // Both graft
      ++ ht;
    case GRight: // Right graft
      ++ hs;
      // Read the left current forest of s
      int x = s.c[hs].min();
      do {
	++ h;
	res.c[h] = t.c[ht].union_with(s.c[hs].shift(nt));
	++ hs;
      } while(x == s.c[hs].min());
      // We have made an extra step in s, we move backward.
      -- hs;
      break;
    }
  }
  // Copy the remaining of t
  BSet As = s.c[s.h].shift(nt);
  ++ ht;
  for (; ht <= t.h; ++ ht) {
    res.c[++ h] = t.c[ht].union_with(As);
  }
  res.n = s.n + t.n;
  res.h = h;
  return res;
}

/*string SchroederTree::to_latex() const {
  string str = "\\begin{tikzpicture}\n";
  float x[N][N];
  
  for (int i = 0; i < n; ++ i) {
    x[0][i] = i / 4.0;
  }
  //cout << "h = " << h << endl;
  //cout << "n = " << n << endl;
  for (int y = 0; y < h; ++ y) {
    //cout << "Level " << n - y  << endl;
    int f = 1;
    int left = -1;
    for (int i = 0; i < n; ++ i) x[y + 1][i] = x[y][i];
    for (int i = 0; i < n - 1; ++ i) {
      //cout << i << ": " << f << " -> " << (f & p[y]) << endl;
      if (not (f & p[y])) {
	if (left == -1) left = i;
      }
      else if(left != -1) {
	//cout << "Fusion from " << left << " to " << i  << endl;
	float x_avg = (x[y][left] + x[y][i]) / 2;
	for (int j = left; j <= i; ++ j) x[y + 1][j] = x_avg;
	left = -1;
      }
   
      f *= 2;
    }
    if (left != -1) {
      //cout << "Fusion from " << left << " to " << n  - 1 << endl;
      float x_avg = (x[y][left] + x[y][n - 1]) / 2;
      for (int j = left; j <= n - 1; ++ j) x[y + 1][j] = x_avg;
    }
  }
    for (int y = 1; y < h; ++ y) {
    //cout << "y = " << y << endl;
    for (int i = 0; i < n; ++ i) {
      str += "\\draw (" + to_string(x[y][i]) + "," + to_string((h - y) / 4.0) + ") -- ("  + to_string(x[y + 1][i]) + "," + to_string((h - y - 1) / 4.0) + "); \n";
      //cout << x[y][i] << '\t';
    }
    //cout << endl;
  }

  str += "\\end{tikzpicture}\n";
  //cout << str << endl;
  return str;
}*/


/*PackedWord
SchroederTree::packed_word() const {
  Array<int> res(n - 1);
  for (int i = 1; i < h; ++ i) {
    int dead = p[i-1] - p[i];
    while (dead != 0) {
      int dead_angle = __builtin_ctz(dead);
      res[dead_angle] = i;
      dead -= (1 << dead_angle);
    }
  }
  return res;
}

Array<SimpleCut>
SchroederTree::simple_cuts() const {
  //display(cout);
  PackedWord w = packed_word();
  // There is exatclty h - 1 simple cuts
  Array<SimpleCut> res(h - 1);
  for (int i = 1; i < h; ++ i) {
    int dead = p[i - 1] - p[i];
    int dead_angle = __builtin_ctz(dead);
    int left = dead_angle - 1;
    if (left >= 0) {
      while (left >= 0 and w[left] <= i) -- left;
    }
    ++ left;
    int right = dead_angle + 1;
    while (right < n - 1  and w[right] <= i) ++ right;
    -- right;
    res[i - 1].left = left;
    res[i - 1].right = right;
    //cout << i - 1 << " : " << left << " -> " << right << endl;
  }
  return res;
}

void
SchroederTree::set_sub_tree(SchroederTree& t, int left, int right) const {
    int len = right - left + 1;
    int mask = ((1L << len) - 1) << left;
    t.n = len + 1;
    t.h = h;
    for (int l = 0; l <= h; ++l) {
      t.p[l] = (p[l] & mask) >> left;
    }
    t.normalize();
    t.initialize();
}

void
SchroederTree::set_root(SchroederTree& t, const Cut& c, const Array<SimpleCut>& sc) const {
  int s = c.s;
  t.n = n;
  t.h = h;
  int left[N];
  int right[N];

  for (int i = 0; i < s; ++ i) {
    left[i] = sc[c.sc[i]].left;
    right[i] = sc[c.sc[i]].right;
    t.n -= (right[i] - left[i] + 1);
  }
  char temp[N];
  for (int l = 0; l < h; ++ l) {
    Int f = 1;
    for (int j = 0; j < n - 1; ++ j) {
      temp[j] = (p[l] & f) ? '1' : '0';
      f *= 2;
    }
    //for (int j = 0; j < n - 1; ++ j) cout << temp[j] << ' ';
    //cout << " -> ";
    for (int i = 0; i < s; ++ i) {
      for (int k = left[i]; k <= right[i]; ++ k) temp[k] = 'x';
    }
    //for (int j = 0; j < n - 1; ++ j) cout << temp[j] << ' ';
    //cout << endl;
    f = 1;
    Int rp = 0;
    for (int j = 0; j < n - 1; ++ j) {
      if (temp[j] == '1') {
	rp += f;
	f *=2;
      }
      else if (temp[j] == '0') {
	f *= 2;
      }			   
    }
    t.p[l] = rp;
  }
  t.normalize();
  t.initialize();
  //cout << endl;
  //t.display(cout);
}


void SchroederTree::normalize() {
  int prev = p[0];
  int dh = 0;
  for (int l = 1; l < h; ++ l) {
    if (p[l] == prev) ++ dh;
    else {
      p[l - dh] = p[l];
      prev = p[l];
    }
  }
  h -= dh;
  }*/
  
//***********************
//* Auxiliary functions *
//***********************

/*string to_string(const SchroederTree& T) {
  string res = "[";
  for (int i = 0; i < T.height(); ++ i) {
    if (i> 0) res += ", ";
    res += to_string(T.layer(i));
  }
  return res + ']';
  }*/
