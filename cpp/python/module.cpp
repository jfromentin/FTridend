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

#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include "bset.hpp"
#include "schroeder_forest.hpp"
//#include "schroeder_forest.hpp"
//#include "schroeder_vector.hpp"

static PyModuleDef ftridend_module = {
  .m_base = PyModuleDef_HEAD_INIT,
  .m_name = "ftridend",
  .m_doc = "Module for the free tridendriform algebra.",
  .m_size = -1,
};

PyMODINIT_FUNC
PyInit_ftridend(void)
{
  PyObject *m;
  if (PyType_Ready(&BSetType) < 0) return NULL;
  if (PyType_Ready(&SchroederForestType) < 0) return NULL;
  //if (PyType_Ready(&SchroederForestType) < 0) return NULL;
  //if (PyType_Ready(&SchroederVectorType) < 0) return NULL;
  
  m = PyModule_Create(&ftridend_module);
  if (m == NULL) return NULL;
  
  if (PyModule_AddObjectRef(m, "BSet", (PyObject *)&BSetType) < 0) {
    Py_DECREF(m);
    return NULL;
  }
  if (PyModule_AddObjectRef(m, "SchroederForest", (PyObject *)&SchroederForestType) < 0) {
    Py_DECREF(m);
    return NULL;
  }
  /*if (PyModule_AddObjectRef(m, "SchroederVector", (PyObject *)&SchroederVectorType) < 0) {
    Py_DECREF(m);
    return NULL;
    }*/

  return m;
}
