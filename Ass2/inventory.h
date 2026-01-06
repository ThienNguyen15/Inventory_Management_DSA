#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

inline double abs_func(double x)
{
    return (x < 0) ? -x : x;
}

// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();

    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    string toString() const;

    template <typename U>
    friend ostream &operator<<(ostream &os, const List1D<U> &list);

    List1D<T>& operator=(const List1D<T> &other)
    {
        if (this != &other)
        {
            delete pList;
            pList = new XArrayList<T>();

            for (int i = 0; i < other.size(); i++)
                pList->add(other.get(i));
        }
        return *this;
    }
};

// -------------------- List2D --------------------
template <typename T>
class List2D
{
private:
    IList<List1D<T> *> *pMatrix;
    // IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    // List2D(const T* arr[], int num_rows, int num_cols);
    List2D(const List2D<T> &other);
    virtual ~List2D();

    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;

    template <typename U>
    friend ostream &operator<<(ostream &os, const List2D<U> &matrix);

    List2D<T>& operator=(const List2D<T>& other)
    {
        if (this != &other)
        {
            int r = pMatrix->size();
            for (int i = 0; i < r; i++)
                delete pMatrix->get(i);

            delete pMatrix;
            pMatrix = new XArrayList< List1D<T>* >();
            int rows = other.rows();

            for (int i = 0; i < rows; i++)
            {
                List1D<T>* newRow = new List1D<T>( other.getRow(i) );
                pMatrix->add(newRow);
            }
        }
        return *this;
    }
};

struct InventoryAttribute
{
    string name;
    double value;

    InventoryAttribute() : name(""), value(0.0) {}

    InventoryAttribute(const string &name, double value) : name(name), value(value) {}

    bool operator==(const InventoryAttribute &other) const {
        return (this->name == other.name) && (abs_func(this->value - other.value) == 0);
    }
    friend ostream &operator<<(ostream &os, const InventoryAttribute &attr) {
        os << attr.name << ": " << fixed << setprecision(6) << attr.value;
        return os;
    }

    string toString() const { return name + ": " + to_string(value); }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int>    quantities;

public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);

    int size() const;
    List1D<InventoryAttribute>    getProductAttributes(int index) const;
    string       getProductName(int index) const;
    int          getProductQuantity(int index) const;
    void         updateQuantity(int index, int newQuantity);
    void         addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void         removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                     const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute>       getAttributesMatrix() const;
    List1D<string>  getProductNames() const;
    List1D<int>     getQuantities() const;
    string          toString() const;

    InventoryManager& operator=(const InventoryManager &other)
    {
        if (this != &other)
        {
            this->attributesMatrix = other.attributesMatrix;
            this->productNames     = other.productNames;
            this->quantities       = other.quantities;
        }
        return *this;
    }
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D()
{
    // TODO
    pList = new XArrayList<T>();
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++)
        pList->add(T()); 
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++)
        pList->add(array[i]);
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    pList = new XArrayList<T>();
    int size_list = other.size();
    for (int i = 0; i < size_list; i++)
        pList->add( other.get(i) );
}

template <typename T>
List1D<T>::~List1D()
{
    // TODO
    delete pList;
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    pList->get(index) = value; 
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    pList->add(value);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    ostringstream itemString;
    itemString << "[";
    for (int i = 0; i < pList->size(); i++)
    {
        if (i > 0) itemString << ", ";
        if (std::is_same<T, std::string>::value)
            itemString << pList->get(i);
        else
            itemString << pList->get(i);
    }
    itemString << "]";
    return itemString.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list)
{
    // TODO
    os << list.toString();
    return os;
}

// ---------- List2D -------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    pMatrix = new XArrayList< List1D<T>* >();
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    // TODO
    pMatrix = new XArrayList< List1D<T>* >();
    for (int i = 0; i < num_rows; i++)
    {
        List1D<T>* newRow = new List1D<T>(array[i]);
        pMatrix->add(newRow);
    }
}

