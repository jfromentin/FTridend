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

#include "schroeder_tensor.hpp"

int test_SchroederTensor() {
  SchroederTree t_empty;
  SchroederTree t1= {{}, {4, 6}, {4, 5, 6}, {1, 4, 5, 6}, {1, 2, 3, 4, 5, 6}};
  SchroederTree t2 = {{}, {2}, {2, 4, 5}, {2, 3, 4, 5}, {1, 2, 3, 4, 5}};
  SchroederTensor<int> T1;
  test_equal(to_string(T1), "0");
  test_equal(T1.is_zero(), true);
  T1.add(t_empty, t_empty);
  test_equal(to_string(T1), "[[]]⊗[[]]");
  test_equal(T1.is_zero(), false);
  T1.add(t1, t_empty, 2);
  test_equal(to_string(T1), "2 * [[], [4, 6], [4, 5, 6], [1, 4, 5, 6], [1, 2, 3, 4, 5, 6]]⊗[[]] + [[]]⊗[[]]");
  T1.add(t_empty, t2, -1);
  test_equal(to_string(T1), "- [[]]⊗[[], [2], [2, 4, 5], [2, 3, 4, 5], [1, 2, 3, 4, 5]] + 2 * [[], [4, 6], [4, 5, 6], [1, 4, 5, 6], [1, 2, 3, 4, 5, 6]]⊗[[]] + [[]]⊗[[]]");
  SchroederVector<int> u(t_empty);
  u.add(t1, 2);
  SchroederVector<int> v(t_empty);
  v.add(t2, -1);
  SchroederTensor<int> T2;
  T2.add(u, t_empty);
  test_equal(to_string(T2), "[[]]⊗[[]] + 2 * [[], [4, 6], [4, 5, 6], [1, 4, 5, 6], [1, 2, 3, 4, 5, 6]]⊗[[]]");
  T1.add(T2, -1);
  test_equal(to_string(T1), "- [[]]⊗[[], [2], [2, 4, 5], [2, 3, 4, 5], [1, 2, 3, 4, 5]]");
  SchroederTensor<int> T3;
  T3.add(T2);
  T2.add(T3, -1);
  test_equal(T2.is_zero(), true);
  return 0;
}
