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

#ifndef QUASI_SHUFFLE_ITERATOR_HPP
#define QUASI_SHUFFLE_ITERATOR_HPP

#include "common.hpp"
#include "quasi_shuffle.hpp"

enum PType {PLeft, PLeftMiddle, PMiddle, PRight, PRightMiddle, PAll};

class QuasiShuffleIterator {
private:
  PType p;
  QSType type;
  QuasiShuffleIterator* tau_iter;
  QuasiShuffle sigma;
  //int tab[N];
  /*int nmin, nmax;
  int n;
  int left;
  int right;
  bool next_right();*/
  void compute_left_sigma();
  void compute_middle_sigma();
  void compute_right_sigma();
  void compute_sigma();
public:
  QuasiShuffleIterator();
  QuasiShuffleIterator(int l, int r, PType ptype = PAll);
  void initialize(int l, int r);
  //void display() const;
  bool next();
  const QuasiShuffle& get() const;
  //int operator[](int i) const;
  //GType graft_type(int i) const;
  //int max_value() const;
 
  
};


inline QuasiShuffleIterator::QuasiShuffleIterator() {
  p = PAll;
  sigma = QuasiShuffle(0, 0);
  tau_iter = nullptr;
}

inline QuasiShuffleIterator::QuasiShuffleIterator(int l, int r, PType pp) {
  p = pp;
  initialize(l, r);
}

inline const QuasiShuffle&
QuasiShuffleIterator::get() const {
  return sigma;
}

			   

/*inline int QuasiShuffleIterator::operator[](int i) const {
  assert(i < l + r);
  return tab[i];
  }*/

/*inline GType QuasiShuffleIterator::graft_type(int i) const {
  int res = 0;
  int j = 0;
  for(; j < l; ++ j) {
    if (tab[j] == i) {
      res = GLeft;
    }
  }
  for(; j < l + r; ++ j) {
    if (tab[j] == i) {
      res += GRight;
      break;
    }
  }
  return GType(res);

  }*/

/*inline int QuasiShuffleIterator::max_value() const {
  int res = 0;
  for (int i = 0; i < l + r; ++ i){
    if (tab[i] > res) res = tab[i];
  }
  return res;
  }*/
  
#endif

