#include <iostream>
//#include "list/XArrayList.h"
#include "list/DLinkedList.h"
//#include "app/inventory.h"
//#include "test/extra_tc_xarraylist.h"
#include "test/extra_tc_dlinkedlist.h"
//#include "test/extra_tc_inventory.h"

using namespace std;

bool (*testcase[])() = {
	nullptr,
	extra_tc_dlinkedlist41,
	extra_tc_dlinkedlist42,
	extra_tc_dlinkedlist43,
	extra_tc_dlinkedlist44,
	extra_tc_dlinkedlist45,
	extra_tc_dlinkedlist46,
	extra_tc_dlinkedlist47,
	extra_tc_dlinkedlist48,
	extra_tc_dlinkedlist49,
	extra_tc_dlinkedlist50,
	extra_tc_dlinkedlist51,
	extra_tc_dlinkedlist52,
	extra_tc_dlinkedlist53,
	extra_tc_dlinkedlist54,
	extra_tc_dlinkedlist55,
	extra_tc_dlinkedlist56,
	extra_tc_dlinkedlist57,
	extra_tc_dlinkedlist58,
	extra_tc_dlinkedlist59,
	extra_tc_dlinkedlist60,
	extra_tc_dlinkedlist61,
	extra_tc_dlinkedlist62,
	extra_tc_dlinkedlist63,
	extra_tc_dlinkedlist64,
	extra_tc_dlinkedlist65,
	extra_tc_dlinkedlist66,
	extra_tc_dlinkedlist67,
	extra_tc_dlinkedlist68,
	extra_tc_dlinkedlist69,
	extra_tc_dlinkedlist70,
	extra_tc_dlinkedlist71,
	extra_tc_dlinkedlist72,
	extra_tc_dlinkedlist73,
	extra_tc_dlinkedlist74,
	extra_tc_dlinkedlist75,
	extra_tc_dlinkedlist76,
	extra_tc_dlinkedlist77,
	extra_tc_dlinkedlist78,
	extra_tc_dlinkedlist79,
	extra_tc_dlinkedlist80,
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