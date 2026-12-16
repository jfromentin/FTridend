import sys

def is_upper(c):
    return 'A' <= c and c <= 'Z'

def split_cpp_name(cpp):
    res = []
    cur = ""
    for c in cpp:
        if is_upper(c):
            print(c)
            if cur != "":
                print("+", cur)
                res.append(cur)
                cur = ""
        cur += c
    res.append(cur)
    return res

def filename(split):
    res = str.lower(split[0])
    for s in split[1:]:
        res += '_'
        res += str.lower(s)
    return res

if __name__ == "__main__":
    print("Init python class")
    if len(sys.argv) != 2:
        print("Error : you must specify exactly one C++ class")
        print("Example : python init_python_class.py BSet")
        exit(-1)
    else:
        cpp_class = sys.argv[1]
        split = split_cpp_name(cpp_class)
        file_base = filename(split)
        cpp_file = file_base + ".cpp"
        hpp_file = file_base + ".hpp"
        print("C++ class :", cpp_class)
        print("Split :", split)
        print("Cpp file :", cpp_file)
        # Modify empty.hpp
        file = open('empty.hpp', 'r')
        contents = file.read()
        print(contents)
        
        
