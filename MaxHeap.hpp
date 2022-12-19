#ifndef ABCFINAL_CS20REALFINAL_SRC_MAXHEAP_HPP_
#define ABCFINAL_CS20REALFINAL_SRC_MAXHEAP_HPP_

#include "BinaryTree.hpp"
#include <cmath>
#include <iostream>
using namespace std;


/*
 * The MaxaHeap Class is the ADT that was used to create the priority queue, as well as
 * store the information for the Potions and Pokeballs. While it is labeled as MaxHeap,
 * There are functions inside designed to also create a Min Heap, which is what is used
 * for the Pokeballs.
 *
 * Any functions that has the word "Max" at the end of it's name is for Max Heap, and
 * the functions without "Max" at the end are either general use or meant for the Min Heap
 *
 *This is the ADT I decided to be recursive/ However, not all of the functions needed to
 * be changed to be recursive, so only some of them are.
 *
 * */
template <typename T>
class MaxHeap : public BinaryTree<T> {
    private:
        // copy the state of the argument to `this`
        void copy(const MaxHeap<T>&);

        //Recursive Portion of the copy function
        void copyRec(const MaxHeap<T>&, int);

        // sift down the element at the given position, MIN HEAP
        //Takes in an integer as it's parameter which acts as it's position
        void siftDown(int);		//MIN HEAP

        // sift up the element at the given position
        //Takes in an integer as it's parameter which acts as it's position
        void siftUp(int);		//MIN HEAP

        // sift up the element at the given position
        //Takes in an integer as it's parameter which acts as it's position
        void siftUpMax(int);	//MAX HEAP

        // sift down the element at the given position
        //Takes in an integer as it's parameter which acts as it's position
        void siftDownMax(int);  // MAX HEAP

        // swap the elements at the given positions
        void swap(int, int);

    protected:
        // the underlying (dynamic) array
        T* buffer;

        // the number of elements in the heap
        int n;

        // the max size of the heap
        int maxSize;

        // return the position of the "tail" element for the given level
        // by "tail", this means the last element in that level
        int getTailPos(int) const;

        // determine if the given index (parameter 1) is the "tail" element for
        // the given level (parameter 2)
        bool isTailPos(int, int) const;

    public:
        // default constructor
        MaxHeap(int = 100);

        // copy constructor
        MaxHeap(const MaxHeap<T>&);

        // overloaded assignment operator
        MaxHeap<T>& operator=(const MaxHeap<T>&);

        // destructor
        virtual ~MaxHeap();

        // return the index of the target value (if found)
        virtual int find(const T&) const;

        // return the left subtree (NOT ALLOWED)
        virtual BinaryTree<T>* getLeft() const override;

        // return the left child index
        virtual int getLeft(int) const;

        // return the maximum size of the heap
        virtual int getMaxSize() const;

        // return the parent index
        virtual int getParent(int) const;

        // return the right subtree (NOT ALLOWED)
        virtual BinaryTree<T>* getRight() const override;

        // return the right child index
        virtual int getRight(int) const;

        // return the value of the root (NOT ALLOWED)
        virtual T getValue() const override;

        // return the value at the given position
        virtual T getValue(int) const;

        // sort the data in the buffer using heapsort
        virtual void heapsort();

        void HeapSortRec(int, T[]);

        // find the height of the heap
        virtual int height() const override;

        // insert the given value into the heap, MIN HEAP
        virtual void insert(const T&);

        //Recursive Portion of the Normal Insert for multiple values
        void insertRec(const T[], int, int);

        // insert the given value into the heap, MAX HEAP HEAP
        void insertMax(const T&);

        // insert the given values into the heap, MAX  HEAP
        void insertMax(const T[], const int);

        //Recursive Portion of the insert for multiple values, MAX HEAP
        void insertMaxRec(const T[], int, int);

        // insert an entire collection of values into the heap
        // this replaces the buffer contents
        virtual void insert(const T[], const int);



        // determine if the MaxHeap is a leaf node (NOT ALLOWED)
        virtual bool isLeaf() const override;

        // determine if the node at the given index is a leaf node
        virtual bool isLeaf(int) const;

        // find the number of leaves in the heap
        virtual int numLeaves() const override;

        // find the number of nodes in the heap
        virtual int numNodes() const override;

        // remove the node at the given position
        virtual void remove(int);

        //Removes the element from the given position, MAX HEAP
        void removeMax(int);

        // remove the root of the heap
        virtual void removeRoot();

        //Removes the root of a MAX HEAP function
        void removeRootMax();

        // update the left subtree (NOT ALLOWED)
        virtual void setLeft(BinaryTree<T>*) override;

        // update the right subtree (NOT ALLOWED)
        virtual void setRight(BinaryTree<T>*) override;

        // update the value of the root (NOT ALLOWED)
        virtual void setValue(const T&) override;

        //Recursive find function.
        int findRec(const T&, int) const;

        //Function that displays the entire array. Takes an integer as an argument,
        // Which acts as a starting position in the array for where to begin displaying
        void display(int);

        int ballUse();//Function to use the pokeballs. Takes the first element in the array
					  // and removes it, and then returns the value. No parameters

        int potionUse();	//Function to use potions. Takes the first element in the array
        					// and removes it, and then returns the value. No parameters


};

#include "MaxHeap.tpp"
#endif /* ABCFINAL_CS20REALFINAL_SRC_MAXHEAP_HPP_ */
