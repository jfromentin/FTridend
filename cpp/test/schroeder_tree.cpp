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

int test_SchroederTree() {
  SchroederTree t_empty;
  test_equal(t_empty.height(), 0);
  test_equal(t_empty.angles(), 0);

  // Left comb decomposition
  SchroederTree t1= {{}, {4, 6}, {4, 5, 6}, {1, 4, 5, 6}, {1, 2, 3, 4, 5, 6}};
  Array<SchroederForest> lc1 = t1.left_comb_decomposition();
  test_equal(lc1.size(), 2);
  test_equal(lc1[0], SchroederForest({{2}, {1, 2}}));
  test_equal(lc1[1], SchroederForest({{}, {1, 2}}));


  // Right comb decomposition
  SchroederTree t2 = {{}, {2}, {2, 4, 5}, {2, 3, 4, 5}, {1, 2, 3, 4, 5}};
  Array<SchroederForest> rc2 = t2.right_comb_decomposition();
  test_equal(rc2.size(), 2);
  test_equal(rc2[0], SchroederForest({{}, {1}}));
  test_equal(rc2[1], SchroederForest({{2}, {1, 2}}));

 
  QuasiShuffle sigma("LRB");
  SchroederTree t = SchroederTree::atomic_product(t2, t1, sigma);
  test_equal(t.height() , 7);
  test_equal(t.angles(), 11);
  test_equal(to_string(t), "[[], [2], [2, 9, 11], [2, 9, 10, 11], [2, 4, 5, 6, 9, 10, 11], [2, 4, 5, 6, 7, 8, 9, 10, 11], [2, 3, 4, 5, 6, 7, 8, 9, 10, 11], [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]]");

  QuasiShuffle sig1("LR");
  SchroederTree t3 = {{}, {1}};
  t = SchroederTree::atomic_product(t3, t3, sig1);
  test_equal(to_string(t), "[[], [1], [1, 2]]");
  
  return 0;
}
