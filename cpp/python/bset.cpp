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

#include "bset.hpp"

//***************
//* Python type *
//***************

PyMethodDef BSetMethods[] = {
  {"size", (PyCFunction)BSet_size, METH_NOARGS, BSet_size_doc},
  {NULL}
};

PyTypeObject BSetType = {
  .ob_base = PyVarObject_HEAD_INIT(NULL, 0)
  .tp_name = "ftridend.BSet",
  .tp_basicsize = sizeof(BSetObject),
  .tp_itemsize = 0,
  .tp_repr = (reprfunc)BSetRepr,
  .tp_hash = (hashfunc)BSetHash,
  .tp_flags = Py_TPFLAGS_DEFAULT,
  .tp_doc = PyDoc_STR("BSet"),
  .tp_methods = BSetMethods,
  .tp_init = (initproc)BSetInit,
  .tp_new = PyType_GenericNew,
};

//********************
//* Python operators *
//********************

//----------------
// Initialisation
//----------------

int BSetInit(BSetObject* self, PyObject* args, PyObject* Py_UNUSED(ignored)) {
  PyObject* ob = NULL;
  if (PyArg_UnpackTuple(args, "BSetInit", 0, 1, &ob)) {
    if (ob == NULL) {
      // Call empty constructor
      return 0;
    }
    /*else {
      if (PyList_CheckExact(ob)) {
	Int h = PyList_Size(ob) + 1;
	Int v = PyLong_AsLong(PyList_GetItem(ob, 0));
	Int n = popcount(v) + 1;
	self -> data.sage_init(h, n);
	self -> data.sage_set_value(0, v);
	for (int i = 1; i < h - 1; ++ i) {
	  v = PyLong_AsLong(PyList_GetItem(ob,i));
	  self -> data.sage_set_value(i, v);
	}
	if (not self -> data.validate()) {
	  PyErr_SetString(PyExc_AttributeError, "The chain is not valid");
	  return -1;
	}
	self -> data.initialize();
	return 0;
      }
      PyErr_SetString(PyExc_AttributeError, "A list of integer is required");
      return -1;
      }*/
     PyErr_SetString(PyExc_AttributeError, "Not implemented");
     return -1;
  }
  PyErr_SetString(PyExc_AttributeError, "At most one argument is required");
  return -1;
}

//********************
//* Member functions *
//********************
