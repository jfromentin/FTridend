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

#ifndef PYTHON_BSET_HPP
#define PYTHON_BSET_HPP

#include <Python.h>
#include <sstream>
#include "../kernel/bset.hpp"
#include "doc/bset.hpp"

//***************
//* BSet object *
//***************

typedef struct {
  PyObject_HEAD
  BSet data;
} BSetObject;

//-----------------
// Python operator
//-----------------

int BSetInit(BSetObject*, PyObject*, PyObject*);
PyObject* PyObjectFromCpp(const BSet& p);
Py_hash_t BSetHash(BSetObject*);
PyObject* BSetRepr(BSetObject*);


//------------------
// Member functions
//------------------

PyObject* BSet_size(BSetObject*, PyObject*);
PyObject* BSet_leaves(BSetObject*, PyObject*);
PyObject* BSet_layer(BSetObject*, PyObject*);
PyObject* BSet_left_forests_length(BSetObject*, PyObject*);
PyObject* BSet_right_forests_length(BSetObject*, PyObject*);
PyObject* BSet_left_forest(BSetObject*, PyObject*);
PyObject* BSet_right_forest(BSetObject*, PyObject*);
PyObject* BSet_display(BSetObject*, PyObject*);
PyObject* BSet_tikz(BSetObject*, PyObject*);

static PyMethodDef BSetMethods[] = {
  {"size", (PyCFunction)BSet_size, METH_NOARGS, BSet_size_doc},
  {NULL}
};

//--------------------
// Object declaration
//--------------------

extern PyTypeObject BSetType;

//**************************
//* Inline Python operator *
//**************************

// Hash operator
inline
Py_hash_t BSetHash(BSetObject* self) {
  return self -> data.hash();
}

// Repr operator
inline
PyObject* BSetRepr(BSetObject* self) {
  string res = to_string(self -> data);
  return PyUnicode_FromString(res.c_str());
}

// FromCpp operator
inline
PyObject* PyObjectFromCpp(const BSet& cpp) {
  BSetObject* res = (BSetObject*)BSetType.tp_alloc(&BSetType, 1);
  res -> data = cpp;
  return (PyObject*)res;
}

//***************************
//* Inline member functions *
//***************************

inline PyObject* BSet_size(BSetObject* self, PyObject *Py_UNUSED(ignored)) {
  return PyLong_FromLong(self -> data.size());
}


#endif
