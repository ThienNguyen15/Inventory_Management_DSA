#include <iostream>
#include "app/inventory.h" 

using namespace std;

void tc_inventory1001() {
    int arr[] = {1, 2, 3, 4, 5};
    List1D<int> list1D(arr, 5);
    
    cout << list1D.toString() << endl;
}

void tc_inventory1002() {
    int row0[] = {1, 2, 3};
    int row1[] = {4, 5, 6};
    int row2[] = {7, 8, 9};
    
    List1D<int> arr2D[] = { List1D<int>(row0, 3), List1D<int>(row1, 3), List1D<int>(row2, 3) };
    
    List2D<int> matrix(arr2D, 3);
    
    cout << matrix.toString() << endl;
}

void tc_inventory1003() {
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);
    
    cout << inventory.toString() << endl;
}

void tc_inventory1004(){
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);
    
    InventoryAttribute attrD1("weight", 15);
    InventoryAttribute attrD2("height", 140);
    InventoryAttribute arrD[] = { attrD1, attrD2 };
    int numAttrD = sizeof(arrD) / sizeof(arrD[0]);
    List1D<InventoryAttribute> listAttrD(arrD, numAttrD);
    inventory.addProduct(listAttrD, "Product D", 40);
    cout << "\nAfter adding Product D:" << endl;
    cout << inventory.toString() << endl;
}

void tc_inventory1005(){
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);

    List1D<string> queryResult = inventory.query("weight", 10, 20, 30, true);
    cout << "\nQuery result (weight between 10 and 20, quantity >= 30):" << endl;
    cout << queryResult << endl;
}

void tc_inventory1006(){
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);

    inventory.addProduct(listAttrA, "Product A", 20);
    cout << "\nAfter adding duplicate of Product A:" << endl;
    cout << inventory.toString() << endl;
    inventory.removeDuplicates();
    cout << "\nAfter removing duplicates:" << endl;
    cout << inventory.toString() << endl;
}

void tc_inventory1007() {
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);
    
    cout << "Before updateQuantity:" << endl;
    cout << inventory.toString() << endl;
    
    inventory.updateQuantity(0, 45);
    
    cout << "\nAfter updateQuantity (Product B quantity set to 45):" << endl;
    cout << inventory.toString() << endl;
}

