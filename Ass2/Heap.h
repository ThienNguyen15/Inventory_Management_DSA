#ifndef HEAP_H
#define HEAP_H
#include <memory.h>
#include <sstream>
#include <iostream>
using namespace std;

#include "heap/IHeap.h"
#include "list/XArrayList.h"

/*
 * function pointer: int (*comparator)(T& lhs, T& rhs)
 *      compares objects of type T given in lhs and rhs.
 *      return: sign of (lhs - rhs)
 *              -1: of lhs < rhs
 *              0 : lhs == rhs
 *              +1: ls > rhs
 * 
 * function pointer: void (*deleteUserData)(Heap<T>* pHeap)
 *      remove user's data in case that T is a pointer type
 *      Users should pass &Heap<T>::free for "deleteUserData"
 * 
 */

template<class T>
class Heap: public IHeap<T>{
public:
    class Iterator; //forward declaration
    
protected:
    T *elements;    //a dynamic array to contain user's data
    int capacity;   //size of the dynamic array
    int count;      //current count of elements stored in this heap
    int (*comparator)(T& lhs, T& rhs);      //see above
    void (*deleteUserData)(Heap<T>* pHeap); //see above
    
public:
    Heap(   int (*comparator)(T& , T&)=0, 
            void (*deleteUserData)(Heap<T>*)=0 );
    
    Heap(const Heap<T>& heap); //copy constructor 
    Heap<T>& operator=(const Heap<T>& heap); //assignment operator
    
    ~Heap();
    
    //Inherit from IHeap: BEGIN
    void push(T item);
    T pop();
    const T peek();
    void remove(T item, void (*removeItemData)(T)=0);
    bool contains(T item);
    int size() override;    // Overrides IHeap<T>::size()
    int size() const;       // Call .size() on const Heaps
    void heapify(T array[], int size);
    void clear();
    bool empty();
    string toString(string (*item2str)(T&)=0 );
    //Inherit from IHeap: END
    
    void println(string (*item2str)(T&)=0 ){
        cout << toString(item2str) << endl;
    }
    
    Iterator begin(){
        return Iterator(this, true);
    }
    Iterator end(){
        return Iterator(this, false);
    }
    
public:
    /* if T is pointer type:
     *     pass the address of method "free" to Heap<T>'s constructor:
     *     to:  remove the user's data (if needed)
     * Example:
     *  Heap<Point*> heap(&Heap<Point*>::free);
     *  => Destructor will call free via function pointer "deleteUserData"
     */
    static void free(Heap<T> *pHeap){
        for(int idx=0; idx < pHeap->count; idx++) delete pHeap->elements[idx];
    }
    
    
private:
    bool aLTb(T& a, T& b){
        return compare(a, b) < 0;
    }
    int compare(T& a, T& b){
        if(comparator != 0) return comparator(a, b);
        else{
            if(a < b) return -1;
            else if(a > b) return 1;
            else return 0;
        }
    }
    
    void ensureCapacity(int minCapacity); 
    void swap(int a, int b);
    void reheapUp(int position);
    void reheapDown(int position);
    int getItem(T item);
    
    void removeInternalData();
    void copyFrom(const Heap<T>& heap);

public:
    void heapsort(XArrayList<T>& arrayList);
    
//////////////////////////////////////////////////////////////////////
////////////////////////  INNER CLASSES DEFNITION ////////////////////
//////////////////////////////////////////////////////////////////////
    
public:
    
    //Iterator: BEGIN
    class Iterator{
    private:
        Heap<T>* heap;
        int cursor;
    public:
        Iterator(Heap<T>* heap=0, bool begin=0){
            this->heap = heap;
            if(begin && (heap !=0)) cursor = 0;
            if(!begin && (heap !=0)) cursor = heap->size();
        }
        Iterator& operator=(const Iterator& iterator){
            this->heap = iterator.heap;
            this->cursor = iterator.cursor;
            return *this;
        }
        
        T& operator*(){
            return this->heap->elements[cursor];
        }
        bool operator!=(const Iterator& iterator){
            return this->cursor != iterator.cursor;
        }
        // Prefix ++ overload 
        Iterator& operator++(){
            cursor++;
            return *this; 
        }
        // Postfix ++ overload 
        Iterator operator++(int){
            Iterator iterator = *this; 
            ++*this; 
            return iterator; 
        }
        void remove(void (*removeItemData)(T)=0){
            this->heap->remove(this->heap->elements[cursor], removeItemData);
        }
    };
    //Iterator: END
};


//////////////////////////////////////////////////////////////////////
////////////////////////     METHOD DEFNITION      ///////////////////
//////////////////////////////////////////////////////////////////////

template<class T>
Heap<T>::Heap(
        int (*comparator)(T&, T&), 
        void (*deleteUserData)(Heap<T>* ) ){
    capacity = 10;
    count = 0;
    elements = new T[capacity];
    this->comparator = comparator;
    this->deleteUserData = deleteUserData;
}
template<class T>
Heap<T>::Heap(const Heap<T>& heap){
    copyFrom(heap);
}

template<class T>
Heap<T>& Heap<T>::operator=(const Heap<T>& heap){
    removeInternalData();
    copyFrom(heap);
    return *this;
}

template<class T>
Heap<T>::~Heap(){
    removeInternalData();
}

template<class T>
void Heap<T>::push(T item){
    ensureCapacity(count + 1);
    elements[count] = item;
    reheapUp(count);
    count++;
}

/*
      18
     /  \
    15   13
    /
  25 
 =>
      25
     /  \
    18   13
    /
  15 
=> array: [25, 18, 13, 15, , ]
           0   1    2   3
 
 */

