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

int test_QuasiShuffle() {
  QuasiShuffle sigma(2, 3);
  test_equal(sigma.surjection(), Array<int>({0, 1, 2, 3, 4}));
  test_equal(sigma.left(), 2);
  test_equal(sigma.right(), 3);
  test_equal(sigma.max_value(), 4);
  QuasiShuffle sigma2("LRB");
  test_equal(sigma2.left(), 2);
  test_equal(sigma2.right(), 2);
  test_equal(sigma2.max_value(), 2);
  test_equal(sigma2.surjection(), Array<int>({0, 2, 1, 2}));
  

  return 0;
}
