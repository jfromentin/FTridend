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

#ifndef QUASI_SHUFFLE_HPP
#define QUASI_SHUFFLE_HPP

#include "array.hpp"
#include "common.hpp"

enum QSType {QSBase, QSLeft, QSMiddle, QSRight};
enum GType {GLeft = 1, GRight = 2, GBoth = 3};

class QuasiShuffle{
private:
  int l, r;
  int vmax;
  int data[N];
public:
  QuasiShuffle();
  QuasiShuffle(int l, int r);
  QuasiShuffle(const QuasiShuffle& tau, QSType type); 
  int left() const;
  int right() const;
  int max_value() const;
  Array<int> surjection() const;
  GType graft_at(int i) const;
  Array<GType> graft_word() const;
};

inline QuasiShuffle::QuasiShuffle() {
  l = 0;
  r = 0;
  vmax = 0;
}

inline QuasiShuffle::QuasiShuffle(int ll, int rr) {
  l = ll;
  r = rr;
  for (int i = 0; i < l + r; ++ i) {
    data[i] = i;
  }
  vmax = l + r - 1;
}

inline int
QuasiShuffle::left() const {
  return l;
}

inline int
QuasiShuffle::right() const {
  return r;
}

inline int
QuasiShuffle::max_value() const {
  return vmax;
}

#endif