// template <typename T>
// List2D<T>::List2D(const T* arr[], int num_rows, int num_cols)
// {
//     // TODO
//     pMatrix = new XArrayList< List1D<T>* >();
//     for(int i = 0; i < num_rows; i++)
//     {
//         List1D<T>* row_list = new List1D<T>();
//         for(int j = 0; j < num_cols; j++)
//             row_list->add(arr[i][j]);
//         pMatrix->add(row_list); 
//     }
// }

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    pMatrix = new XArrayList< List1D<T>* >();
    int available_rows = other.rows();
    for (int i = 0; i < available_rows; i++)
    {
        List1D<T>* newRow = new List1D<T>( other.getRow(i) );
        pMatrix->add(newRow);
    }
}

template <typename T>
List2D<T>::~List2D()
{
    // TODO
    int size_list = pMatrix->size();
    for (int i = 0; i < size_list; i++)
        delete pMatrix->get(i); 

    delete pMatrix;
}

template <typename T>
int List2D<T>::rows() const
{
    // TODO
    return pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
    if (rowIndex < 0 || rowIndex >= rows())
        throw std::out_of_range("Index is out of range!");

    delete pMatrix->get(rowIndex);

    pMatrix->get(rowIndex) = new List1D<T>(row);
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= rows())
        throw std::out_of_range("Index is out of range!");

    List1D<T> row = getRow(rowIndex);

    if (colIndex < 0 || colIndex >= row.size())
        throw std::out_of_range("Index is out of range!");

    return row.get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= rows())
        throw std::out_of_range("Index is out of range!");
    return *( pMatrix->get(rowIndex) );
}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    ostringstream itemString;
    itemString << "[";
    for (int i = 0; i < rows(); i++)
    {
        if (i > 0)
            itemString << ", ";
        itemString << getRow(i).toString();
    }
    itemString << "]";
    return itemString.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix)
{
    // TODO
    os << matrix.toString();
    return os;
}

// ---------- InventoryManager -------------
inline InventoryManager::InventoryManager()
{
    // TODO
    attributesMatrix = List2D<InventoryAttribute>();
    productNames = List1D<string>();
    quantities = List1D<int>();
}

inline InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                      const List1D<string> &names,
                                      const List1D<int> &quantities)
{
    // TODO
    this->attributesMatrix = matrix;
    this->productNames = names;
    this->quantities = quantities;
}

inline InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    this->attributesMatrix = other.attributesMatrix;
    this->productNames = other.productNames;
    this->quantities = other.quantities;
}

inline int InventoryManager::size() const
{
    // TODO
    return productNames.size();
}

inline List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    if(index < 0 || index >= size())
        throw std::out_of_range("Index is invalid!");

    return attributesMatrix.getRow(index);
}

inline string InventoryManager::getProductName(int index) const
{
    // TODO
    if (index < 0 || index >= size())
        throw std::out_of_range("Index is invalid!");

    return productNames.get(index);
}

inline int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    if (index < 0 || index >= size())
        throw std::out_of_range("Index is invalid!");

    return quantities.get(index);
}

inline void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    if (index < 0 || index >= size())
        throw std::out_of_range("Index is invalid!");

    quantities.set(index, newQuantity);
}

inline void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    int available_rows = attributesMatrix.rows();
    List1D<InventoryAttribute>* rows_arr = new List1D<InventoryAttribute>[available_rows + 1];

    for (int i = 0; i < available_rows; i++)
        rows_arr[i] = attributesMatrix.getRow(i);

    rows_arr[available_rows] = attributes;
    attributesMatrix = List2D<InventoryAttribute>(rows_arr, available_rows + 1);
    delete[] rows_arr;
    productNames.add(name);
    quantities.add(quantity);
}

