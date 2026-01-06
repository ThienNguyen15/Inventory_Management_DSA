#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <algorithm>
#include "test/tc_dlinkedlist.h"
#include "test/tc_xarraylist.h"
#include "test/tc_inventory.h"

using namespace std;

void (*func_ptr[16])() = {
    dlistDemo1,
    dlistDemo2,
    dlistDemo3,
    dlistDemo4,
    dlistDemo5,
    dlistDemo6,
    xlistDemo1,
    xlistDemo2,
    xlistDemo3,
    xlistDemo4,
    tc_inventory1001,
    tc_inventory1002,
    tc_inventory1003,
    tc_inventory1004,
    tc_inventory1005,
    tc_inventory1006
};

const char* testNames[16] = {
    "DLinkedList - Testcase1 (dlistDemo1)",
    "DLinkedList - Testcase2 (dlistDemo2)",
    "DLinkedList - Testcase3 (dlistDemo3)",
    "DLinkedList - Testcase4 (dlistDemo4)",
    "DLinkedList - Testcase5 (dlistDemo5)",
    "DLinkedList - Testcase6 (dlistDemo6)",
    "XArrayList - Testcase1 (xlistDemo1)",
    "XArrayList - Testcase2 (xlistDemo2)",
    "XArrayList - Testcase3 (xlistDemo3)",
    "XArrayList - Testcase4 (xlistDemo4)",
    "Inventory - Testcase1001 (tc_inventory1001)",
    "Inventory - Testcase1002 (tc_inventory1002)",
    "Inventory - Testcase1003 (tc_inventory1003)",
    "Inventory - Testcase1004 (tc_inventory1004)",
    "Inventory - Testcase1005 (tc_inventory1005)",
    "Inventory - Testcase1006 (tc_inventory1006)"
};

void run(int func_idx)
{
    cout << testNames[func_idx] << ":\n";
    func_ptr[func_idx]();
    cout << "\n--------------------------------------\n";
}

int main(int argc, char **argv)
{
    for(int i = 0; i < 15; i++)
        run(i);

    // tc_inventory1010();

    return 0;
}

// $env:Path = "C:\msys64\mingw64\bin;" + $env:Path
// Get-Command g++
// g++ -g -I include -I src -std=c++17 /src/main.cpp -o main; ./main