template<class T>
T Heap<T>::pop(){
    if(count == 0) 
        throw std::underflow_error("Calling to peek with the empty heap.");
    
    T root_item = elements[0];
    elements[0] = elements[count - 1];
    count--;
    reheapDown(0);
    return root_item;
}

/*
      15
     /  \
    18   13
 => ReheapDown
      18
     /  \
    15   13
=> Array: [18, 15, 13, , , ]
 */

template<class T>
const T Heap<T>::peek(){
    if(count == 0) 
        throw std::underflow_error("Calling to peek with the empty heap.");
    return elements[0];
}

template<class T>
void Heap<T>::remove(T item, void (*removeItemData)(T)){
    int foundAt = getItem(item);
    if(foundAt == -1) return;

    if(foundAt == 0)
    {
        T rootItem = pop();
        if(removeItemData) removeItemData(rootItem);
        return;
    }

    if(removeItemData) removeItemData(elements[foundAt]);
    elements[foundAt] = elements[count - 1];
    count--;

    if(foundAt > 0 && aLTb(elements[foundAt], elements[(foundAt - 1) / 2]))
        reheapUp(foundAt);
    else
        reheapDown(foundAt);
}

template<class T>
bool Heap<T>::contains(T item){
    for(int i = 0; i < count; ++i)
    {
        if(compare(elements[i], item) == 0)
            return true;
    }
    return false;
}

// Overrides IHeap<T>::size()
template<class T>
int Heap<T>::size() {
  return count;
}

// Call .size() on const Heaps
template<class T>
int Heap<T>::size() const {
  return count;
}

template<class T>
void Heap<T>::heapify(T array[], int size){
    removeInternalData();
    capacity = (size > 10 ? size : 10);
    elements = new T[capacity];
    count = size;
    
    for(int i = 0; i < size; ++i)
        elements[i] = array[i];

    // Floyd
    for(int i = (count / 2) - 1; i >= 0; --i)
        reheapDown(i);
}

template<class T>
void Heap<T>::clear(){
    removeInternalData();
    
    capacity = 10;
    count = 0;
    elements = new T[capacity];
}

template<class T>
bool Heap<T>::empty(){
    return count == 0;
}

template<class T>
string Heap<T>::toString(string (*item2str)(T&)){
    stringstream itemString;
    itemString << "[";
    for(int i = 0; i < count; ++i)
    {
        if(i) itemString << ",";
        if(item2str)
            itemString << item2str(elements[i]);
        else
            itemString << elements[i];
    }
    itemString << "]";
    return itemString.str();
}


//////////////////////////////////////////////////////////////////////
//////////////////////// (private) METHOD DEFNITION //////////////////
//////////////////////////////////////////////////////////////////////

template<class T>
void Heap<T>::ensureCapacity(int minCapacity){
    if(minCapacity >= capacity){
        //re-allocate 
        int old_capacity = capacity;
        capacity = old_capacity + (old_capacity >> 2);
        try{
            T* new_data = new T[capacity];
            //OLD: memcpy(new_data, elements, capacity*sizeof(T));
            memcpy(new_data, elements, old_capacity*sizeof(T));
            delete []elements;
            elements = new_data;
        }
        catch(std::bad_alloc e){
            e.what();
        }
    }
}

template<class T>
void Heap<T>::swap(int a, int b){
    T temp = this->elements[a];
    this->elements[a] = this->elements[b];
    this->elements[b] = temp;
}

template<class T>
void Heap<T>::reheapUp(int position){
    if(position <= 0) return;
    int parent = (position-1)/2;
    if(aLTb(this->elements[position], this->elements[parent])){
        this->swap(position, parent);
        reheapUp(parent);
    }
}

template<class T>
void Heap<T>::reheapDown(int position){
    int leftChild = position*2 + 1;
    int rightChild = position*2 + 2;
    int lastPosition = this->count - 1;

    if(leftChild <= lastPosition)
    {
        int smallChild = leftChild; // By default => leftChild valid but rightChild invalid
        if(rightChild <= lastPosition)
        {
            if(compare(elements[leftChild], elements[rightChild]) <= 0)  /* Fixed */
                smallChild = leftChild;
            else
                smallChild = rightChild;
        }

        if(aLTb(this->elements[smallChild], this->elements[position]))
        {
            this->swap(smallChild, position);
            reheapDown(smallChild);
        }
    }
}

template<class T>
int Heap<T>::getItem(T item){
    int foundIdx = -1;
    for(int idx=0; idx < this->count; idx++)
    {
        if(compare(elements[idx], item) == 0)
        {
            foundIdx = idx;
            break;
        }
    }
    return foundIdx;
}

template<class T>
void Heap<T>::removeInternalData(){
    if(this->deleteUserData != 0) deleteUserData(this); // Clear users's data if they want
    delete []elements;
}

template<class T>
void Heap<T>::copyFrom(const Heap<T>& heap){
    capacity = heap.capacity;
    count = heap.count;
    elements = new T[capacity];
    this->comparator = heap.comparator;
    this->deleteUserData = nullptr;
    
    // Copy items from heap
    for(int idx=0; idx < heap.size(); idx++)
        this->elements[idx] = heap.elements[idx];
}

template<class T>
void Heap<T>::heapsort(XArrayList<T>& arrayList){
    clear();
    int n = arrayList.size();
    if(n <= 0) return;
    T* temp = new T[n];

    for(int i = 0; i < n; ++i)
        temp[i] = arrayList.get(i);

    // Floyd
    heapify(temp, n);

    for(int i = 0; i < n; ++i)
    {
        // pop(): last index to root -> reheapdown => sort
        T min_value = pop();
        arrayList.get(i) = min_value;
        arrayList.println();
    }

    delete[] temp;
}


#endif
