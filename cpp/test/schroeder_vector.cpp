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

#include "schroeder_vector.hpp"

int test_SchroederVector() {
  SchroederTree t_empty;
  SchroederTree t1= {{}, {4, 6}, {4, 5, 6}, {1, 4, 5, 6}, {1, 2, 3, 4, 5, 6}};
  SchroederTree t2 = {{}, {2}, {2, 4, 5}, {2, 3, 4, 5}, {1, 2, 3, 4, 5}};
  SchroederVector<int> u = t1;
  test_equal(to_string(u), "[{}, {4, 6}, {4, 5, 6}, {1, 4, 5, 6}, {1, 2, 3, 4, 5, 6}]");
  u.add(t2, -2);
  test_equal(to_string(u), "-2 * [{}, {2}, {2, 4, 5}, {2, 3, 4, 5}, {1, 2, 3, 4, 5}] + [{}, {4, 6}, {4, 5, 6}, {1, 4, 5, 6}, {1, 2, 3, 4, 5, 6}]");
  u.add(t_empty, 0);
  test_equal(to_string(u), "-2 * [{}, {2}, {2, 4, 5}, {2, 3, 4, 5}, {1, 2, 3, 4, 5}] + [{}, {4, 6}, {4, 5, 6}, {1, 4, 5, 6}, {1, 2, 3, 4, 5, 6}]");
  u.add(t_empty, 1);
  test_equal(to_string(u), "[{}] -2 * [{}, {2}, {2, 4, 5}, {2, 3, 4, 5}, {1, 2, 3, 4, 5}] + [{}, {4, 6}, {4, 5, 6}, {1, 4, 5, 6}, {1, 2, 3, 4, 5, 6}]");
  test_equal(u.is_zero(), false);
  u.add(t1, -1);
  u.add(t2, 2);
  test_equal(to_string(u), "[{}]");
  test_equal(u.is_zero(), false);
  u.add(t_empty, -1);
  test_equal(u.is_zero(), true);
  test_equal(to_string(u), "0");

  return 0;
}
