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

QuasiShuffle::QuasiShuffle(const QuasiShuffle& tau, QSType type) {
  ///cout << "Construct form " << to_string(tau.as_surjection()) << " with left = " << tau.l << " and right = " << tau.r << endl;;
  int i, k, ntau;
  vmax = tau.vmax + 1;
  switch(type) {
  case QSLeft:
    //cout << "<- Left conctruction" << endl;
    l = tau.l + 1;
    r = tau.r;
    data[0] = 0;
    ntau = l + r - 1;
    for (i = 0; i < ntau; ++ i) {
      data[i + 1] = tau.data[i] + 1;
    }
    break;
  case QSMiddle:
    //cout << "<- Middle conctruction" << endl;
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
    //cout << "<- Right conctruction" << endl;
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