void tc_inventory1008() {
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numAttrA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listAttrA(arrA, numAttrA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numAttrB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listAttrB(arrB, numAttrB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numAttrC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listAttrC(arrC, numAttrC);

    List1D<InventoryAttribute> attributesArray[3] = { listAttrA, listAttrB, listAttrC };
    List2D<InventoryAttribute> attributesMatrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);

    InventoryManager inventory(attributesMatrix, productNames, quantities);
    
    cout << "Before removeProduct (removing Product B):" << endl;
    cout << inventory.toString() << endl;
    
    inventory.removeProduct(1);
    
    cout << "\nAfter removeProduct:" << endl;
    cout << inventory.toString() << endl;
}

void tc_inventory1009() {
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA1[] = { attrA1, attrA2 };
    int numAttrA1 = sizeof(arrA1) / sizeof(arrA1[0]);
    List1D<InventoryAttribute> listAttrA1(arrA1, numAttrA1);
    
    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB1[] = { attrB1, attrB2, attrB3 };
    int numAttrB1 = sizeof(arrB1) / sizeof(arrB1[0]);
    List1D<InventoryAttribute> listAttrB1(arrB1, numAttrB1);
    
    List1D<InventoryAttribute> attributesArray1[2] = { listAttrA1, listAttrB1 };
    List2D<InventoryAttribute> matrix1(attributesArray1, 2);
    
    string namesArray1[] = { "Product A", "Product B" };
    List1D<string> productNames1(namesArray1, 2);
    
    int quantitiesArray1[] = { 50, 30 };
    List1D<int> quantities1(quantitiesArray1, 2);
    
    InventoryManager inv1(matrix1, productNames1, quantities1);
    cout << "Inventory 1:" << endl;
    cout << inv1.toString() << endl;
    
    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC1[] = { attrC1 };
    int numAttrC1 = sizeof(arrC1) / sizeof(arrC1[0]);
    List1D<InventoryAttribute> listAttrC1(arrC1, numAttrC1);
    
    InventoryAttribute attrD1("weight", 15);
    InventoryAttribute attrD2("height", 140);
    InventoryAttribute arrD1[] = { attrD1, attrD2 };
    int numAttrD1 = sizeof(arrD1) / sizeof(arrD1[0]);
    List1D<InventoryAttribute> listAttrD1(arrD1, numAttrD1);
    
    List1D<InventoryAttribute> attributesArray2[2] = { listAttrC1, listAttrD1 };
    List2D<InventoryAttribute> matrix2(attributesArray2, 2);
    
    string namesArray2[] = { "Product C", "Product D" };
    List1D<string> productNames2(namesArray2, 2);
    
    int quantitiesArray2[] = { 20, 40 };
    List1D<int> quantities2(quantitiesArray2, 2);
    
    InventoryManager inv2(matrix2, productNames2, quantities2);
    cout << "Inventory 2:" << endl;
    cout << inv2.toString() << endl;
    
    InventoryManager merged = InventoryManager::merge(inv1, inv2);
    
    cout << "Merged inventory:" << endl;
    cout << merged.toString() << endl;
}

void tc_inventory1010() {
    InventoryAttribute attrRow0("weight", 10);
    InventoryAttribute attrRow1("height", 100);
    InventoryAttribute arr0[] = { attrRow0, attrRow1 };
    int num0 = sizeof(arr0) / sizeof(arr0[0]);
    List1D<InventoryAttribute> list0(arr0, num0);
    
    InventoryAttribute attrRow2("weight", 20);
    InventoryAttribute attrRow3("height", 150);
    InventoryAttribute arr1[] = { attrRow2, attrRow3 };
    int num1 = sizeof(arr1) / sizeof(arr1[0]);
    List1D<InventoryAttribute> list1(arr1, num1);
    
    InventoryAttribute attrRow4("weight", 30);
    InventoryAttribute attrRow5("height", 200);
    InventoryAttribute arr2[] = { attrRow4, attrRow5 };
    int num2 = sizeof(arr2) / sizeof(arr2[0]);
    List1D<InventoryAttribute> list2(arr2, num2);
    
    InventoryAttribute attrRow6("weight", 40);
    InventoryAttribute attrRow7("height", 250);
    InventoryAttribute arr3[] = { attrRow6, attrRow7 };
    int num3 = sizeof(arr3) / sizeof(arr3[0]);
    List1D<InventoryAttribute> list3(arr3, num3);
    
    InventoryAttribute attrRow8("weight", 50);
    InventoryAttribute attrRow9("height", 300);
    InventoryAttribute arr4[] = { attrRow8, attrRow9 };
    int num4 = sizeof(arr4) / sizeof(arr4[0]);
    List1D<InventoryAttribute> list4(arr4, num4);
    
    List1D<InventoryAttribute> attributesArray[5] = { list0, list1, list2, list3, list4 };
    List2D<InventoryAttribute> matrix(attributesArray, 5);
    
    string namesArray[] = { "P1", "P2", "P3", "P4", "P5" };
    List1D<string> productNames(namesArray, 5);
    
    int quantitiesArray[] = { 5, 10, 15, 20, 25 };
    List1D<int> quantities(quantitiesArray, 5);
    
    InventoryManager inventory(matrix, productNames, quantities);
    
    InventoryManager section1, section2;
    inventory.split(section1, section2, 0.6);
    
    cout << "Original inventory:" << endl;
    cout << inventory.toString() << endl;
    cout << "\nSection 1:" << endl;
    cout << section1.toString() << endl;
    cout << "\nSection 2:" << endl;
    cout << section2.toString() << endl;
}

void tc_inventory1011() {
    InventoryAttribute attrA1("weight", 10);
    InventoryAttribute attrA2("height", 156);
    InventoryAttribute arrA[] = { attrA1, attrA2 };
    int numA = sizeof(arrA) / sizeof(arrA[0]);
    List1D<InventoryAttribute> listA(arrA, numA);

    InventoryAttribute attrB1("weight", 20);
    InventoryAttribute attrB2("depth", 24);
    InventoryAttribute attrB3("height", 100);
    InventoryAttribute arrB[] = { attrB1, attrB2, attrB3 };
    int numB = sizeof(arrB) / sizeof(arrB[0]);
    List1D<InventoryAttribute> listB(arrB, numB);

    InventoryAttribute attrC1("color", 2);
    InventoryAttribute arrC[] = { attrC1 };
    int numC = sizeof(arrC) / sizeof(arrC[0]);
    List1D<InventoryAttribute> listC(arrC, numC);

    List1D<InventoryAttribute> attributesArray[3] = { listA, listB, listC };
    List2D<InventoryAttribute> matrix(attributesArray, 3);

    string namesArray[] = { "Product A", "Product B", "Product C" };
    List1D<string> productNames(namesArray, 3);
    
    int quantitiesArray[] = { 50, 30, 20 };
    List1D<int> quantities(quantitiesArray, 3);
    
    InventoryManager inv1(matrix, productNames, quantities);
    InventoryManager inv2(inv1);

    inv2.updateQuantity(0, 80);
    
    cout << "Original inventory (inv1):" << endl;
    cout << inv1.toString() << endl;
    cout << "\nCopied & modified inventory (inv2):" << endl;
    cout << inv2.toString() << endl;

    cout<< "Out of range!" << endl;
    cout <<inv2.getProductName(5) << endl;
}   

