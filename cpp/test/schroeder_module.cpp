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

#include "schroeder_module.hpp"

int test_SchroederModule() {
  SchroederTree t1 = {{},{1}};
  SchroederVector<int> u = SchroederModule<int>::product(t1, t1);
  test_equal(to_string(u), "[{}, {2}, {1, 2}] + [{}, {1, 2}] + [{}, {1}, {1, 2}]");
  SchroederTree t2 = {{}, {2}, {2,4,5}, {2,3,4,5}, {1,2,3,4,5}};
  SchroederVector<int> v= SchroederModule<int>::product(t2, t2);
  SchroederVector<int> vleft= SchroederModule<int>::product(t2, t2, PLeft);
  SchroederVector<int> vmiddle= SchroederModule<int>::product(t2, t2, PMiddle);
  SchroederVector<int> vright= SchroederModule<int>::product(t2, t2, PRight);
  SchroederVector<int> w;
  w.add(vleft);
  w.add(vmiddle);
  w.add(vright);
  test_equal((v == w), true);
  return 0;
}
