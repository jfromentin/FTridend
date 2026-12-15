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

#ifndef KERNEL_SCHROEDER_TREE_HPP
#define KERNEL_SCHROEDER_TREE_HPP

#include "schroeder_forest.hpp"
#include "quasi_shuffle.hpp"

/*class SchroederForest;
  class SchroederTree;*/

/*struct SimpleCut{
  Int left; // left of the interval
  Int right; // right ot the interval
};


struct Cut{
  int sc[N]; // indices of simple cuts to consider
  int s; // number of simple cuts in the cuts
  int m; // maximal angle in the cut
  };*/

//! Structure giving information on how to get a sub forest of a given Shroeder tree
struct SubForestInfo{
  int l; // root level
  int al; // left angle
  int ar; // right angle
};


//! A class for levelled Schroeder tree
/** A Schroeder tree can be sees as a Schroeder Forest where the first part of the corresponding initial chain is empty.
    This is our approach here.

*/

class SchroederTree:public SchroederForest{
protected:
  //! Undefined size constant
  static const uint8_t undefined_size = -1;
  //! Size of the left comb decomposition
  uint8_t slcd;
  //! Size of the right comb decomposition
  uint8_t srcd;

  
  void compute_left_comb_decomposition_size();
  void compute_right_comb_decomposition_size();

public:
  //! Construct the empty tree
  SchroederTree();

  //! Construct a SchroederTree from an initial list
  SchroederTree(const initializer_list<initializer_list<int>>& l);
  
  //! Construct a Schroeder tree with a given height
  //! \param h the height of the tree
  //! \param n number of angles of the tree
  //! \raisewarning The SchroederTree is not correcty defined after the call of this constructor
  SchroederTree(int h, int n);

  //! Destructor
  ~SchroederTree();

  //! Return the sub Shroeder forest of the given Schroeder tree given by level, left and right angles.
  SchroederForest get_forest(int l, int al, int ar) const;

  //! Left comb decomposition
  Array<SchroederForest> left_comb_decomposition() const;

  //! Right comb decomposition
  Array<SchroederForest> right_comb_decomposition() const;

  //! Return the size of the left comb decompositon
  int left_comb_decomposition_size() const;

  //! Return the size of the left comb decompositon
  int right_comb_decomposition_size() const;

  //! Initialize the size of the left and right comb decomposition
  void initialize();
  
  //SchroederTree(const SchroederTree&, const SchroederTree&, const QuasiShuffle &sigma);
  /*  bool validate();
  void normalize();
  void initialize();*/

  //! Return the height of the tree as a levelled tree
  //int height() const;

  //! Return the number of angles of the tree
  //int angles() const;

  
  //BSet layer(Int i) const;
  //Int left_forests_length() const;
  //Int right_forests_length() const;
  //const ForestInfo& get_left_forest_info(Int i) const;
  //const ForestInfo& get_right_forest_info(Int i) const;
  //void set_left_comb_forest(SchroederForest& f, Int i) const;
  //void set_right_comb_forest(SchroederForest& f, Int i) const;
  //Array<SchroederForest> left_comb_splitting() const;
  //Array<SchroederForest> right_comb_splitting() const;

  //void display(ostream& os = cout) const;

  //string to_latex() const;
  
  // Sage functions
  //void sage_init(Int h, Int n);
  //void sage_set_value(Int i, Int v);

  //
  //size_t hash() const;
  //bool operator==(const SchroederTree&) const;
  //PackedWord packed_word() const;
  //Array<SimpleCut> simple_cuts() const;
  //void set_sub_tree(SchroederTree& t, int left, int right) const;
  //void set_root(SchroederTree& t, const Cut&, const Array<SimpleCut>&) const;
  static SchroederTree atomic_product(const SchroederTree& tl, const SchroederTree& tr, const QuasiShuffle& sigma);
};

//---------------------
// Auxiliary functions 
//---------------------

//string to_string(const SchroederTree& T);

//***************************
//* Inline member functions *
//***************************

// Construct the empty SchroederTree
inline
SchroederTree::SchroederTree():SchroederForest() {
  // Left and right decompositions are empty
  slcd = 0;
  srcd = 0;
}

// Construct a SchroederTree from an initial list
inline
SchroederTree::SchroederTree(const initializer_list<initializer_list<int>>& l):SchroederForest(l) {
  assert(c[0] == 0);
  initialize();
}

// Delete the current SchroederTree
inline
SchroederTree::~SchroederTree() {
}


inline void
SchroederTree::initialize() {
  compute_left_comb_decomposition_size();
  compute_right_comb_decomposition_size();
}

inline int
SchroederTree::left_comb_decomposition_size() const {
  return slcd;
}

inline int
SchroederTree::right_comb_decomposition_size() const {
  return srcd;
}

/*inline void
SchroederTree::sage_init(Int hh, Int nn) {
  h = hh;
  n = nn;
  delete[] ic;
  }*/

/*inline void
SchroederTree::sage_set_value(Int i, Int v) {
  assert(i < h - 1);
  p[i] = v;
  }*/

/*inline void
SchroederTree::initialize() {
  //compute_left_forest_infos();
  //compute_right_forest_infos();
}


inline int
SchroederTree::height() const {
  return h;
}

inline int
SchroederTree::angles() const {
  return n;
}

inline Int
SchroederTree::left_forests_length() const {
  return number_left_forests;
  }

inline Int
SchroederTree::right_forests_length() const {
  return number_right_forests;
  }

inline BSet
SchroederTree::layer(Int i) const {
  assert (0 <= i and i < h);
  return ic[i];
}

inline const ForestInfo&
SchroederTree::get_left_forest_info(Int i) const {

  assert (0 <= i and i < number_left_forests);
  return left_forest_infos[i];
}

inline const ForestInfo&
SchroederTree::get_right_forest_info(Int i) const {
  assert (0 <= i and i < number_right_forests);
  return right_forest_infos[i];
  }

inline size_t
SchroederTree::hash() const {
  size_t res = 0;
  for (int i = 0; i < h - 1; ++ i) res += ic[i].hash();
  return res;		    			     
}

inline bool
SchroederTree::operator==(const SchroederTree& t) const {
  if (h != t.h) return false;
  for (int i = 0; i < h - 1; ++ i) {
    if (ic[i] != t.ic[i]) return false;
  }
  return true;
  }*/
#endif
