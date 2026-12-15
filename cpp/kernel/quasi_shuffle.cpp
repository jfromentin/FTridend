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

#include "quasi_shuffle.hpp"

QuasiShuffle::QuasiShuffle(string G) {
  vmax = G.size() - 1;
  l = 0; r = 0;
  for (int i = 0; i <= vmax; ++ i) {
    switch(G[i]) {
    case 'L':
      ++ l;
      break;
    case 'R':
      ++ r;
      break;
    case 'B':
      ++ r; ++ l;
      break;
    default:
      assert(false);
    }
  }
  int il = 0;
  int ir = 0;
  for (int i = 0; i <= vmax; ++ i) {
    switch(G[i]) {
    case 'L':
      data[il ++] = i;
      break;
    case 'R':
      data[l + (ir ++)] = i;
      break;
    case 'B':
      data[il ++] = i;
      data[l + (ir ++)] = i;
      break;
    default:
      assert(false);
    }
  }
}

QuasiShuffle::QuasiShuffle(const QuasiShuffle& tau, QSType type) {
 int i, k, ntau;
  vmax = tau.vmax + 1;
  switch(type) {
  case QSLeft:
    l = tau.l + 1;
    r = tau.r;
    data[0] = 0;
    ntau = l + r - 1;
    for (i = 0; i < ntau; ++ i) {
      data[i + 1] = tau.data[i] + 1;
    }
    break;
  case QSMiddle:
    l = tau.l + 1;
    r = tau.r + 1;
    data[0] = 0;
    data[l] = 0;
    ntau = l + r - 2;
    k = 1;
    for (i = 0; i < ntau; ++ i) {
      if (k == l) ++ k;
      data[k] = tau.data[i] + 1;
      ++ k;
    }
    break;
  case QSRight:
    l = tau.l;
    r = tau.r + 1;
    data[l] = 0;
    ntau = l + r - 1;
    k = 0;
    for (i = 0; i < ntau; ++ i) {
      if (k == l) ++k;
      data[k] = tau.data[i] + 1;
      ++ k;
    }
    break;
  default:
    assert(false);
    break;
  }
}

Array<int>
QuasiShuffle::surjection() const {
  Array<int> res(l + r);
  for (int i = 0; i < l + r; ++ i) {
    res[i] = data[i];
  }
  return res;
}

GType
QuasiShuffle::graft_at(int i) const {
  int res = 0;
  int j = 0;
  for(; j < l; ++ j) {
    if (data[j] == i) {
      res = GLeft;
    }
  }
  for(; j < l + r; ++ j) {
    if (data[j] == i) {
      res += GRight;
      break;
    }
  }
  return GType(res);
  
}

Array<GType>
QuasiShuffle::graft_word() const {
  Array<GType> res(vmax + 1);
  for (int i = 0; i < vmax + 1; ++ i) {
    res[i] = graft_at(i);
  }
  return res;
}

void QuasiShuffleIterator::initialize(int l, int r) {
  if (l == 0 or r == 0) {
    type = QSBase;
    sigma = QuasiShuffle(l, r);
    tau_iter = nullptr;
  }
  else {
    switch(p) {
    case PLeft:
    case PLeftMiddle:
    case PAll:
      type = QSLeft;
      tau_iter = new QuasiShuffleIterator(l - 1, r);
      break;
    case PMiddle:
    case PRightMiddle:
      type = QSMiddle;
      tau_iter = new QuasiShuffleIterator(l - 1, r - 1);
      break;
    case PRight:
      type = QSRight;
      tau_iter = new QuasiShuffleIterator(l, r - 1);
      break;
    default:
      assert(false);
    }
    sigma = QuasiShuffle(tau_iter -> get(), type);
  }
}


bool QuasiShuffleIterator::next() {
  if (type == QSBase) return false;
  if (not tau_iter -> next()) {
    int l = sigma.left();
    int r = sigma.right();
    switch(type) {
    case QSLeft:
      if (p == PLeft) return false;
      type = QSMiddle;
      delete tau_iter;
      tau_iter = new QuasiShuffleIterator(l - 1, r - 1);
      
      break;
    case QSMiddle:
      if (p == PMiddle or p == PLeftMiddle) return false;
      type = QSRight;
      delete tau_iter;
      tau_iter = new QuasiShuffleIterator(l, r - 1);
      
      break;
    default:
      return false;
    }
  }
  sigma = QuasiShuffle(tau_iter -> get(), type);
  return true;
  
}