inline void InventoryManager::removeProduct(int index)
{
    // TODO
    if(index < 0 || index >= size())
        throw std::out_of_range("Index is invalid!");
    
    int available_rows = attributesMatrix.rows();
    List1D<InventoryAttribute>* rows_arr = new List1D<InventoryAttribute>[available_rows - 1];

    int j = 0;
    for (int i = 0; i < available_rows; i++)
    {
        if (i == index)
            continue;
        rows_arr[j] = attributesMatrix.getRow(i);
        j++;
    }

    attributesMatrix = List2D<InventoryAttribute>(rows_arr, available_rows - 1);
    delete[] rows_arr;

    int available_names = productNames.size();
    string* update_names = new string[available_names - 1];
    int* update_quantities = new int[available_names - 1];

    j = 0;
    for (int i = 0; i < available_names; i++)
    {
        if (i == index)
            continue;
        update_names[j] = productNames.get(i);
        update_quantities[j] = quantities.get(i);
        j++;
    }

    productNames = List1D<string>(update_names, available_names - 1);
    quantities = List1D<int>(update_quantities, available_names - 1);
    delete[] update_names;
    delete[] update_quantities;
}

inline double convert_to_double(const int &item)
{
    return static_cast<double>(item);
}

inline double convert_to_double(const InventoryAttribute &item)
{
    return item.value;
}

// List1D<string> InventoryManager::query(int attributeIndex, const double &minValue,
//                                           const double &maxValue, int minQuantity, bool ascending) const
// {
//     // TODO
//     struct query_pair
//     {
//         std::string name;
//         double val;
//     };

//     int n = size();
//     query_pair* pairs = new query_pair[n];
//     int count_pairs = 0;

//     for (int i = 0; i < n; i++)
//     {
//         List1D<InventoryAttribute> row = attributesMatrix.getRow(i);
//         if (attributeIndex < 0 || attributeIndex >= row.size())
//             continue;
        
//         InventoryAttribute item = row.get(attributeIndex);
//         cout << item.toString() << endl;

//         double val = convert_to_double(item);
//         int qty = getProductQuantity(i);

//         if (val >= minValue && val <= maxValue && qty >= minQuantity)
//         {
//             pairs[count_pairs].name = getProductName(i);
//             pairs[count_pairs].val = val;
//             count_pairs++;
//         }
//     }
    
//     for (int i = 0; i < count_pairs - 1; i++)
//     {
//         for (int j = 0; j < count_pairs - i - 1; j++)
//         {
//             bool needSwap = false;

//             if (ascending)
//                 needSwap = (pairs[j].val > pairs[j+1].val);
//             else
//                 needSwap = (pairs[j].val < pairs[j+1].val);

//             if (needSwap)
//             {
//                 query_pair tempPair = pairs[j];
//                 pairs[j] = pairs[j+1];
//                 pairs[j+1] = tempPair;
//             }
//         }
//     }
    
//     List1D<string> result;
//     for (int i = 0; i < count_pairs; i++)
//         result.add(pairs[i].name);

//     delete[] pairs;
//     return result;
// }

inline List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                         const double &maxValue, int minQuantity, bool ascending) const
{
    struct query_pair
    {
        std::string name;
        double val;
    };

    int n = size();
    query_pair* pairs = new query_pair[n];
    int count_pairs = 0;

    for (int i = 0; i < n; i++)
    {
        List1D<InventoryAttribute> row = attributesMatrix.getRow(i);
        bool found = false;
        InventoryAttribute foundAttr;

        for (int j = 0; j < row.size(); j++)
        {
            InventoryAttribute attr = row.get(j);
            if (attr.name == attributeName)
            {
                found = true;
                foundAttr = attr;
                break;
            }
        }
        if (!found)
            continue;

        double val = convert_to_double(foundAttr);
        int qty = getProductQuantity(i);

        if (val >= minValue && val <= maxValue && qty >= minQuantity)
        {
            pairs[count_pairs].name = getProductName(i);
            pairs[count_pairs].val = val;
            count_pairs++;
        }
    }
    
    for (int i = 0; i < count_pairs - 1; i++)
    {
        for (int j = 0; j < count_pairs - i - 1; j++)
        {
            bool needSwap = false;

            if (ascending)
                needSwap = (pairs[j].val > pairs[j+1].val);
            else
                needSwap = (pairs[j].val < pairs[j+1].val);

            if (needSwap)
            {
                query_pair tempPair = pairs[j];
                pairs[j] = pairs[j+1];
                pairs[j+1] = tempPair;
            }
        }
    }
    
    List1D<string> result;
    for (int i = 0; i < count_pairs; i++)
        result.add(pairs[i].name);

    delete[] pairs;
    return result;
}


