#include <iostream>
#include "list/XArrayList.h"
//#include "list/DLinkedList.h"
//#include "app/inventory.h"
#include "test/extra_tc_xarraylist.h"
//#include "test/extra_tc_dlinkedlist.h"
//#include "test/extra_tc_inventory.h"

using namespace std;

bool (*testcase[])() = {
	nullptr,
	extra_tc_xarraylist1,
	extra_tc_xarraylist2,
	extra_tc_xarraylist3,
	extra_tc_xarraylist4,
	extra_tc_xarraylist5,
	extra_tc_xarraylist6,
	extra_tc_xarraylist7,
	extra_tc_xarraylist8,
	extra_tc_xarraylist9,
	extra_tc_xarraylist10,
	extra_tc_xarraylist11,
	extra_tc_xarraylist12,
	extra_tc_xarraylist13,
	extra_tc_xarraylist14,
	extra_tc_xarraylist15,
	extra_tc_xarraylist16,
	extra_tc_xarraylist17,
	extra_tc_xarraylist18,
	extra_tc_xarraylist19,
	extra_tc_xarraylist20,
	extra_tc_xarraylist21,
	extra_tc_xarraylist22,
	extra_tc_xarraylist23,
	extra_tc_xarraylist24,
	extra_tc_xarraylist25,
	extra_tc_xarraylist26,
	extra_tc_xarraylist27,
	extra_tc_xarraylist28,
	extra_tc_xarraylist29,
	extra_tc_xarraylist30,
	extra_tc_xarraylist31,
	extra_tc_xarraylist32,
	extra_tc_xarraylist33,
	extra_tc_xarraylist34,
	extra_tc_xarraylist35,
	extra_tc_xarraylist36,
	extra_tc_xarraylist37,
	extra_tc_xarraylist38,
	extra_tc_xarraylist39,
	extra_tc_xarraylist40,
};

void runAll() {
	double grade = 0;
	for (int i = 1, n = sizeof(testcase) / sizeof(testcase[0]); i != n; ++i) {
		cout << "Testcase " << i << ": ";
		grade += testcase[i]();
	}
	cout << setprecision(2) << fixed << "Grade: " << grade / 40 * 10;
}

bool run(int i) {
	cout << "Testcase " << i << ": ";
	return testcase[i]();
}

int main(int argc, char** argv) {
	if (argc == 1) {
		runAll();
		return 0;
	} else {
		return run(stoi(argv[1]));
	}
}