inline bool compare_attributes(const int &a1, const int &a2)
{
    return a1 == a2;
}

inline bool compare_attributes(const InventoryAttribute &a1, const InventoryAttribute &a2)
{
    return (a1.name == a2.name) && (abs_func(a1.value - a2.value) == 0);
}

inline void InventoryManager::removeDuplicates()
{
    // TODO
    int n = size();
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (getProductName(i) == getProductName(j))
            {
                List1D<InventoryAttribute> attribute_product1 = attributesMatrix.getRow(i);
                List1D<InventoryAttribute> attribute_product2 = attributesMatrix.getRow(j);
                if (attribute_product1.size() == attribute_product2.size())
                {
                    bool same = true;
                    for (int k = 0; k < attribute_product1.size(); k++)
                    {
                        InventoryAttribute a1 = attribute_product1.get(k);
                        InventoryAttribute a2 = attribute_product2.get(k);
                        if (!compare_attributes(a1, a2))
                        {
                            same = false;
                            break;
                        }
                    }
                    if (same)
                    {
                        int newQty = getProductQuantity(i) + getProductQuantity(j);
                        updateQuantity(i, newQty);
                        removeProduct(j);
                        j--;
                        n--;
                        continue;
                    }
                }
            }
        }
    }
}

inline InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                               const InventoryManager &inv2)
{
    // TODO
    InventoryManager merge_inv(inv1);
    for (int i = 0; i < inv2.size(); i++)
    {
        merge_inv.addProduct(inv2.getProductAttributes(i),
                          inv2.getProductName(i),
                          inv2.getProductQuantity(i));
    }
    return merge_inv;
}

inline int ceil_func(double x)
{
    int ceil_x = (int)x;
    if (x > 0 && x > ceil_x)
        return ceil_x + 1;
    else
        return ceil_x;
}

inline void InventoryManager::split(InventoryManager &section1,
                                InventoryManager &section2,
                                double ratio) const
{
    // TODO
    int total = size();
    int cut_segment = ceil_func(total * ratio);

    for (int i = 0; i < total; i++)
    {
        if (i < cut_segment)
            section1.addProduct(getProductAttributes(i), getProductName(i), getProductQuantity(i));
        else
            section2.addProduct(getProductAttributes(i), getProductName(i), getProductQuantity(i));
    }
}

inline List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const
{
    // TODO
    return attributesMatrix;
}

inline List1D<string> InventoryManager::getProductNames() const
{
    // TODO
    return productNames;
}

inline List1D<int> InventoryManager::getQuantities() const
{
    // TODO
    return quantities;
}

inline string InventoryManager::toString() const
{
    // TODO
    stringstream inventoryString;
    inventoryString << "InventoryManager[\n";
    inventoryString << "  AttributesMatrix: " << attributesMatrix.toString() << "," << "\n";
    inventoryString << "  ProductNames: " << productNames.toString() << "," << "\n";
    inventoryString << "  Quantities: " << quantities.toString() << "\n";
    inventoryString << "]";
    return inventoryString.str();
}

#endif /* INVENTORY_MANAGER_H */
